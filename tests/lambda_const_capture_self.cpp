// A closure with a const capture can be passed as an explicit object parameter by value.
struct Pair {
    const int a;
    int b;
};

template <class L> struct Derived : L {
    int m = 1;
    Derived(L l, int) : L(l) {}
    Derived(const Derived&) = default;
    template <class T> Derived(T&& t) : L(t), m(9) {}
};

int alive = 0;
struct Temporary {
    Temporary() { ++alive; }
    ~Temporary() { --alive; }
};
struct Counted {
    int v = 1;
    Counted() = default;
    Counted(const Counted& o, const Temporary& = Temporary()) : v(o.v + alive) {}
    ~Counted() {}
};

int main() {
    volatile int source = 4;
    const int step = source;
    auto sum = [step](this auto self, int n) -> int { return n ? self(n - 1) + step : 0; };
    if (sum(3) != 12) return 1;

    const Pair p{source, 2};
    auto pair = [p](this auto self, int n) -> int { return n ? self(n - 1) + p.a * p.b : 0; };
    if (pair(2) != 16) return 2;

    // The parameter is a copy, so the closure keeps its own value.
    auto count = [step, n = 0](this auto self, int k) -> int { n += step; return k ? self(k - 1) : n; };
    if (count(2) != 12 || count(0) != 4) return 3;

    auto inner = [step] { return step; };
    auto outer = [inner](this auto self, int n) -> int { return n ? self(n - 1) + inner() : 0; };
    if (outer(2) != 8) return 4;

    // A const object is copied with the copy constructor, not with the template.
    auto get = [step](this auto self) { return self.m; };
    Derived<decltype(get)> d(get, 0);
    d.m = 2;
    const auto& e = d;
    if (e() != 2 || d() != 9) return 5;

    // A temporary that the copy constructor needs is destroyed after the copy.
    auto counted = [c = Counted()](this auto self) { return c.v * 10 + alive; };
    return counted() != 20 || alive != 0;
}
