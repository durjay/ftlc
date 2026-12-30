// A probe that fails before it reaches a function with a deduced return type leaves the function usable.
#include <algorithm>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct Item {
    std::string s = "abc";
    auto name() const { return s; }
    auto twice() const { return name() + name(); }
    static auto make() { return Item{}; }
};
inline constexpr auto repeat = [](auto n) { return std::string(n, 'x'); };

template <class T, class = void> struct HasSize : std::false_type {};
template <class T>
struct HasSize<T, std::void_t<decltype(std::declval<T>().size()), decltype(std::declval<T>().name())>> : std::true_type {};
static_assert(!HasSize<Item>::value);

template <class T> auto sized(int) -> decltype(std::declval<T>().size(), std::declval<T>().twice(), std::true_type{});
template <class T> std::false_type sized(...);
static_assert(!decltype(sized<Item>(0))::value);

template <class T> concept Makes = requires(T t) { t.size() + T::make(); };
static_assert(!Makes<Item>);

template <class T> concept Repeats = requires(T t) { t.size() + repeat(3); };
static_assert(!Repeats<Item>);

// The probe must not compile sorted() for a type without operator<.
struct Point { int x; };
template <class T> struct Bag {
    std::vector<T> v;
    auto size() const { return v.size(); }
    auto sorted() const {
        auto n = size();
        auto c = v;
        if (n > 1) std::sort(c.begin(), c.end());
        return c;
    }
};
template <class B> auto show(const B& b, int) -> decltype(b.name(), b.sorted().size()) { return b.sorted().size(); }
template <class B> auto show(const B& b, long) { return b.size() + 10; }

int main() {
    Item i;
    if (i.name() != "abc" || i.twice() != "abcabc") return 1;
    if (Item::make().s != "abc") return 2;
    if (repeat(3) != "xxx") return 3;
    if (show(Bag<Point>{{{1}, {2}}}, 0) != 12) return 4;
    return Bag<int>{{3, 1}}.sorted()[0] != 1;
}
