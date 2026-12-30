// 'A::f(x)' in a member function ranks static and non-static members together.
struct Text {
    int n;
    Text(const char*) : n(3) {}
};

struct A {
    int z = 100;
    static int f(int) { return 1; }
    int f(double) { return z + 2; }
    template<class T>
    int g(T) { return z + 3; }
    static int g(int) { return 4; }
    static int h(const char*) { return 5; }
    int h(...) { return z + 6; }
    static int k(long) { return 7; }
    int k(Text) { return z + 8; }

    int exact() { return A::f(1); }
    int object() { return A::f(1.5); }
    int over_template() { return A::g(1) * 1000 + A::g('c'); }
    int over_ellipsis() { return A::h("x"); }
    int constant(int) const { return A::k(1) * 10 + A::f(2); }
    static int no_object() { return A::f(3) * 10 + A::k(3); }
};

template<class T>
concept Small = sizeof(T) == 1;

struct C {
    template<class T>
    static int f(T) { return 1; }
    template<class T>
        requires(sizeof(T) == 4)
    int f(T) { return 2; }
    template<Small T>
    static int f(T) { return 3; }
    int g(int*) { return 4; }
    static int g(const int*) { return 5; }

    int qualified() { return C::f(1) * 100 + C::f('c') * 10 + C::f(1.0); }
    int plain() { return f(1) * 100 + this->f('c') * 10 + f(1.0); }
    int braces() {
        int i = 0;
        const int c = 0;
        return C::g({&i}) * 10 + g({&c});
    }
};

struct D {
    int w = 5;
    int f(const void*) { return w; }
    static int f(bool) { return 3; }
    int g(int*) { return 2; }
    static int g(const int* const&) { return 1; }
    int braces() {
        int i = 0;
        return D::f({&i}) * 10 + D::g({&i});
    }
};

int pointer_or_bool(bool) { return 2; }
int pointer_or_bool(const void*) { return 1; }

template<class T>
struct B : A {
    using Base = A;
    int exact() { return Base::f(1) * 1000 + A::f(1.5); }
    int over_template() const { return A::g(T(1)); }
};

int main() {
    A a;
    if (a.exact() != 1 || a.object() != 102) return 1;
    if (a.over_template() != 4103 || a.over_ellipsis() != 5) return 2;
    if (a.constant(0) != 71 || A::no_object() != 17) return 3;
    B<int> b;
    if (b.exact() != 1102 || b.over_template() != 4) return 4;
    C c;
    if (c.qualified() != 231 || c.plain() != 231 || c.braces() != 45) return 5;
    int i = 0;
    if (D().braces() != 52 || pointer_or_bool({&i}) != 1) return 6;
    return 0;
}
