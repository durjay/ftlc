// Moving from a const `std::function` copies it.
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

using Fn = std::function<int()>;

struct Holder {
    Fn f;
    Fn take() const { return std::move(f); }
};

struct Counted {
    static inline int copies = 0;
    Counted() {}
    Counted(const Counted&) { ++copies; }
    Counted(Counted&&) {}
    int operator()() const { return 4; }
};
const Fn make() { return Counted(); }

int main() {
    auto p = std::make_shared<int>(4);
    {
        const Fn a([p] { return *p; });
        Fn b(std::move(a));
        if (!a || a() != 4 || b() != 4 || p.use_count() != 3) return 1;
        Fn c;
        c = std::move(a);
        if (!a || a() != 4 || c() != 4 || p.use_count() != 4) return 2;
        const Holder h{b};
        Holder i(std::move(h));
        if (!h.f || h.f() != 4 || i.f() != 4 || h.take()() != 4 || !h.f) return 3;
        std::vector<Fn> v;
        v.push_back(std::move(a));
        if (!a || v[0]() != 4) return 4;
        const Fn& r = b;
        Fn d = std::move(r);
        if (!b || d() != 4) return 5;
    }
    if (p.use_count() != 1) return 6;
    Fn m = make(), n = p ? make() : make();
    if (Counted::copies || m() + n() != 8) return 7;
    return 0;
}
