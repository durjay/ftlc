// A class with a destructor has no implicit move: an rvalue is copied, which is an error if a member cannot be copied.
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct Owner {
    std::unique_ptr<int> p;
    Owner(int* q = nullptr) : p(q) {}
    ~Owner() {}
};
struct Outer {
    Owner o;
};
struct Array {
    std::unique_ptr<int> p[2];
    ~Array() {}
};
struct Movable {
    std::unique_ptr<int> p;
    Movable(int* q = nullptr) : p(q) {}
    Movable(Movable&&) = default;
    Movable& operator=(Movable&&) = default;
    ~Movable() {}
};
struct Self {
    Self* me = this;
    int copies = 0;
    Self() {}
    Self(const Self& o) : copies(o.copies + 1) {}
    ~Self() {}
};
struct Text {
    std::string s;
    std::vector<int> v;
    std::shared_ptr<int> p;
    ~Text() {}
};

template <class T>
constexpr bool from_rvalue = requires(T t) { T(std::move(t)); };
template <class T>
constexpr bool assigned = requires(T a, T b) { a = std::move(b); };
template <class T>
constexpr bool captured = requires(T t) { [k = std::move(t)] {}; };

static_assert(!from_rvalue<Owner> && !assigned<Owner> && !std::is_move_constructible_v<Owner>);
static_assert(!from_rvalue<Outer> && !assigned<Outer> && !from_rvalue<Array> && !assigned<Array>);
static_assert(from_rvalue<Movable> && assigned<Movable> && from_rvalue<Text> && assigned<Text>);

static Movable make(int n) {
    Movable m(new int(n));
    return m;
}
static Owner built(int n) { return Owner(new int(n)); }

int main() {
    Movable a = make(3), b = std::move(a);
    if (a.p || *b.p != 3) return 1;
    a = std::move(b);
    if (b.p || *a.p != 3) return 2;
    std::vector<Movable> v;
    for (int i = 0; i < 9; ++i) v.push_back(make(i));
    if (*v[8].p != 8) return 3;
    Owner o = built(4);
    if (*o.p != 4) return 4;

    // A parameter is initialized by the argument itself, also through a function pointer to a lambda.
    int (*read)(Owner, int) = [](Owner x, int n) { return *x.p + n; };
    int (*same)(Self) = [](Self x) { return int(x.me == &x) + x.copies; };
    if (read(Owner(new int(6)), 1) != 7 || read(built(6), 2) != 8 || same(Self()) != 1) return 8;

    Text t{std::string(40, 'a'), {1, 2, 3}, std::make_shared<int>(5)};
    Text c = std::move(t);
    if (t.s != c.s || t.v != c.v || c.p.use_count() != 2) return 5;
    c.s = "b";
    c = std::move(t);
    if (t.s.size() != 40 || c.s != t.s || c.p.use_count() != 2) return 6;
    std::vector<Text> w(2, c);
    for (int i = 0; i < 9; ++i) w.push_back(std::move(c));
    return w[10].s == t.s && c.p.use_count() == 13 ? 0 : 7;
}
