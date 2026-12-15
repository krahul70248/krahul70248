#include <cassert>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>

class Directory {
    using Rows = std::map<int, std::string>;
    using Index = std::map<std::string, std::set<int>>;
    Rows rows;
    Index cities;
    std::optional<Rows> staged;
public:
    void begin() {
        if (staged) throw std::logic_error("already active");
        staged.emplace(rows);
    }
    void put(int id, const std::string& city) {
        if (!staged || city.empty()) throw std::logic_error("invalid write");
        staged->insert_or_assign(id, city);
    }
    void erase(int id) {
        if (!staged) throw std::logic_error("no transaction");
        staged->erase(id);
    }
    void rollback() { staged.reset(); }
    void commit() {
        if (!staged) throw std::logic_error("no transaction");
        Index next;
        for (const auto& [id, city] : *staged) next[city].insert(id);
        rows.swap(*staged);
        cities.swap(next);
        staged.reset();
    }
    std::optional<std::string> get(int id) const {
        auto it = rows.find(id);
        if (it == rows.end()) return std::nullopt;
        return it->second;
    }
    std::set<int> find(const std::string& city) const {
        auto it = cities.find(city);
        return it == cities.end() ? std::set<int>{} : it->second;
    }
};

int main() {
    Directory db;
    db.begin();
    db.put(1, "Lucknow");
    db.put(2, "Lucknow");
    db.commit();
    std::cout << "Lucknow count " << db.find("Lucknow").size() << '\n';
#ifdef TEST
    db.begin();
    db.put(1, "Supaul");
    db.erase(2);
    assert(db.get(1) == "Lucknow" && db.find("Supaul").empty());
    try { db.begin(); assert(false); } catch (const std::logic_error&) {}
    db.rollback();
    assert(db.get(2) == "Lucknow");
    db.begin();
    db.put(1, "Supaul");
    db.erase(2);
    db.commit();
    assert(db.find("Lucknow").empty() && !db.get(2));
    assert(db.find("Supaul") == std::set<int>{1});
    try { db.commit(); assert(false); } catch (const std::logic_error&) {}
    try { db.put(3, "X"); assert(false); } catch (const std::logic_error&) {}
#endif
}
