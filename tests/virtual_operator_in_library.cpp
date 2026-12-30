// Library code calls the overrider of a virtual operator= or conversion operator.
#include <algorithm>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

struct Base {
    int n = 0;
    Base() {}
    Base(const Base&) = default;
    virtual ~Base() {}
    virtual Base& operator=(const Base& o) { n = o.n + 1; return *this; }
    virtual Base& operator=(int k) { n = k; return *this; }
    virtual operator int() const { return 1; }
    virtual operator std::string() const { return "base"; }
    virtual explicit operator bool() const { return false; }
};
struct Derived : Base {
    Derived& operator=(const Base& o) override { n = o.n + 10; return *this; }
    Derived& operator=(int k) override { n = k * 100; return *this; }
    operator int() const override { return 2; }
    operator std::string() const override { return "derived"; }
    explicit operator bool() const override { return true; }
};

int main() {
    Derived d;
    Base& r = d;
    if (*std::make_unique<int>(r) != 2 || *std::make_shared<int>(r) != 2) return 1;
    std::vector<int> v;
    v.emplace_back(r);
    std::optional<int> o;
    o.emplace(r);
    std::pair<int, int> p(r, 1);
    if (v[0] != 2 || *o != 2 || p.first != 2) return 2;
    std::vector<std::string> s;
    s.emplace_back(r);
    if (s[0] != "derived") return 3;
    if (std::logical_not<Base>()(r)) return 4;

    Base source;
    source.n = 5;
    std::exchange(r, source);
    if (d.n != 15) return 5;
    std::exchange(r, 3);
    if (d.n != 300) return 6;
    std::copy(&source, &source + 1, &r);
    if (d.n != 15) return 7;
    d.n = 0;
    std::fill_n(&r, 1, source);
    if (d.n != 15) return 8;

    Base plain;
    std::copy(&source, &source + 1, &plain);
    return plain.n != 6;
}
