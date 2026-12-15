#include <cassert>
#include <iostream>
#include <list>
#include <optional>
#include <unordered_map>

class LruCache {
    using Order = std::list<std::pair<int, int>>;
    Order order;
    std::unordered_map<int, Order::iterator> index;
    const std::size_t capacity;
public:
    explicit LruCache(std::size_t limit) : capacity(limit) {}
    LruCache(const LruCache&) = delete;
    LruCache& operator=(const LruCache&) = delete;

    std::optional<int> get(int key) {
        auto it = index.find(key);
        if (it == index.end()) return std::nullopt;
        order.splice(order.begin(), order, it->second);
        return order.front().second;
    }
    void put(int key, int value) {
        if (capacity == 0) return;
        if (get(key)) {
            order.front().second = value;
            return;
        }
        order.emplace_front(key, value);
        try {
            index.emplace(key, order.begin());
        } catch (...) {
            order.pop_front();
            throw;
        }
        if (order.size() > capacity) {
            index.erase(order.back().first);
            order.pop_back();
        }
    }
};

int main() {
    LruCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    auto hit = cache.get(1);
    cache.put(3, 30);
    std::cout << "Read " << hit.value() << ", key 2 present: " << cache.get(2).has_value() << '\n';
#ifdef TEST
    assert(hit == 10 && !cache.get(2));
    cache.put(1, 0);
    cache.put(4, -1);
    assert(!cache.get(3) && cache.get(1) == 0 && cache.get(4) == -1);
    LruCache empty(0);
    empty.put(0, 0);
    assert(!empty.get(0));
    LruCache one(1);
    for (int i = 0; i < 10000; ++i) {
        one.put(i, i);
        assert(!one.get(i - 1) && one.get(i) == i);
    }
#endif
}
