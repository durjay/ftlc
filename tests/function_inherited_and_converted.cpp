#include <functional>
#include <memory>

using Fn = std::function<int()>;

struct Both {
    int operator()() const { return 7; }
    operator Fn() const { return [] { return 4; }; }
};
struct OnlyRvalue {
    int operator()() && { return 7; }
    operator Fn() const { return [] { return 4; }; }
};

struct Base : Fn {
    using Fn::Fn;
};
struct Derived : Base {
    using Base::Base;
    int data = 1;
};
struct Hides : Derived {
    using Derived::Derived;
    int operator()() const { return 9; }
};
struct OwnCompare : Derived {
    using Derived::Derived;
    friend bool operator==(const OwnCompare&, std::nullptr_t) { return true; }
};
struct Moves : std::move_only_function<int()> {
    using std::move_only_function<int()>::move_only_function;
};
struct MovesMore : Moves {
    using Moves::Moves;
};

static int live;
struct Counted {
    Counted() { ++live; }
    Counted(const Counted&) { ++live; }
    ~Counted() { --live; }
};
static Derived make(int n) {
    Counted c;
    return Derived([c, n] { return n; });
}

int main() {
    Both b;
    const Both cb;
    Fn direct(b), direct_const(cb), copied = b;
    if (direct() != 7 || direct_const() != 7 || copied() != 7) return 1;
    if (Fn(b)() != 7 || static_cast<Fn>(b)() != 7) return 2;
    OnlyRvalue r;
    Fn converted(r);
    if (converted() != 4) return 3;

    Derived d([] { return 5; });
    const Derived cd = d;
    if (d() != 5 || cd() != 5 || !d || !cd) return 4;
    if (d == nullptr || nullptr == cd || !(d != nullptr)) return 5;
    if (d ? false : true) return 6;
    Derived empty;
    if (empty || empty != nullptr) return 7;
    if (Hides([] { return 5; })() != 9) return 8;
    if (!(OwnCompare([] { return 5; }) == nullptr)) return 9;
    MovesMore m([p = std::make_unique<int>(6)] { return *p; });
    if (!m || m() != 6) return 10;
    if (make(3)() != 3 || !make(1) || make(1) == nullptr) return 11;
    return live == 0 ? 0 : 12;
}
