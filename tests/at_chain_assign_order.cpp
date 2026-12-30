// C++17 evaluates the right operand of an assignment first, also if the left one is v.at(i).at(j).
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

struct Item {
    int n = 0;
    std::string s;
    Item(int n = 0) : n(n) {}
};
struct Own {
    int n = 0;
    Own(int n = 0) : n(n) {}
    Own(const Own&) = default;
    Own& operator=(const Own& o) { return n = o.n, *this; }
};
struct Plain {
    int n = 0;
};

template <class T> using Rows = std::vector<std::vector<T>>;

static int i;
template <class T> static T make(T x) {
    i = 1;
    return x;
}

template <class T> static bool chains(T x, bool (*set)(const T&)) {
    auto only = [&](const Rows<T>& r, int a, int b) {
        for (int k = 0; k < 4; ++k)
            if (set(r[k / 2][k % 2]) != (k / 2 == a && k % 2 == b)) return false;
        return true;
    };
    Rows<T> at(2, std::vector<T>(2)), front = at, back = at, list = at, pointer = at, *p = &pointer;
    i = 0, at.at(i).at(i) = make(x);
    i = 0, front.at(i).front() = make(x);
    i = 0, back.at(i).back() = make(x);
    i = 0, list.at(i).at(0) = {make(x)};
    i = 0, p->at(i).at(i) = i == 0 ? make(x) : T();
    return only(at, 1, 1) && only(front, 1, 0) && only(back, 1, 1) && only(list, 1, 0) && only(pointer, 1, 1);
}

static int live;
struct Counted {
    int n;
    Counted(int n = 0) : n(n) { ++live; }
    Counted(const Counted& o) : n(o.n) { ++live; }
    Counted& operator=(const Counted&) = default;
    Counted& operator+=(const Counted& o) { return n += o.n, *this; }
    ~Counted() { --live; }
};
struct Holder {
    Counted c;
    Holder(Counted&& c = Counted()) : c(std::move(c)) {}
    Holder(const Holder&) = default;
    Holder& operator=(const Holder& o) { return c = o.c, *this; }
    Holder& operator+=(const Holder& o) { return c += o.c, *this; }
};

// The value is destroyed once if the left operand throws.
template <class F> static bool throws_clean(F f) {
    int before = live;
    i = 0;
    try {
        f();
    } catch (const std::out_of_range&) {
        return i == 1 && live == before;
    }
    return false;
}

static Counted fails() {
    ++i;
    throw std::out_of_range("value");
}

struct Sides {
    std::string s;
    int side = 0;
    Sides& operator=(const Sides&) & { return side = 1, *this; }
    Sides& operator=(const Sides&) && { return side = 2, *this; }
    Sides() = default;
    Sides(const Sides&) = default;
};

int main() {
    if (!chains<Item>(3, [](const Item& x) { return x.n == 3; })) return 1;
    if (!chains<Own>(3, [](const Own& x) { return x.n == 3; })) return 2;
    if (!chains<Plain>({3}, [](const Plain& x) { return x.n == 3; })) return 3;
    if (!chains<std::shared_ptr<int>>(std::make_shared<int>(3), [](const std::shared_ptr<int>& x) { return !!x; })) return 4;
    if (!chains<std::pair<int, std::string>>({3, "x"}, [](const std::pair<int, std::string>& x) { return x.first == 3; })) return 5;
    if (!chains<std::map<int, int>>({{1, 2}}, [](const std::map<int, int>& x) { return x.size() == 1; })) return 6;

    std::vector<Rows<Item>> deep(2, Rows<Item>(2, std::vector<Item>(2)));
    i = 0;
    Item& r = deep.at(i).at(i).at(i) = make(Item(4));
    if (&r != &deep[1][1][1] || r.n != 4 || deep[0][0][0].n) return 7;

    // The value is made before the range is checked.
    Rows<Item> rows(2, std::vector<Item>(2));
    i = 0;
    try {
        rows.at(9).at(0) = make(Item(5));
        return 8;
    } catch (const std::out_of_range&) {
        if (i != 1) return 9;
    }

    Rows<Counted> c(1, std::vector<Counted>(1));
    Rows<Holder> h(1);
    h[0].emplace_back();
    Rows<std::tuple<Counted, int>> t(1, std::vector<std::tuple<Counted, int>>(1));
    Rows<int> n(1, std::vector<int>(1));
    if (!throws_clean([&] { c.at(9).at(0) = make(Counted(1)); })) return 11;
    if (!throws_clean([&] { c.at(0).at(9) = make(Counted(1)); })) return 12;
    if (!throws_clean([&] { c.at(0).at(9) += make(Counted(1)); })) return 13;
    if (!throws_clean([&] { n.at(9).at(0) = make(Counted(1)).n; })) return 14;
    if (!throws_clean([&] { h[0].at(9) = Holder(make(Counted(1))); })) return 15;
    if (!throws_clean([&] { h.at(9).at(0) = Holder(make(Counted(1))); })) return 16;
    if (!throws_clean([&] { t[0].at(9) = {make(Counted(1)), 2}; })) return 17;
    if (!throws_clean([&] { t.at(9).at(0) = {make(Counted(1)), 2}; })) return 18;

    if (!throws_clean([&] { ++i, c.at(9).at(0) = 5; })) return 21;
    if (!throws_clean([&] { ++i, c.at(9).at(0) = {5}; })) return 22;
    if (!throws_clean([&] { h[0].at(9) += {make(Counted(1))}; })) return 23;
    if (!throws_clean([&] { h.at(9).at(0) += {make(Counted(1))}; })) return 24;
    if (!throws_clean([&] { h[0].at(Counted(0).n) += {fails()}; })) return 25;

    // The same with [], if the value is copied or moved from another object.
    static int k;
    auto pick = [](Item& x) -> Item& { return k = 1, x; };
    Rows<Item> sq(2, std::vector<Item>(2));
    Item seven(7), other;
    sq[k][k] = k ? Item(1) : pick(seven);
    if (sq[1][1].n != 7 || sq[0][0].n || sq[0][1].n) return 26;
    k = 0, sq[k][0] = Item(std::move(pick(seven)));
    if (sq[1][0].n != 7 || sq[0][0].n) return 27;
    k = 0, sq[k][k] = other = (k = 1, Item(9));
    if (sq[1][1].n != 9 || sq[0][0].n || sq[0][1].n) return 28;

    // A temporary or moved object on the left stays one.
    i = 0;
    (i++, Item(1)) = make(Item(2));
    if (i != 2) return 10;
    Sides x;
    (i++, x) = make(Sides());
    if (x.side != 1) return 19;
    (i++, std::move(x)) = make(Sides());
    return x.side == 2 ? 0 : 20;
}
