// Taking a base from a const object must not change that object.
#include <string>
#include <utility>

struct Base {
    std::string s = "a string that is too long to be stored inline";
};
struct Derived : Base {
    int k = 1;
};
struct Holder {
    Base b;
    Holder(const Derived& d) : b(std::move(d)) {}
};
struct Overload {
    int from = 0;
    Overload() {}
    Overload(const Overload&) : from(1) {}
    Overload(Overload&&) : from(2) {}
    Overload(const Overload&&) : from(3) {}
};
struct Wrapped : Overload {};

int main() {
    const Derived d;
    const auto n = d.s.size();
    Base a(std::move(d));
    if (d.s.size() != n || a.s.size() != n) return 1;
    Base b = std::move(d);
    if (d.s.size() != n || b.s.size() != n) return 2;
    Base c;
    c = std::move(d);
    if (d.s.size() != n || c.s.size() != n) return 3;
    Holder h(d);
    if (d.s.size() != n || h.b.s.size() != n) return 4;
    auto f = [](Base x) { return x.s.size(); };
    if (f(std::move(d)) != n || d.s.size() != n) return 5;

    const Wrapped w;
    Wrapped v;
    if (Overload(w).from != 1 || Overload(std::move(w)).from != 3 || Overload(std::move(v)).from != 2) return 6;

    Derived e;
    Base g(std::move(e));
    return e.s.size() || g.s.size() != n;
}
