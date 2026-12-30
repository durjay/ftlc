// [&r = s.b] with a const bit-field refers to a temporary that holds its value.
#include <type_traits>
#include <utility>

struct Bits {
    int a : 5;
    int b : 7;
    unsigned c : 3;
    bool d : 1;
    int whole;
};

struct Neighbour {
    volatile int a : 5;
    int b : 7;
    mutable int c : 6;
};

template <class T> int in_template(const T& t) {
    return [&r = t.b] { return r; }();
}

int main() {
    const Bits s{3, -9, 5, true, 100};
    Bits m{4, 7, 6, false, 200};
    if ([&r = s.a] { return r; }() != 3) return 1;
    if ([&r = s.b] { return r; }() != -9) return 2;
    if ([&r = s.c] { return r; }() != 5) return 3;
    if (![&r = s.d] { return r; }()) return 4;
    if ([&r = std::as_const(m).b] { return r; }() != 7) return 5;
    if ([&r(s.b)] { return r; }() != -9) return 6;
    if (in_template(s) != -9) return 7;

    auto generic = [&](auto n) { return [&r = s.b, n] { return r + n; }(); };
    if (generic(1) != -8) return 8;
    auto twice = [&r = s.b](auto n) { return r * n; };
    auto copy = twice;
    if (copy(2) != -18) return 9;

    if (![&r = s.b] { return std::is_same_v<decltype(r), const int&>; }()) return 10;
    if (![&r = s.b](auto) { return std::is_same_v<decltype((r)), const int&>; }(0)) return 11;
    const Neighbour n{3, 9, 6};
    if ([&r = n.b] { return r; }() != 9) return 12;
    auto down = [&r = s.b](this auto self, int k) -> int { return k ? self(k - 1) + r : 0; };
    if (down(2) != -18) return 13;
    // Other members are still captured by reference.
    [&r = m.whole] { r = 5; }();
    return m.whole != 5;
}
