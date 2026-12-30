// A class that converts to a std::function can be used wherever one is expected.
#include <functional>
#include <map>
#include <thread>
#include <tuple>
#include <type_traits>

using Fn = std::function<int()>;

struct Source {
    int n;
    operator Fn() const {
        return [n = n] { return n; };
    }
};
struct Both {
    int operator()() const { return 1; }
    operator Fn() const {
        return [] { return 2; };
    }
};
int call(Fn f) { return f(); }
int call_ref(const Fn& f) { return f(); }

namespace library {
using Fn = std::function<int()>;
struct Source {
    operator Fn() const { return [] { return 4; }; }
};
struct Other {};
int by_value(Fn f) { return f(); }
int by_ref(const Fn& f) { return f(); }
int by_lvalue(Fn& f) { return f(); }

bool works() {
    static_assert(std::is_invocable_v<decltype(by_value), Source> && std::is_invocable_v<decltype(by_ref), Source&>);
    static_assert(!std::is_invocable_v<decltype(by_lvalue), Source> && !std::is_invocable_v<decltype(by_value), Other>);
    Source s;
    int seen = 0;
    std::thread([&](Fn f) { seen = f(); }, s).join();
    std::function<int(Source)> outer = by_value;
    return seen == 4 && outer(s) == 4 && std::invoke(by_value, s) == 4 && std::bind(by_value, s)() == 4
        && std::apply(by_ref, std::tuple<Source>(s)) == 4;
}

struct Private {
    int operator()() const { return 1; }

private:
    operator Fn() const { return [] { return 2; }; }
};
struct Holder {
    Fn fn = [] { return 1; };
    operator Fn&() { return fn; }
};
void set(Fn& f) { f = [] { return 9; }; }
struct Generic {
    template <class R> operator std::function<R()>() const { return [] { return R(8); }; }
};
struct Throws {
    operator Fn() const { throw 1; }
};

bool keeps_objects() {
    Private p;
    Fn f;
    f = p;
    if (f() != 1) return false;
    Holder h;
    set(h);
    if (h.fn() != 9) return false;
    static_assert(!std::is_convertible_v<Source, Fn&>);
    static_assert(!std::is_convertible_v<Holder&, Fn&&>);
    std::tuple<Fn, int> pair;
    pair = std::tuple<Generic, int>(Generic{}, 1);
    if (std::get<0>(pair)() != 8) return false;
    Fn counter = [n = 0]() mutable { return ++n; };
    const auto r = std::ref(counter);
    if (by_ref(r) != 1 || by_ref(r) != 2 || counter() != 3) return false;
    std::map<int, Fn> m;
    try {
        m[1] = Throws{};
    } catch (int) {
    }
    return m.empty();
}
}  // namespace library

int main() {
    if (!library::works()) return 20;
    if (!library::keeps_objects()) return 21;
    Fn f;
    f = Source{3};
    if (f() != 3) return 1;
    const Source s{4};
    f = s;
    if (f() != 4) return 2;
    if (call(Source{5}) != 5 || call(s) != 4) return 3;
    if (call_ref(Source{6}) != 6 || call_ref(s) != 4) return 4;
    std::map<int, Fn> m;
    m[1] = Source{7};
    if (m[1]() != 7) return 5;
    Fn g = {Source{8}};
    if (g() != 8 || call({Source{9}}) != 9 || call_ref({s}) != 4) return 6;
    g = {s};
    if (g() != 4) return 7;
    // The assignment and the list prefer the call operator.
    const Both b;
    Fn h = {b};
    if (h() != 1) return 8;
    f = b;
    return f() != 1;
}
