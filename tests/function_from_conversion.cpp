// A class that converts to a std::function can be used wherever one is expected.
#include <functional>
#include <map>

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

int main() {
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
    // The assignment prefers the call operator.
    const Both b;
    f = b;
    return f() != 1;
}
