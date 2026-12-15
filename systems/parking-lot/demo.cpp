#include "parking.hpp"
#include <iostream>

int main() {
    using namespace parking;
    ParkingLot<> lot({Size::Bike, Size::Car});
    auto bike = std::get<Ticket>(lot.enter("BIKE1", Size::Bike, 0));
    auto overflow = std::get<Ticket>(lot.enter("BIKE2", Size::Bike, 5));
    std::cout << "Bikes parked in bays: " << bike.bay << " (bike), "
              << overflow.bay << " (car overflow)\n";
    if (std::get<Error>(lot.enter("CAR1", Size::Car, 6)) == Error::Full)
        std::cout << "CAR1 must wait\n";
    auto receipt = std::get<Receipt>(lot.exit(overflow.id, 66));
    std::cout << "BIKE2 paid INR " << receipt.rupees << " for "
              << receipt.duration << " minutes\n";
    auto car = std::get<Ticket>(lot.enter("CAR1", Size::Car, 67));
    std::cout << "CAR1 now occupies bay " << car.bay << '\n';
}
