// A function with a deduced return type whose body is first compiled for a template argument in a signature.
#include <array>
#include <type_traits>
#include <utility>

inline constexpr auto filled = [](auto n) {
    std::array<decltype(n), 20> a{};
    a[1] = n;
    return a;
};
template <class T> auto paired(T n) {
    std::pair<decltype(n), int> p{};
    p.first = n;
    return p;
}
inline constexpr auto element = []<class T>(T n) {
    std::array<decltype(n + 1), 4> a{};
    a[2] = n + 1;
    return a[2];
};
inline constexpr auto sized = [](auto n) {
    std::array<char, sizeof(decltype(n))> a{};
    return a.size() + n;
};

template <bool B> struct Flag {};
template <class T> Flag<noexcept(filled(3))> f(T);
template <class T> Flag<noexcept(std::declval<T&>() * 1, paired(3))> g(int);
template <class T> char g(...);
template <class T> std::array<char, sizeof(element(3))> h(T) { return {}; }
template <class T> std::enable_if_t<sizeof(sized(3)) == 8, int> i(T) { return 4; }

// The argument depends on the template parameter.
template <class T> constexpr auto doubled(const T& x) { return x + x; }
template <class T> Flag<sizeof(doubled(std::declval<T>())) == 4> j(T);
template <class T> Flag<noexcept([](auto n) { return n + sizeof(T); }(3))> k(T);

struct S {};
static_assert(std::is_same_v<decltype(j(1)), Flag<true>> && doubled(2) == 4);
static_assert(sizeof(k(1)) == 1);
static_assert(sizeof(f(1)) == 1);
static_assert(std::is_same_v<decltype(g<S>(0)), char>);
static_assert(std::is_same_v<decltype(g<int>(0)), Flag<noexcept(paired(3))>>);

int main() {
    if (filled(3)[1] != 3 || filled(3).size() != 20) return 1;
    if (paired(4).first != 4) return 2;
    if (h(1).size() != 4 || element(3) != 4) return 3;
    if (i(1) != 4 || sized(3) != 7) return 4;
    static_assert(filled(5)[1] == 5);
    return 0;
}
