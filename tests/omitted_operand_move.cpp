// `a ?: b` with a temporary object `a`: the result is moved from it, not a bitwise copy.
#include <memory>
#include <string>
#include <utility>

static int live, copies, moves, tests;

struct T {
    int v;
    T(int x) : v(x) { ++live; }
    T(const T& o) : v(o.v) { ++live, ++copies; }
    T(T&& o) : v(o.v) { o.v = 0, ++live, ++moves; }
    ~T() { --live; }
    explicit operator bool() const {
        ++tests;
        return v > 0;
    }
};

struct Only {
    std::unique_ptr<int> p;
    explicit operator bool() const { return !!p; }
};

struct Text {
    std::string s;
    explicit operator bool() const { return !s.empty(); }
};

static int calls;
static std::shared_ptr<int> shared(int n) {
    ++calls;
    return n ? std::make_shared<int>(n) : nullptr;
}

thread_local std::shared_ptr<int> cache = std::make_shared<int>(5);

struct Plain {
    int v;
    explicit operator bool() const { return v; }
};

int main() {
    {
        T a = T(1) ?: T(2);
        T b = T(-1) ?: T(2);
        if (a.v != 1 || b.v != 2 || copies != 0 || moves != 1 || tests != 2 || live != 2) return 1;
        T c = a ?: T(3);
        if (c.v != 1 || a.v != 1 || copies != 1) return 2;
        T d = std::move(a) ?: T(3);
        if (d.v != 1 || a.v != 0 || copies != 1) return 3;
    }
    if (live != 0) return 4;

    auto u = std::unique_ptr<int>() ?: std::make_unique<int>(12);
    auto w = std::make_unique<int>(3) ?: std::make_unique<int>(12);
    if (*u != 12 || *w != 3) return 5;
    if (*(std::make_unique<int>(7) ?: std::make_unique<int>(8)) != 7) return 6;

    auto s = shared(9) ?: shared(8);
    if (*s != 9 || s.use_count() != 1 || calls != 1) return 7;
    s = shared(0) ?: shared(8);
    if (*s != 8 || s.use_count() != 1 || calls != 3) return 8;

    Only o = Only{std::make_unique<int>(4)} ?: Only{};
    if (!o || *o.p != 4) return 9;
    Text t = Text{std::string(100, 'a')} ?: Text{"b"};
    if (t.s != std::string(100, 'a')) return 10;

    // A named object is copied, also behind a comma.
    auto c = cache ?: shared(1);
    auto n = (++calls, s) ?: shared(1);
    if (!cache || !s || *c != 5 || *n != 8 || s.use_count() != 2) return 11;
    T k[2]{1, 2};
    T e = (++calls, k[1]) ?: T(3);
    T g = (calls ? k[0] : k[1]) ?: T(3);
    if (e.v != 2 || k[1].v != 2 || g.v != 1 || k[0].v != 1) return 12;
    Plain x{5};
    Plain y = (Plain{0} ?: x) ?: Plain{3};
    return y.v == 5 && x.v == 5 ? 0 : 13;
}
