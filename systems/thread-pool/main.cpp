#include <cassert>
#include <condition_variable>
#include <future>
#include <iostream>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <thread>
#include <vector>

class ThreadPool {
    std::mutex gate;
    std::condition_variable ready;
    std::queue<std::packaged_task<void()>> jobs;
    bool closing = false;
    std::vector<std::thread> workers;

    void run() {
        for (;;) {
            std::packaged_task<void()> job;
            {
                std::unique_lock<std::mutex> lock(gate);
                ready.wait(lock, [&] { return closing || !jobs.empty(); });
                if (jobs.empty()) return;
                job = std::move(jobs.front());
                jobs.pop();
            }
            job();
        }
    }
    void join() {
        close();
        for (auto& worker : workers) worker.join();
    }
public:
    explicit ThreadPool(unsigned count) {
        if (!count) throw std::invalid_argument("no workers");
        try {
            workers.reserve(count);
            while (count--) workers.emplace_back([this] { run(); });
        } catch (...) {
            join();
            throw;
        }
    }
    ~ThreadPool() { join(); }
    void close() {
        {
            std::lock_guard<std::mutex> lock(gate);
            closing = true;
        }
        ready.notify_all();
    }
    template<class F>
    auto submit(F work) {
        std::packaged_task<std::invoke_result_t<F&>()> task(std::move(work));
        auto result = task.get_future();
        {
            std::lock_guard<std::mutex> lock(gate);
            if (closing) throw std::logic_error("closed");
            jobs.emplace([t = std::move(task)]() mutable { t(); });
        }
        ready.notify_one();
        return result;
    }
};

int main() {
    ThreadPool pool(3);
    std::cout << "Answer " << pool.submit([] { return 6 * 7; }).get() << '\n';
#ifdef TEST
    auto failed = pool.submit([] { throw std::runtime_error("task"); });
    try { failed.get(); assert(false); } catch (const std::runtime_error&) {}
    std::vector<std::future<int>> results;
    {
        ThreadPool batch(4);
        for (int i = 0; i < 1000; ++i)
            results.push_back(batch.submit([i] { return i * i; }));
    }
    for (int i = 0; i < 1000; ++i) assert(results[i].get() == i * i);
    pool.close();
    pool.close();
    try { pool.submit([] {}); assert(false); } catch (const std::logic_error&) {}
    try { ThreadPool empty(0); assert(false); } catch (const std::invalid_argument&) {}
#endif
}
