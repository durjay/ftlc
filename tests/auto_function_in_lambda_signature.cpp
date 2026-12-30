// A call to a function with an `auto` parameter in the signature of a generic lambda.
#include <array>
#include <type_traits>

constexpr int next(auto x) { return int(x) + 1; }
constexpr auto sum(auto x, auto y) { return x + y; }
int small(auto x) requires (sizeof(x) == 4) { return 1; }
char small(auto x) requires (sizeof(x) == 1) { return 'c'; }
int pointer(const auto* p) { return *p; }
int hidden(auto x);

template <class T>
concept Hidden = requires(T t) { hidden(t); };

struct S {
    int v = 1;
    auto add(auto x) const { return v + x; }
};
int operator+(S s, auto x) { return s.v + int(x); }

int main() {
    // Trailing return type
    auto a = [](auto x) -> decltype(next(x)) { return next(x); };
    if (a(1) != 2) return 1;
    static_assert(std::is_same_v<decltype(a('c')), int>);
    auto b = []<class T>(T x, auto y) -> decltype(sum(x, y)) { return sum(x, y); };
    if (b(1, 2.5) != 3.5) return 2;
    auto c = [](auto... x) -> decltype((next(x) + ...)) { return (next(x) + ...); };
    if (c(1, 2, 3) != 9) return 3;
    auto d = [](auto x) -> std::array<char, next(2)> { return {char(x)}; };
    if (d(5).size() != 3 || d(5)[0] != 5) return 4;

    // Member function, operator, pointer
    S s;
    auto e = [&](auto x) -> decltype(s.add(x)) { return s.add(x); };
    auto f = [&](auto x) -> decltype(s + x) { return s + x; };
    auto g = [](auto x) -> decltype(pointer(&x)) { return pointer(&x); };
    if (e(2) != 3 || f(3) != 4 || g(4) != 4) return 5;

    // Overloads and substitution failure
    auto h = [](auto x) -> decltype(small(x)) { return small(x); };
    static_assert(std::is_same_v<decltype(h(1)), int> && std::is_same_v<decltype(h('c')), char>);
    static_assert(std::is_invocable_v<decltype(h), float> && !std::is_invocable_v<decltype(h), double>);
    auto p = [](auto x) -> decltype(pointer(x)) { return pointer(x); };
    static_assert(std::is_invocable_v<decltype(p), int*> && !std::is_invocable_v<decltype(p), int>);

    // noexcept, constrained parameter, conversion to a function pointer
    auto i = [](auto x) noexcept(sizeof(next(x)) == 4) { return next(x); };
    static_assert(noexcept(i(1)));
    auto j = [](Hidden auto x) { return next(x); };
    int (*k)(int) = a;
    if (i(1) != 2 || j(2) != 3 || k(3) != 4) return 6;

    // The type of a later parameter; the parameters after it keep their types
    auto l = [](auto x, decltype(next(x)) y, auto z) { return x + y + int(sizeof(z)); };
    if (l(1, 2, 'c') != 4) return 7;
    auto m = [](auto x) { return x; };
    auto n = [m](auto x, decltype(m(x)) y, auto z) { return x + y + int(sizeof(z)); };
    if (n(1, 2, 'c') != 4) return 8;

    // A generic lambda that is called in the signature of another one
    auto o = [](auto q) -> decltype(q(1)) { return q(1); };
    if (o([](auto x) -> decltype(next(x)) { return next(x); }) != 2) return 9;
    return 0;
}
