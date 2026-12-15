#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Transfer {
    std::string from, to;
    std::int64_t paise;
};

class Ledger {
    using Money = std::int64_t;
    std::map<std::string, Money> net;
    Money total = 0;
public:
    bool split(const std::string& payer, Money amount, const std::set<std::string>& group) {
        if (payer.empty() || group.empty() || group.count("") ||
            amount <= 0 || amount > INT64_MAX - total || group.size() > INT64_MAX)
            return false;
        auto next = net;
        next[payer] += amount;
        const auto n = static_cast<Money>(group.size());
        auto extra = amount % n;
        for (const auto& name : group) {
            next[name] -= amount / n + (extra > 0);
            if (extra > 0) --extra;
        }
        total += amount;
        net.swap(next);
        return true;
    }

    std::vector<Transfer> plan() const {
        using Party = std::pair<std::string, Money>;
        std::vector<Party> debt, credit;
        for (const auto& [name, balance] : net) {
            if (balance < 0) debt.emplace_back(name, -balance);
            if (balance > 0) credit.emplace_back(name, balance);
        }
        std::vector<Transfer> result;
        while (!debt.empty()) {
            auto& d = debt.back();
            auto& c = credit.back();
            auto paid = std::min(d.second, c.second);
            result.push_back({d.first, c.first, paid});
            if ((d.second -= paid) == 0) debt.pop_back();
            if ((c.second -= paid) == 0) credit.pop_back();
        }
        return result;
    }
};

int main() {
    Ledger trip;
    trip.split("A", 100, {"A", "B", "C"});
    for (auto t : trip.plan())
        std::cout << t.from << " pays " << t.to << " " << t.paise << " paise\n";
#ifdef TEST
    assert(trip.plan().size() == 2);
    for (auto t : trip.plan()) assert(t.to == "A" && t.paise == 33);
    assert(!trip.split("A", 1, {}) && !trip.split("", 1, {"B"}));
    assert(!trip.split("A", INT64_MAX, {"B"}));
    trip.split("B", 33, {"A"});
    trip.split("C", 33, {"A"});
    assert(trip.plan().empty());
    trip.split("X", 1, {"A", "B"});
    assert(trip.plan().front().from == "A");
#endif
}
