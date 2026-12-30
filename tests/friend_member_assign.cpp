#include <type_traits>
#include <utility>

class Cell {
    friend struct Board;
    friend struct Large;
    friend struct Grid;
    friend struct Single;
    Cell(const Cell& o) : v(o.v) {}
    Cell& operator=(const Cell& o) { v = o.v; return *this; }

public:
    Cell() {}
    int v = 1;
};

struct Single { Cell c; };
struct Board { Cell c[3]; };
struct Large { Cell c[9]; };
struct Grid { Cell c[2][5]; };

class Slot {
    friend struct Slots;
    Slot(Slot&& o) : v(std::exchange(o.v, 0)) {}
    Slot& operator=(Slot&& o) { v = std::exchange(o.v, 0); return *this; }

public:
    Slot() {}
    int v = 1;
};

struct Slots { Slot one, few[2], many[12]; };

template <class T>
constexpr bool copies = std::is_copy_constructible_v<T> && std::is_copy_assignable_v<T>;
struct Stranger { Cell c; };
static_assert(copies<Single> && copies<Board> && copies<Large> && !copies<Stranger>);
static_assert(std::is_move_constructible_v<Slots> && std::is_move_assignable_v<Slots> && !copies<Slots>);

template <class T> struct Holder;
class Part {
    friend struct Holder<int>;
    Part(Part&&) : v(9) {}

public:
    Part() {}
    Part(const Part& o) : v(o.v + 1) {}
    int v = 1;
};
template <class T> struct Holder { Part p; };

template <class T> struct Box;
using LongBox = Box<long>;
class Item {
    friend struct Box<int>;
    friend Box<char>;
    friend LongBox;
    Item& operator=(const Item& o) { v = o.v; return *this; }

public:
    Item() {}
    int v = 1;
};
template <class T> struct Box { Item i; };
template <class T> int assigned() {
    Box<T> a, b;
    a.i.v = 7;
    b = a;
    return b.i.v;
}

Large shared;
int last(const Large& l) { return l.c[8].v; }
int by_default(int n = last(Large(shared))) { return n; }

int main() {
    Single s, s2;
    s.c.v = 5;
    s2 = s;
    if (s2.c.v != 5) return 1;

    Board b, b2;
    b.c[2].v = 6;
    b2 = b;
    if (b2.c[2].v != 6 || b2.c[0].v != 1) return 2;

    Large l, l2;
    l.c[8].v = 7;
    l2 = l;
    Large l3(l);
    if (l2.c[8].v != 7 || l3.c[8].v != 7 || l3.c[0].v != 1) return 3;

    Grid g, g2;
    g.c[1][4].v = 8;
    g2 = g;
    if (g2.c[1][4].v != 8) return 4;

    Slots m, m2;
    m.one.v = 2, m.few[1].v = 3, m.many[11].v = 4;
    m2 = std::move(m);
    if (m2.one.v != 2 || m2.few[1].v != 3 || m2.many[11].v != 4) return 5;
    if (m.one.v || m.few[1].v || m.many[11].v) return 6;
    Slots m3(std::move(m2));
    if (m3.one.v != 2 || m3.few[1].v != 3 || m3.many[11].v != 4 || m2.many[11].v) return 7;
    if (by_default() != 1) return 8;

    Holder<int> h;
    Holder<double> k;
    Holder<int> h2(std::move(h));
    Holder<double> k2(std::move(k));
    if (h2.p.v != 9 || k2.p.v != 2) return 9;
    return assigned<int>() + assigned<char>() + assigned<long>() != 21;
}
