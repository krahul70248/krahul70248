#include <atomic>
#include <cassert>
#include <functional>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

enum class Level { Debug, Info, Error };

class Logger {
    using Sink = std::function<void(Level, const std::string&)>;
    Level minimum;
    std::mutex gate;
    std::vector<Sink> sinks;
public:
    explicit Logger(Level threshold) : minimum(threshold) {}
    static Logger& instance() {
        static Logger shared(Level::Info);
        return shared;
    }
    void subscribe(Sink sink) {
        if (!sink) throw std::invalid_argument("empty sink");
        std::lock_guard<std::mutex> lock(gate);
        sinks.push_back(std::move(sink));
    }
    std::size_t log(Level level, const std::string& message) {
        if (level < minimum) return 0;
        std::vector<Sink> snapshot;
        {
            std::lock_guard<std::mutex> lock(gate);
            snapshot = sinks;
        }
        std::size_t failures = 0;
        for (auto& sink : snapshot) {
            try { sink(level, message); }
            catch (...) { ++failures; }
        }
        return failures;
    }
};

int main() {
    auto& logger = Logger::instance();
    logger.subscribe([](Level, const auto& text) { std::cout << text << '\n'; });
    logger.log(Level::Info, "Service started");
#ifdef TEST
    assert(&logger == &Logger::instance());
    Logger test(Level::Error);
    std::atomic<int> calls{0};
    test.subscribe([](Level, const auto&) { throw std::runtime_error("offline"); });
    test.subscribe([&](Level, const auto&) { ++calls; });
    assert(test.log(Level::Info, "skip") == 0 && calls == 0);
    std::vector<std::thread> writers;
    for (int i = 0; i < 16; ++i)
        writers.emplace_back([&] { assert(test.log(Level::Error, "event") == 1); });
    for (auto& writer : writers) writer.join();
    assert(calls == 16);
    Logger nested(Level::Info);
    nested.subscribe([&](Level, const auto&) {
        nested.subscribe([&](Level, const auto&) { ++calls; });
    });
    nested.log(Level::Info, "first");
    assert(calls == 16);
    nested.log(Level::Info, "second");
    assert(calls == 17);
#endif
}
