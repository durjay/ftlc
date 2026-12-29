// A key that can be neither copied nor moved can be built in place in `std::set` and `std::map`.
#include <functional>
#include <map>
#include <memory>
#include <memory_resource>
#include <set>
#include <tuple>
#include <utility>

struct Fixed {
    int k;
    Fixed(int k) : k(k) {}
    Fixed(const Fixed&) = delete;
    Fixed& operator=(const Fixed&) = delete;
    bool operator<(const Fixed& o) const { return k < o.k; }
};
struct Moved {
    std::unique_ptr<int> p;
    explicit Moved(int k) : p(new int(k)) {}
    bool operator<(const Moved& o) const { return *p < *o.p; }
};
struct Copied {
    int k;
    Copied(int k) : k(k) {}
    Copied(const Copied&) = default;
    Copied(Copied&&) = delete;
    bool operator<(const Copied& o) const { return k < o.k; }
};
struct WithAllocator {  // can only be copied and moved with an allocator argument
    using allocator_type = std::pmr::polymorphic_allocator<>;
    int k;
    explicit WithAllocator(int k) : k(k) {}
    WithAllocator(WithAllocator&&) = delete;
    WithAllocator(const WithAllocator& o, const allocator_type&) : k(o.k) {}
    WithAllocator(WithAllocator&& o, const allocator_type&) : k(std::exchange(o.k, 0)) {}
    bool operator<(const WithAllocator& o) const { return k < o.k; }
};

int main() {
    std::set<Fixed> s, other;
    s.emplace(3);
    s.emplace(1);
    s.emplace_hint(s.end(), 7);
    other.insert(s.extract(s.begin()));
    s.merge(other);
    std::set<Fixed> taken = std::move(s);
    if (taken.size() != 3 || taken.begin()->k != 1 || !other.empty()) return 1;
    std::multiset<Fixed> ms;
    ms.emplace(2);
    ms.emplace(2);
    if (ms.count(Fixed(2)) != 2) return 2;

    std::map<Fixed, int> m;
    m.emplace(4, 5);
    m.emplace(std::piecewise_construct, std::forward_as_tuple(6), std::forward_as_tuple(8));
    m.at(Fixed(4)) = 9;
    if (m.size() != 2 || m.begin()->second != 9) return 3;
    std::multimap<Fixed, int> mm;
    mm.emplace(1, 2);
    if (mm.begin()->first.k != 1) return 4;

    // A key that can be moved is moved.
    std::set<Moved> sm;
    Moved a(1), b(2), c(3), d(4), e(5);
    sm.insert(std::move(a));
    sm.emplace(std::move(b));
    if (a.p || b.p || sm.size() != 2 || *sm.begin()->p != 1) return 5;
    std::map<Moved, int> mo;
    mo[std::move(c)] = 1;
    mo.try_emplace(std::move(d), 2);
    mo.insert_or_assign(std::move(e), 3);
    mo.emplace(Moved(6), 4);
    if (c.p || d.p || e.p || mo.size() != 4 || *mo.begin()->first.p != 3) return 6;

    // Another type of pair is converted in place.
    mm.insert(std::pair<int, int>(0, 3));
    m.insert(m.end(), std::pair<int, int>(9, 1));
    if (mm.begin()->first.k != 0 || m.rbegin()->first.k != 9) return 7;

    // The key of a pair is const, so it is copied if it cannot be moved.
    std::map<Copied, int> mc;
    Copied x(1);
    mc.insert({x, 2});
    mc.emplace(Copied(3), 4);
    if (mc.size() != 2 || mc.begin()->second != 2) return 8;
    mc.insert_or_assign(Copied(1), 5);
    mc.insert_or_assign(Copied(0), 6);
    if (mc.size() != 3 || mc.at(x) != 5 || mc.begin()->second != 6) return 9;
    std::map<const Copied, int> constant;
    constant.insert({x, 1});
    constant[Copied(2)] = 3;
    constant.try_emplace(Copied(4), 5);
    if (constant.size() != 3 || constant.begin()->first.k != 1 || constant.rbegin()->first.k != 4) return 10;

    std::pmr::map<WithAllocator, int> mp;
    WithAllocator w(5);
    mp[std::move(w)] = 6;
    if (w.k != 0 || mp.begin()->first.k != 5) return 11;
    return 0;
}
