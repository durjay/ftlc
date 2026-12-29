// `l = r` evaluates `r` before `l` (C++17), also for a class whose assignment is implicit.
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Text {
    std::string s;
};
struct Derived : Text {
    int n = 0;
};
struct Virtual {
    int n = 0;
    virtual int f() { return n; }
};
struct Owner {
    std::unique_ptr<int> p;
};
struct Outer {
    int n;
    Text t;
};

static int calls;
static int next() { return calls++; }

template <class T>
static bool ordered(T a, T b, T c) {
    T v[3]{a, b, c};
    int i = 2;
    v[--i] = v[i];
    if (i != 1 || !(v[1] == c) || !(v[2] == c)) return false;
    T* p = v + 1;
    *--p = *p;
    if (p != v || !(v[0] == c)) return false;
    v[0] = a, v[1] = b;
    calls = 0;
    v[next()] = v[next()];
    return calls == 2 && v[0] == a && v[1] == a;
}

int main() {
    using Pair = std::pair<std::string, int>;
    using Map = std::map<int, int>;
    if (!ordered(Pair("a", 1), Pair("b", 2), Pair("c", 3))) return 1;
    if (!ordered(Map{{1, 1}}, Map{{2, 2}}, Map{{3, 3}})) return 2;

    int i = 2;
    Text a[3]{{"a"}, {"b"}, {"c"}};
    a[--i] = a[i];
    if (a[1].s != "c" || i != 1) return 3;
    a[--i] = std::move(a[i]);
    if (a[0].s != "c" || !a[1].s.empty() || i != 0) return 4;
    a[i++] = Text{std::to_string(i)};
    if (a[0].s != "0") return 5;

    std::vector<Derived> d(3);
    d[2].s = "x", d[2].n = 7, i = 2;
    d[--i] = d[i];
    if (d[1].s != "x" || d[1].n != 7) return 6;

    Virtual v[2];
    v[1].n = 5, i = 1;
    v[--i] = v[i];
    if (v[0].n != 5) return 7;

    Owner o[2];
    o[1].p = std::make_unique<int>(8), i = 1;
    o[--i] = std::move(o[i]);
    if (!o[0].p || *o[0].p != 8 || o[1].p) return 8;
    o[i++] = Owner{std::make_unique<int>(i)};
    if (*o[0].p != 0 || i != 1) return 9;
    o[i].p = std::make_unique<int>(6);
    o[--i] = std::move((next(), o[i]));
    if (*o[0].p != 6 || o[1].p) return 10;

    Pair s[4]{{"0", 0}, {"1", 1}, {"2", 2}, {"3", 3}};
    int k = 0;
    i = 3;
    (s[k++] = s[--i]) = (next(), s[i]);  // the outer right operand comes first
    if (s[0].second != 3 || s[0].first != "3" || i != 2 || k != 1) return 12;

    Outer q[2]{{1, {"y"}}, {2, {"z"}}};
    i = 1;
    q[--i].t = q[i].t;
    return q[0].t.s == "z" && q[0].n == 1 ? 0 : 11;
}
