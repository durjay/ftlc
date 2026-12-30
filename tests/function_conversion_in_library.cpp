// A class that converts to std::function can be used to construct one inside a library type.
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

using Fn = std::function<int()>;

struct Source {
    int n;
    operator Fn() const {
        return [n = n] { return n; };
    }
};
struct Explicit {
    explicit operator Fn() const {
        return [] { return 20; };
    }
};
struct Both {
    int operator()() const { return 30; }
    operator Fn() const {
        return [] { return 31; };
    }
};
struct Derived : Fn {
    using Fn::Fn;
};
struct ToDerived {
    bool empty;
    operator Derived() const { return empty ? Derived() : Derived([] { return 50; }); }
};
class Hidden {
    operator Fn() const { return nullptr; }

public:
    int operator()() const { return 40; }
};

struct Virtual {
    virtual operator Fn() const {
        return [] { return 60; };
    }
};
struct More : Virtual {
    operator Fn() const override {
        return [] { return 61; };
    }
};
struct Keeps {
    Derived d{[] { return 70; }};
    operator const Derived&() const { return d; }
};
struct Holder { Fn f; };
template <class T> concept Braces = requires(T t) { Holder{t}; };

int main() {
    Source s{4};
    std::vector<Fn> v;
    v.emplace_back(s);
    v.emplace_back(Explicit());
    v.emplace_back(Both());
    v.emplace_back(Hidden());
    if (v[0]() != 4 || v[1]() != 20 || v[2]() != 30 || v[3]() != 40) return 1;

    std::optional<Fn> o = s;
    std::optional<Fn> e;
    e.emplace(Source{5});
    if ((*o)() != 4 || (*e)() != 5) return 2;
    if ((*std::make_unique<Fn>(s))() != 4 || (*std::make_shared<Fn>(s))() != 4) return 3;

    std::pair<int, Fn> p(1, s);
    std::tuple<Fn, int> t(s, 1);
    if (p.second() != 4 || std::get<0>(t)() != 4) return 4;

    std::map<int, Fn> m{{1, s}};
    m.emplace(2, Source{6});
    m.try_emplace(3, Source{7});
    if (m[1]() != 4 || m[2]() != 6 || m[3]() != 7) return 5;

    std::variant<int, Fn> w;
    w.emplace<1>(s);
    std::vector<Source> many{{1}, {2}};
    std::vector<Fn> all(many.begin(), many.end());
    if (std::get<1>(w)() != 4 || all[1]() != 2) return 6;

    std::vector<Fn> x;
    x.emplace_back(ToDerived{true});
    x.emplace_back(ToDerived{false});
    if (x[0] || x[1]() != 50) return 7;

    More more;
    Virtual& r = more;
    v.emplace_back(r);
    if (v.back()() != 61 || Braces<Explicit>) return 8;

    Keeps keeps;
    v.emplace_back(keeps);
    v.emplace_back(keeps);
    return !keeps.d || v.back()() != 70;
}
