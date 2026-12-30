// A braced list can be assigned to a const object only if its operator= is const.
#include <map>

struct Point {
    int x, y;
};
struct Proxy {
    int* p;
    const Proxy& operator=(Point v) const {
        *p = v.x + v.y;
        return *this;
    }
};
struct Derived : Proxy {
    using Proxy::operator=;
};
struct Explicit {
    int* p;
    void operator=(this const Explicit& self, Point v) { *self.p = v.x * v.y; }
};
struct Cache {
    mutable Point last{1, 2};
    void set() const { last = {5, 6}; }
};
template <class T> concept Resettable = requires(T& t) { t = {}; };
static_assert(Resettable<Point> && !Resettable<const Point>);
static_assert(Resettable<std::map<int, int>> && !Resettable<const std::map<int, int>>);

int main() {
    int n = 0;
    const Proxy q{&n};
    q = {3, 4};
    if (n != 7) return 1;
    const Derived d{{&n}};
    d = {5, 4};
    if (n != 9) return 2;
    const Explicit e{&n};
    e = {5, 4};
    if (n != 20) return 3;
    const Cache c;
    c.set();
    return c.last.y != 6;
}
