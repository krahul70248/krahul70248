#include <cassert>
#include <condition_variable>
#include <future>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <stdexcept>

class MessageQueue {
    std::queue<int> items;
    const std::size_t capacity;
    bool closed = false;
    std::mutex gate;
    std::condition_variable readable, writable;
public:
    explicit MessageQueue(std::size_t limit) : capacity(limit) {
        if (!limit) throw std::invalid_argument("zero capacity");
    }
    bool send(int value) {
        std::unique_lock<std::mutex> lock(gate);
        writable.wait(lock, [&] { return closed || items.size() < capacity; });
        if (closed) return false;
        items.push(value);
        readable.notify_one();
        return true;
    }
    std::optional<int> receive() {
        std::unique_lock<std::mutex> lock(gate);
        readable.wait(lock, [&] { return closed || !items.empty(); });
        if (items.empty()) return std::nullopt;
        int value = items.front();
        items.pop();
        writable.notify_one();
        return value;
    }
    void close() {
        std::lock_guard<std::mutex> lock(gate);
        closed = true;
        readable.notify_all();
        writable.notify_all();
    }
};

int main() {
    MessageQueue queue(2);
    queue.send(42);
    queue.close();
    std::cout << "Drained " << queue.receive().value() << '\n';
#ifdef TEST
    assert(!queue.receive() && !queue.send(1));
    MessageQueue stream(3);
    auto producer = std::async(std::launch::async, [&] {
        for (int i = 0; i < 10000; ++i) assert(stream.send(i));
        stream.close();
    });
    for (int i = 0; i < 10000; ++i) assert(stream.receive() == i);
    producer.get();
    assert(!stream.receive());
    MessageQueue full(1);
    full.send(5);
    auto blocked = std::async(std::launch::async, [&] { return full.send(6); });
    full.close();
    assert(!blocked.get() && full.receive() == 5);
    MessageQueue empty(1);
    auto reader = std::async(std::launch::async, [&] { return empty.receive(); });
    empty.close();
    assert(!reader.get());
#endif
}
