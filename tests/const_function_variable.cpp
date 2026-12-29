// A local `const std::function` declared with `=` is const.
#include <functional>
#include <type_traits>

using Fn = std::function<int()>;

int four() { return 4; }

template <class T> bool constant(T&) { return std::is_const_v<T>; }

template <class T> bool in_template() {
    const T f = four;
    return constant(f) && f() == 4;
}

int main() {
    const Fn a = four, b = [] { return 5; };
    if (!constant(a) || !constant(b) || a() + b() != 9) return 1;
    Fn c = four;
    if (constant(c)) return 2;
    c = b;
    if (c() != 5) return 3;
    const Fn d = c;
    if (!constant(d) || d() != 5) return 4;
    if (const Fn e = four; !constant(e)) return 5;
    for (const Fn f = four;;) {
        if (!constant(f)) return 6;
        break;
    }
    if (![a] { return constant(a); }() || ![&] { return constant(a); }()) return 7;
    if (!in_template<Fn>()) return 8;
    const Fn g = [&g] { return int(constant(g)); };
    if (!g()) return 9;
    return 0;
}
