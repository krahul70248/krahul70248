#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cassert>
#include <chrono>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std::chrono_literals;
using Clock = std::chrono::steady_clock;
struct Store {
    struct Entry { std::string value; Clock::time_point expires; };
    std::map<std::string, Entry> data;

    std::string execute(const std::string& line, Clock::time_point now) {
        std::istringstream input(line);
        std::string op, key, value, extra;
        if (!(input >> op >> key)) return "-ERR";
        auto it = data.find(key);
        if (it != data.end() && now >= it->second.expires) {
            data.erase(it);
            it = data.end();
        }
        if (op == "SET") {
            if (!(input >> value)) return "-ERR";
            auto until = Clock::time_point::max();
            if (input >> extra) {
                int seconds;
                if (extra != "EX" || !(input >> seconds) || seconds <= 0 ||
                    seconds > 86400 || input >> extra) return "-ERR";
                until = now + std::chrono::seconds(seconds);
            }
            if (it == data.end() && data.size() >= 1024) {
                for (auto p = data.begin(); p != data.end(); )
                    if (now >= p->second.expires) p = data.erase(p);
                    else ++p;
                if (data.size() >= 1024) return "-FULL";
            }
            data.insert_or_assign(key, Entry{value, until});
            return "+OK";
        }
        if (input >> extra) return "-ERR";
        if (op == "GET") return it == data.end() ? "-MISS" : "+" + it->second.value;
        if (op == "DEL") return data.erase(key) ? ":1" : ":0";
        return "-ERR";
    }
};

struct Socket {
    int fd;
    explicit Socket(int descriptor) : fd(descriptor) {
        if (fd < 0) throw std::runtime_error("socket error");
    }
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    ~Socket() { ::close(fd); }
};

void serve(int fd, Store& store) {
    timeval timeout{3, 0};
    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout)) return;
    std::string line;
    char c;
    while (line.size() <= 1024 && recv(fd, &c, 1, 0) == 1) {
        if (c != '\n') { line += c; continue; }
        auto reply = store.execute(line, Clock::now()) + "\n";
        std::size_t sent = 0;
        while (sent < reply.size()) {
            auto n = send(fd, reply.data() + sent, reply.size() - sent, MSG_NOSIGNAL);
            if (n <= 0) return;
            sent += n;
        }
        return;
    }
}

int main(int argc, char** argv) {
    Store store;
    if (argc == 2 && std::string(argv[1]) == "--serve") {
        Socket listener(socket(AF_INET, SOCK_STREAM, 0));
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(6389);
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (bind(listener.fd, reinterpret_cast<sockaddr*>(&addr), sizeof addr) ||
            listen(listener.fd, 8)) throw std::runtime_error("cannot listen on localhost:6389");
        for (;;) {
            Socket client(accept(listener.fd, nullptr, nullptr));
            serve(client.fd, store);
        }
    }
    auto now = Clock::now();
    for (auto cmd : {"SET city Supaul EX 2", "GET city"})
        std::cout << store.execute(cmd, now) << '\n';
#ifdef TEST
    assert(store.execute("GET city", now + 1999ms) == "+Supaul");
    assert(store.execute("GET city", now + 2s) == "-MISS");
    assert(store.execute("SET x a EX 1", now) == "+OK");
    assert(store.execute("SET x b", now) == "+OK");
    assert(store.execute("SET x bad EX 0", now) == "-ERR");
    assert(store.execute("GET x", now + 2s) == "+b");
    assert(store.execute("DEL x", now + 2s) == ":1");
    assert(store.execute("DEL x", now + 2s) == ":0");
    for (int i = 0; i < 1024; ++i)
        assert(store.execute("SET k" + std::to_string(i) + " v EX 1", now) == "+OK");
    assert(store.execute("SET y z", now) == "-FULL");
    assert(store.execute("SET y z", now + 1s) == "+OK");
#endif
}
