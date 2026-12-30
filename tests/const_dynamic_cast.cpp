#include <type_traits>
#include <typeinfo>
#include <utility>

struct Base {
    int from = 0;
    Base() {}
    Base(const Base&) : from(1) {}
    Base(Base&&) : from(2) {}
    virtual ~Base() {}
};
struct Derived : Base {};
struct Other { virtual ~Other() {} };
struct Both : Base, Other {};

template <class T> bool constant(T&) { return std::is_const_v<T>; }

int main() {
    const Derived d;
    const Base& r = d;
    Derived a = std::move(dynamic_cast<const Derived&>(r));
    Base b = std::move(dynamic_cast<const Derived&>(r));
    Base c = std::move(dynamic_cast<const Base&>(d));
    if (a.from != 1 || b.from != 1 || c.from != 1) return 1;

    Derived m;
    Base& mr = m;
    Derived e = std::move(dynamic_cast<Derived&>(mr));
    Derived f = std::move(dynamic_cast<const Derived&>(mr));
    if (e.from != 2 || f.from != 1) return 2;

    const Both both;
    const Base& br = both;
    if (!constant(dynamic_cast<const Derived&>(r)) || !constant(dynamic_cast<const Other&>(br))) return 3;
    if (constant(dynamic_cast<Derived&>(mr)) || !constant(dynamic_cast<const Derived&>(mr))) return 4;
    static_assert(std::is_same_v<decltype(dynamic_cast<const Derived&>(mr)), const Derived&>);
    static_assert(std::is_same_v<decltype(dynamic_cast<Derived&>(mr)), Derived&>);

    try {
        (void)dynamic_cast<const Both&>(r);
        return 5;
    } catch (const std::bad_cast&) {
    }
}
