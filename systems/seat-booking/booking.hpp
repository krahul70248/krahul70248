#pragma once
#include <chrono>
#include <cstdint>
#include <limits>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <vector>

namespace booking {
using Clock = std::chrono::steady_clock;
using Token = std::uint64_t;

template<class Timer = Clock>
class SeatLedger {
    struct Seat {
        Token token = 0;
        typename Timer::time_point deadline{};
        bool confirmed = false;
    };
    std::vector<Seat> seats;
    std::mutex mutex;
    Token last = 0;

    bool finish(std::size_t index, Token token, bool confirm) {
        std::lock_guard<std::mutex> lock(mutex);
        auto& seat = seats.at(index);
        if (!token || seat.token != token || seat.confirmed ||
            Timer::now() >= seat.deadline)
            return false;
        if (confirm) seat.confirmed = true;
        else seat = Seat{};
        return true;
    }

public:
    explicit SeatLedger(std::size_t capacity) : seats(capacity) {}

    std::optional<Token> hold(std::size_t index) {
        std::lock_guard<std::mutex> lock(mutex);
        auto& seat = seats.at(index);
        const auto now = Timer::now();
        if (seat.confirmed || (seat.token && now < seat.deadline))
            return std::nullopt;
        if (last == std::numeric_limits<Token>::max())
            throw std::overflow_error("No more hold tokens");
        seat = Seat{++last, now + std::chrono::minutes(5), false};
        return seat.token;
    }

    bool confirm(std::size_t index, Token token) {
        return finish(index, token, true);
    }

    bool cancel(std::size_t index, Token token) {
        return finish(index, token, false);
    }
};
}
