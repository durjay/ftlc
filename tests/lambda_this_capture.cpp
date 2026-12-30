// A lambda captures 'this' only when the function it calls needs an object.
#include <functional>

int calls;

struct Base {
    int b = 4;
    static int twice(int x) { return 2 * x; }
    int thrice(double x) { return ++calls, int(3 * x); }
};

template<class T>
struct Shape : Base {
    T side = 5;
    static T pick(int x) { return x; }
    T pick(double x) { return side + T(x); }
    template<class U>
    static T unit(U) { return 7; }

    int free_call() {
        auto l = [] { return pick(1) + unit(2); };
        int (*p)() = l;
        static_assert(sizeof(l) == 1);
        return p() + l();
    }
    int nested() { return [] { return [](int k) { return pick(k); }(2); }(); }
    int generic() { return [](auto k) { return pick(k); }(3); }
    int with_this() { return [this] { return pick(1.0) + pick(1) + side; }(); }
    int by_default() { return [&] { return [=, this] { return side + b + this->pick(2.0); }(); }(); }
    int copy() { return [*this]() mutable { return side = 9, side; }() + side; }
    int size() { return [] { return int(sizeof(side) + sizeof(pick(1.0))); }(); }
    int base() { return [] { return Base::twice(4); }() + [this] { return thrice(1); }(); }
    int init = [this] { return side + 1; }();
    std::function<int()> later = [this] { return side + init; };
};

int main() {
    Shape<int> s;
    if (s.free_call() != 16 || s.nested() != 2 || s.generic() != 3) return 1;
    if (s.with_this() != 12 || s.by_default() != 16 || s.copy() != 14) return 2;
    if (s.size() != 8 || s.init != 6 || s.later() != 11) return 3;
    if (s.base() != 11 || calls != 1) return 4;
    return 0;
}
