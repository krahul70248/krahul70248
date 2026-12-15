#include "booking.hpp"
#include <atomic>
#include <cassert>
#include <iostream>
#include <thread>

struct FakeClock {
    using time_point = booking::Clock::time_point;
    static inline time_point current{};
    static time_point now() { return current; }
};

int main() {
    using namespace std::chrono_literals;
    booking::SeatLedger<FakeClock> ledger(2);
    auto first = ledger.hold(0).value();
    auto other = ledger.hold(1).value();
    assert(!ledger.confirm(0, other));
    assert(!ledger.cancel(0, 0));
    assert(ledger.cancel(1, other));
    assert(ledger.hold(1));
    FakeClock::current += 5min - 1ms;
    assert(!ledger.hold(0));
    FakeClock::current += 1ms;
    assert(!ledger.confirm(0, first));
    auto next = ledger.hold(0).value();
    assert(!ledger.cancel(0, first));
    assert(!ledger.confirm(0, first));
    assert(ledger.confirm(0, next));
    assert(!ledger.confirm(0, next));
    assert(!ledger.cancel(0, next));
    FakeClock::current += 1h;
    assert(!ledger.hold(0));
    try {
        ledger.hold(2);
        assert(false);
    } catch (const std::out_of_range&) {}

    booking::SeatLedger<FakeClock> race(1);
    std::atomic<int> ready{0}, winners{0};
    std::atomic<bool> start{false};
    std::vector<std::thread> workers;
    for (int i = 0; i < 32; ++i) {
        workers.emplace_back([&] {
            ++ready;
            while (!start.load()) std::this_thread::yield();
            if (race.hold(0)) ++winners;
        });
    }
    while (ready.load() != 32) std::this_thread::yield();
    start = true;
    for (auto& worker : workers) worker.join();
    assert(winners == 1);
    std::cout << "PASS | lifecycle, expiry, stale tokens, bounds, 1 winner / 32 threads\n";
}
