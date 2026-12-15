#pragma once
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace parking {
enum class Size { Bike, Car };
enum class Error { InvalidInput, AlreadyParked, Full, UnknownTicket, InvalidTime };
using TicketId = std::uint64_t;
using Minute = std::uint64_t;

struct Ticket {
    TicketId id;
    std::size_t bay;
};
struct Receipt {
    Ticket ticket;
    Minute duration;
    std::uint64_t rupees;
};

struct Hourly {
    std::uint64_t operator()(Size vehicle, Minute duration) const {
        const auto hours = duration == 0 ? 1 : 1 + (duration - 1) / 60;
        return hours * (vehicle == Size::Bike ? 10 : 30);
    }
};

// Pricing is a pure, non-reentrant policy. Times use one monotonic minute scale.
template<class Pricing = Hourly>
class ParkingLot {
    struct Visit {
        Ticket ticket;
        std::string plate;
        Size vehicle;
        Minute arrival;
    };
    const std::vector<Size> layout;
    std::array<std::set<std::size_t>, 2> freeBays;
    std::map<TicketId, Visit> visits;
    std::set<std::string> inside;
    TicketId last = 0;
    const Pricing price;
    std::mutex gate;

    auto& pool(Size size) { return freeBays.at(static_cast<std::size_t>(size)); }

public:
    explicit ParkingLot(std::vector<Size> bays, Pricing policy = {})
        : layout(std::move(bays)), price(std::move(policy)) {
        for (std::size_t i = 0; i < layout.size(); ++i)
            pool(layout[i]).insert(i);
    }

    std::variant<Ticket, Error> enter(const std::string& plate, Size vehicle, Minute now) {
        if (plate.empty() || plate.size() > 16 ||
            plate.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != std::string::npos ||
            (vehicle != Size::Bike && vehicle != Size::Car))
            return Error::InvalidInput;

        std::lock_guard<std::mutex> lock(gate);
        if (inside.count(plate)) return Error::AlreadyParked;
        auto& bays = pool(vehicle == Size::Bike && !pool(Size::Bike).empty()
                          ? Size::Bike : Size::Car);
        if (bays.empty()) return Error::Full;
        if (last == std::numeric_limits<TicketId>::max())
            throw std::overflow_error("Ticket IDs exhausted");

        Ticket ticket{last + 1, *bays.begin()};
        auto marker = inside.insert(plate).first;
        try {
            visits.emplace(ticket.id, Visit{ticket, plate, vehicle, now});
        } catch (...) {
            inside.erase(marker);
            throw;
        }
        bays.erase(bays.begin());
        last = ticket.id;
        return ticket;
    }

    std::variant<Receipt, Error> exit(TicketId id, Minute now) {
        std::lock_guard<std::mutex> lock(gate);
        auto it = visits.find(id);
        if (it == visits.end()) return Error::UnknownTicket;
        const auto& v = it->second;
        if (now < v.arrival) return Error::InvalidTime;

        const Minute duration = now - v.arrival;
        Receipt receipt{v.ticket, duration, price(v.vehicle, duration)};
        // Bill the vehicle, but return the actual bay type to its pool.
        pool(layout[v.ticket.bay]).insert(v.ticket.bay);
        inside.erase(v.plate);
        visits.erase(it);
        return receipt;
    }
};
} // namespace parking
