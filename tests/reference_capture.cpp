// `[&r = e]` binds to the object that `e` names, not to a copy.
#include <string>
#include <utility>

struct Item {
    int v = 1;
};

template <class T> concept Capturable = requires(T t) { [&r = (0, static_cast<T&&>(t))] {}; };
static_assert(!Capturable<int>);

int main() {
    int v = 1, n = 0;
    auto a = [&r = ++v] { r += 10; };
    a();
    if (v != 12) return 1;
    auto b = [&r = (n++, v)] { r += 10; };
    b();
    if (v != 22 || n != 1) return 2;
    auto c = [&r = v = 5] { r++; };
    c();
    if (v != 6) return 3;
    auto d = [&r(--v)](auto x) { r += x; };
    d(4);
    if (v != 9) return 4;
    Item x, y;
    auto e = [&r = (n++, x)] { r.v = 8; };
    e();
    auto f = [&r = y = x] { r.v++; };
    f();
    if (x.v != 8 || y.v != 9) return 5;
    std::string s = "s", t = "t";
    auto g = [&r = s = t] { r += "x"; };
    g();
    if (s != "tx") return 6;
    auto h = [&r = n > 1 ? v : n] { r = 40; };
    h();
    return v != 40;
}
