#include <cassert>
#include <iostream>
#include <set>
#include <stdexcept>

class Elevator {
public:
    enum class State { Idle, Up, Down, Open };
private:
    int top, floor = 0, direction = 1;
    State state = State::Idle;
    std::set<int> stops;
public:
    explicit Elevator(int highest) : top(highest) {
        if (top < 0) throw std::invalid_argument("negative top floor");
    }
    bool request(int target) {
        if (target < 0 || target > top) return false;
        if (state == State::Open && target == floor) return true;
        stops.insert(target);
        return true;
    }
    int position() const { return floor; }
    State tick() {
        if (state == State::Open) return state = State::Idle;
        if (stops.erase(floor)) return state = State::Open;
        if (stops.empty()) return state = State::Idle;
        if (*stops.rbegin() < floor) direction = -1;
        if (*stops.begin() > floor) direction = 1;
        floor += direction;
        if (stops.erase(floor)) return state = State::Open;
        return state = direction > 0 ? State::Up : State::Down;
    }
};

int main() {
    using State = Elevator::State;
    Elevator lift(8);
    if (!lift.request(5) || !lift.request(2)) return 1;
    for (int t = 0; t < 7; ++t)
        if (lift.tick() == State::Open) std::cout << "Stop " << lift.position() << '\n';
#ifdef TEST
    assert(!lift.request(9) && !lift.request(-1));
    assert(lift.request(0) && lift.request(0));
    assert(lift.tick() == State::Down);
    lift.request(6);
    lift.request(3);
    for (int expected : {3, 0, 6}) {
        int budget = 12;
        while (lift.tick() != State::Open) assert(--budget > 0);
        assert(lift.position() == expected);
        assert(lift.tick() == State::Idle);
    }
    assert(lift.tick() == State::Idle);
    lift.request(6);
    assert(lift.tick() == State::Open);
#endif
}
