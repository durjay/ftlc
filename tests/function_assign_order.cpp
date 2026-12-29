// The right operand of an assignment to a std::function is evaluated first.
#include <functional>
#include <utility>

using Fn = std::function<int()>;

template <int N> int number() { return N; }

struct Table {
    Fn f[4] = {number<0>, number<1>, number<2>, number<3>};
    int i = 2;
    Fn get() { return f[i]; }
    bool is(int k, int value) { return f[k]() == value && i == 1; }
};

int main() {
    Table a;
    a.f[--a.i] = a.f[a.i];
    if (!a.is(1, 2) || a.f[2]() != 2) return 1;
    Table b;
    b.f[--b.i] = std::move(b.f[b.i]);
    if (!b.is(1, 2)) return 2;
    Table c;
    c.f[--c.i] = [i = c.i] { return 10 + i; };
    if (!c.is(1, 12)) return 3;
    Table d;
    int big[9] = {5};
    d.f[--d.i] = [i = d.i, big] { return big[0] + i; };
    if (!d.is(1, 7)) return 4;
    int (*p[])() = {number<4>, number<5>, number<6>};
    Table e;
    e.f[--e.i] = p[e.i];
    if (!e.is(1, 6)) return 5;
    std::function<long()> o[] = {number<7>, number<8>, number<9>};
    Table g;
    g.f[--g.i] = o[g.i];
    if (!g.is(1, 9)) return 6;
    Table h;
    h.f[--h.i] = h.get();
    if (!h.is(1, 2)) return 7;
    Table k;
    k.f[k.i--] = nullptr;
    if (k.f[2] || k.i != 1) return 8;
    // The value is copied after the left operand is evaluated.
    int (*r)() = number<4>;
    Fn m[2];
    m[(r = number<5>, 0)] = r;
    if (m[0]() != 5) return 9;
    int n = 1;
    auto next = [n]() mutable { return n++; };
    m[next()] = next;
    if (m[1]() != 2) return 10;
    Table o1;
    o1.f[--o1.i] = {o1.f[o1.i]};
    if (!o1.is(1, 2)) return 11;
    return 0;
}
