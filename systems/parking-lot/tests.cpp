#include "parking.hpp"
#include <atomic>
#include <iostream>
#include <thread>

using namespace parking;
#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while (false)

void allocation() {
    ParkingLot<> lot({Size::Car, Size::Bike, Size::Bike});
    CHECK(std::get<Ticket>(lot.enter("A", Size::Bike, 0)).bay == 1);
    CHECK(std::get<Ticket>(lot.enter("B", Size::Bike, 0)).bay == 2);
    auto t = std::get<Ticket>(lot.enter("C", Size::Bike, 0));
    CHECK(t.bay == 0);
    CHECK(std::get<Error>(lot.enter("D", Size::Car, 1)) == Error::Full);
    CHECK(std::get<Receipt>(lot.exit(t.id, 61)).rupees == 20);
    CHECK(std::get<Ticket>(lot.enter("D", Size::Car, 62)).bay == 0);
    ParkingLot<> small({Size::Bike});
    CHECK(std::get<Error>(small.enter("X", Size::Car, 0)) == Error::Full);
}

void lifecycle() {
    ParkingLot<> lot({Size::Car});
    for (auto plate : {"", "a", "A B", "12345678901234567"})
        CHECK(std::get<Error>(lot.enter(plate, Size::Car, 0)) == Error::InvalidInput);
    auto t = std::get<Ticket>(lot.enter("A", Size::Car, 10));
    CHECK(std::get<Error>(lot.enter("A", Size::Car, 10)) == Error::AlreadyParked);
    CHECK(std::get<Error>(lot.exit(t.id, 9)) == Error::InvalidTime);
    CHECK(std::get<Receipt>(lot.exit(t.id, 70)).rupees == 30);
    auto next = std::get<Ticket>(lot.enter("A", Size::Car, 71));
    CHECK(std::get<Error>(lot.exit(t.id, 72)) == Error::UnknownTicket);
    CHECK(std::get<Error>(lot.enter("B", Size::Car, 72)) == Error::Full);
    CHECK(std::get<Receipt>(lot.exit(next.id, 132)).rupees == 60);
}

struct Flat {
    unsigned operator()(Size, Minute) const { return 25; }
};

void pricing() {
    CHECK(Hourly{}(Size::Bike, 0) == 10);
    CHECK(Hourly{}(Size::Car, 1) == 30);
    CHECK(Hourly{}(Size::Car, 120) == 60);
    ParkingLot<Flat> lot({Size::Car});
    auto t = std::get<Ticket>(lot.enter("X", Size::Car, 0));
    CHECK(std::get<Receipt>(lot.exit(t.id, 500)).rupees == 25);
}

template<class Attempt>
void single_winner(Attempt attempt) {
    std::atomic<int> ready{0}, wins{0};
    std::atomic<bool> start{false};
    std::vector<std::thread> threads;
    for (int i = 0; i < 32; ++i) {
        threads.emplace_back([&, i] {
            ++ready;
            while (!start.load()) std::this_thread::yield();
            if (attempt(i)) ++wins;
        });
    }
    while (ready.load() != 32) std::this_thread::yield();
    start = true;
    for (auto& thread : threads) thread.join();
    CHECK(wins == 1);
}

int main() {
    allocation();
    lifecycle();
    pricing();
    ParkingLot<> lot({Size::Car});
    single_winner([&](int i) {
        return std::holds_alternative<Ticket>(lot.enter(std::to_string(i), Size::Car, 0));
    });
    single_winner([&](int) {
        return std::holds_alternative<Receipt>(lot.exit(1, 10));
    });
    ParkingLot<> many(std::vector<Size>(32, Size::Car));
    single_winner([&](int) {
        return std::holds_alternative<Ticket>(many.enter("SAME", Size::Car, 0));
    });
    std::cout << "PASS | allocation, lifecycle, pricing, three 32-thread races\n";
}
