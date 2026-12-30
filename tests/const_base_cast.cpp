// A cast to `const Base&&` from a derived object keeps the const.
#include <string>
#include <type_traits>
#include <vector>

struct Pad {
    long n = 5;
};
struct Base {
    std::string s = "a string that is too long to be stored inline";
};
struct Derived : Pad, Base {};
struct Virtual : virtual Base {};
struct List : std::vector<int> {
    using std::vector<int>::vector;
};

int which(Base&&) { return 1; }
int which(const Base&&) { return 2; }
int which(const Base&) { return 3; }
template <class To, class From> To&& forward_as(From& f) { return static_cast<To&&>(f); }

int main() {
    Derived d;
    const Derived c;
    Virtual v;
    if (which(static_cast<const Base&&>(d)) != 2 || which(static_cast<const Base&&>(c)) != 2) return 1;
    if (which(static_cast<const Base&&>(v)) != 2 || which(forward_as<const Base>(d)) != 2) return 2;
    if (which(static_cast<Base&&>(d)) != 1 || which(static_cast<const Base&>(d)) != 3) return 3;

    Base a(static_cast<const Base&&>(d)), b(static_cast<const Base&&>(c)), e(static_cast<const Base&&>(v));
    if (d.s.empty() || c.s.empty() || v.s.empty() || a.s != d.s || b.s != d.s || e.s != d.s) return 4;
    List l{1, 2, 3};
    std::vector<int> w(static_cast<const std::vector<int>&&>(l));
    if (l.size() != 3 || w.size() != 3) return 5;

    Base m(static_cast<Base&&>(d));
    return !d.s.empty() || m.s != a.s;
}
