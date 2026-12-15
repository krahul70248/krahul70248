#include <atomic>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <vector>

class TokenBucket {
    using Count = std::uint64_t;
    const Count capacity, interval;
    Count tokens, anchor;
    std::mutex gate;
public:
    TokenBucket(Count burst, Count millisPerToken, Count start = 0)
        : capacity(burst), interval(millisPerToken), tokens(burst), anchor(start) {
        if (!interval || !capacity) throw std::invalid_argument("zero limit");
    }
    bool allow(Count now, Count cost = 1) {
        std::lock_guard<std::mutex> lock(gate);
        if (!cost || cost > capacity || now < anchor) return false;
        const auto elapsed = (now - anchor) / interval;
        anchor += elapsed * interval;
        tokens = elapsed >= capacity - tokens ? capacity : tokens + elapsed;
        if (tokens < cost) return false;
        tokens -= cost;
        return true;
    }
};

int main() {
    TokenBucket bucket(2, 100);
    for (auto ms : {0, 0, 99, 100})
        std::cout << ms << " ms " << (bucket.allow(ms) ? "allow" : "deny") << '\n';
#ifdef TEST
    assert(!bucket.allow(199) && bucket.allow(200));
    assert(!bucket.allow(201, 0) && !bucket.allow(201, 3));
    assert(bucket.allow(1000, 2) && !bucket.allow(1000));
    assert(!bucket.allow(999));
    assert(bucket.allow(UINT64_MAX, 2));
    TokenBucket shared(5, 10);
    std::atomic<int> successes{0};
    std::vector<std::thread> clients;
    for (int i = 0; i < 32; ++i)
        clients.emplace_back([&] { if (shared.allow(0)) ++successes; });
    for (auto& client : clients) client.join();
    assert(successes == 5);
#endif
}
