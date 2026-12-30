// Only a std::function that is not const can be assigned to.
#include <functional>

using Fn = std::function<int()>;
int one() { return 1; }
int two() { return 2; }

struct Handler {
    mutable Fn last = one;
    Fn* target;
    void set() const {
        last = two;
        *target = two;
    }
};
template <class T, class U> concept Assignable = requires(T& t, U u) { t = u; };
static_assert(Assignable<Fn, int (*)()> && !Assignable<const Fn, int (*)()>);
static_assert(Assignable<Fn, Fn> && !Assignable<const Fn, Fn>);

int main() {
    Fn f = one;
    const Handler h{one, &f};
    h.set();
    if (h.last() != 2 || f() != 2) return 1;
    auto l = [f]() mutable {
        f = one;
        return f();
    };
    return l() != 1;
}
