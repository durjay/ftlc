// `(a = b)` of a trivial class is the object `a`, not a copy of it.
#include <type_traits>

struct Item {
    int n;
    int more[3];
    int get() const { return n; }
    void set(int k) { n = k; }
    Item& self() { return *this; }
    Item& operator+=(int k) { return n += k, *this; }
};
struct Derived : Item {
    int d;
};
union Number {
    int i;
    float f;
    void set(int k) { i = k; }
};
typedef int Vec4 __attribute__((vector_size(16)));

struct Vec {
    int v[2];
};
struct Taken {
    int n;
    int take() & { return n; }
    int take() && {
        int k = n;
        n = 0;
        return k;
    }
};

static void change(Item& x) { x.n = 20; }
static int by_value(Item x) { return x.n += 50; }
template <class T>
static T& assigned(T& a, const T& b) { return (a = b).self(); }
constexpr int in_constexpr() {
    struct P {
        int x;
        constexpr void set(int k) { x = k; }
    } a{1}, b{2};
    (a = b).set(5);
    return a.x * 10 + b.x;
}
static_assert(in_constexpr() == 52);

int main() {
    Item a[3]{{1}, {2}, {3}};
    int i = 1;
    (a[--i] = a[2]).set(8);
    if (a[0].n != 8 || a[2].n != 3 || i != 0) return 1;
    (a[i++] = a[1]) += 5;
    if (a[0].n != 7 || a[1].n != 2 || i != 1) return 2;
    (a[0] = a[1] = a[2]).self().n = 9;
    if (a[0].n != 9 || a[1].n != 3) return 3;
    (i++, a[1] = a[0]).set(4);
    if (a[1].n != 4 || a[0].n != 9 || i != 2) return 4;
    (a[1] = Item{6}).*(&Item::n) = 10;
    ((a[2] = a[1]).*(&Item::set))(11);
    if (a[1].n != 10 || a[2].n != 11) return 5;
    change(assigned(a[0], a[1]));
    if (a[0].n != 20 || a[1].n != 10) return 6;

    Derived d[2]{};
    Item& base = (d[0] = d[1]);
    base.n = 5;
    if (d[0].n != 5 || d[1].n != 0) return 7;
    auto& [n, more] = (a[0] = a[1]);
    n = 12;
    if (a[0].n != 12 || a[1].n != 10) return 8;

    Number u{1}, w{2};
    (u = w).set(3);
    if (u.i != 3 || w.i != 2) return 9;
    Vec4 v[2]{};
    i = 1;
    (v[--i] = Vec4{1, 1, 1, 1}) += 1;
    if (v[0][0] != 2 || v[1][0] != 0) return 10;

    Item copy = (a[0] = a[1]);
    copy.set(1);
    if (a[0].n != 10) return 11;
    a[1].n = 30, i = 1;
    if ((a[--i] = a[i]).get() != 30 || a[0].n != 30) return 12;  // the value comes first

    // A parameter is a copy, and `&` functions are called.
    if (by_value((a[2] = a[1])) != 80 || a[2].n != 30) return 13;
    if (by_value((copy = a[1])) != 80 || copy.n != 30) return 14;
    Taken t{1}, from{2};
    if ((t = from).take() != 2 || t.n != 2) return 15;

    // The result is an lvalue even if the left operand is not.
    if ((static_cast<Taken&&>(t) = from).take() != 2 || t.n != 2) return 16;
    if ((Taken{1} = from).take() != 2) return 17;
    static_assert(std::is_same_v<decltype((Taken{1} = from)), Taken&>);
    Taken x{1}, y{3}, z{5};
    (x = y) = (x = z);  // the right operand is `x`, which is 3 after `x = y`
    if (x.n != 3) return 18;
    Vec more_items{{1, 2}}, other{{3, 4}};
    for (int& k : (more_items = other).v) k = 9;
    return more_items.v[0] == 9 && other.v[0] == 3 ? 0 : 19;
}
