// A function template that is only declared does not take the definition of another template
// that has the same parameters and a different return type or constraint.
#include <type_traits>
#include <utility>
#include <vector>

struct Sized {
    int n;
    int size() const { return n; }
};

template <class T> auto count(T t) -> decltype(t.size());
template <class T> auto count(T t) -> decltype(t + 1) { return t + 1; }

template <class T> std::enable_if_t<!std::is_integral_v<T>, int> kind(T);
template <class T> std::enable_if_t<std::is_integral_v<T>, int> kind(T) { return 1; }
template <> int kind(unsigned) { return 2; }

// Both are declared first and defined in the other order.
template <class T> typename std::enable_if<std::is_class<T>::value, int>::type later(T);
template <class T> typename std::enable_if<!std::is_class<T>::value, int>::type later(T);
template <class T> int use_later(T t) { return later(t); }
template <class T> typename std::enable_if<!std::is_class<T>::value, int>::type later(T) { return 3; }
template <class T> typename std::enable_if<std::is_class<T>::value, int>::type later(T) { return 4; }

template <class T> decltype(T().size(), 1) leading(T);
template <class T> decltype(T() + 1, 1) leading(T) { return 5; }

template <class T> concept Small = sizeof(T) == 1;
template <class T> concept Word = sizeof(T) == 4;
template <Small T> int constrained(T);
template <Word T> int constrained(T) { return 6; }

template <class T> struct Box { T v; };
template <class T> auto operator==(const Box<T>& a, const Box<T>& b) -> decltype(a.v.same(b.v));
template <class T> auto operator==(const Box<T>& a, const Box<T>& b) -> decltype(a.v == b.v) { return a.v == b.v; }

// The same template with another spelling of its return type
template <class T> typename std::enable_if<sizeof(T) == 4, int>::type same(T, int = 7);
template <class T> std::enable_if_t<sizeof(T) == 4, int> same(T, int n) { return n; }
template <class T> const std::vector<T>& first(const std::vector<T>&);
template <class T> std::vector<T, std::allocator<T>> const& first(const std::vector<T>& v) { return v; }

// One template with two spellings of its return type.
template <class T> using Same = T;
template <class T> struct Traits { using type = T; };
template <class T> const typename Traits<T>::type& self(const T&, int = 1);
template <class T> typename Traits<T>::type const& self(const T& value, int) { return value; }
template <class T> std::enable_if_t<(sizeof(T) > 2)> set(T*);
template <class T> Same<std::enable_if_t<(sizeof(T) > 2), void>> set(T* p) { *p = 3; }
template <class T> std::pair<T, int> pair_of(T);
template <class T> std::pair<T, decltype(0)> pair_of(T value) { return {value, 2}; }
template <class T> constexpr std::pair<T, int> const& fixed(std::pair<T, int> const&);
template <class T> constexpr const std::pair<T, decltype(0)>& fixed(const std::pair<T, int>& p) { return p; }
inline constexpr std::pair<int, int> five{5, 5};
static_assert(fixed(five).first == 5);
template <class F> int apply(F f) { return f(5).second; }

template <class T> auto twice(T value) -> decltype(value + value);
template <class U> auto twice(U other) -> decltype(other + other) { return other + other; }
using Int = int;
template <class T> int plain(T);
template <class T> Int plain(T) { return 8; }

// Two declarations, and a definition that spells its return type like neither of them
struct Empty {};
template <class T> std::enable_if_t<std::is_integral_v<T>, int> either(T);
template <class T> std::enable_if_t<std::is_class_v<T>, int> either(T);
template <class T> int use_either(T t) { return either(t); }
template <class T> typename std::enable_if<std::is_class_v<T>, int>::type either(T) { return 100; }
template <class T> concept Callable = requires(T t) { either(t); };
static_assert(Callable<Empty> && !Callable<double>);

namespace inner {
template <class T> auto either(T) -> std::enable_if_t<std::is_integral_v<T>, int>;
template <class T> auto either(T) -> std::enable_if_t<std::is_class_v<T>, int>;
}
template <class T> std::enable_if_t<std::is_class_v<T>, int> inner::either(T) { return 101; }

template <class T> std::enable_if_t<std::is_integral_v<T>, int> defaults(T, int k = 1);
template <class T> std::enable_if_t<std::is_class_v<T>, int> defaults(T, int k = 3);
template <class T> auto defaults(T, int k) -> std::enable_if_t<std::is_class_v<T>, int> { return 100 + k; }
template <class T> std::enable_if_t<std::is_integral_v<T>, int> defaults(T, int k) { return 200 + k; }

// The more constrained overload is defined first.
template <class T> concept Any = sizeof(T) >= 1;
template <class T> concept Wide = Any<T> && sizeof(T) >= 4;
template <Any T> int ordered(T);
template <Wide T> int ordered(T) { return 2; }
template <Any T> int ordered(T) { return 1; }

// An alias hides the member type in the definition.
struct Cursor {
    using reference = int&;
    int* p;
};
template <class T> using Reference = typename T::reference;
template <class T> typename T::reference deref(T);
template <class T> std::enable_if_t<std::is_pointer_v<T>, int> deref(T);
template <class T> Reference<T> deref(T t) { return *t.p; }
template <class T> std::enable_if_t<std::is_pointer_v<T>, int> deref(T t) { return *t + 1; }
template <class T> concept Derefs = requires(T t) { deref(t); };
static_assert(Derefs<Cursor> && Derefs<int*> && !Derefs<int>);

// A fixed return type in two spellings, used recursively
template <class T> using Type = typename Traits<T>::type;
template <int N> Traits<int>::type depth();
template <int N> Type<int> depth() {
    if constexpr (N == 0) return 0;
    else return 1 + depth<N - 1>();
}

int main() {
    if (count(1) != 2) return 1;
    static_assert(std::is_same_v<decltype(count(Sized{3})), int>);
    if (kind(1) != 1 || kind(1u) != 2) return 2;
    int (*p)(long) = kind;
    if (p(1) != 1) return 3;
    if (use_later(1) != 3 || use_later(Sized{1}) != 4) return 4;
    if (leading(1) != 5 || constrained(1) != 6) return 5;
    if (!(Box<int>{1} == Box<int>{1}) || Box<int>{1} == Box<int>{2}) return 6;
    if (same(1) != 7 || same(1, 2) != 2) return 7;
    if (twice(4) != 8 || plain(1) != 8) return 8;
    if (first(std::vector<int>{1, 2}).size() != 2) return 10;
    int changed = 0;
    set(&changed);
    if (changed != 3 || self(4) != 4 || pair_of(5).second != 2 || apply(pair_of<int>) != 2) return 11;
    int (*chosen)(Empty) = either;
    if (either(Empty{}) != 100 || either<Empty>({}) != 100 || use_either(Empty{}) != 100 || chosen({}) != 100) return 12;
    if (inner::either(Empty{}) != 101) return 13;
    if (defaults(Empty{}) != 103 || defaults(1) != 201) return 14;
    if (ordered(1) != 2 || ordered('c') != 1) return 15;
    int six = 6;
    if (deref(Cursor{&six}) != 6 || deref(&six) != 7) return 16;
    if (depth<12>() != 12) return 17;
    return 0;
}
