// A default member initializer ranks static and non-static functions together, also without a constructor of the class.
#include <string>

struct A {
    int w = 5;
    static int f(int) { return 1; }
    int f(double) { return w + 2; }
    template<class T>
    int f(T*) { return w + 3; }
    static std::string name(int) { return "s"; }
    std::string name(const char* p) { return p + std::to_string(w); }

    int a = f(1.0);
    int b = f(1);
    int c{f(&w) * 2};
    int d = [this] { return f(2.0); }();
    std::string e = name("x");
};

struct Base {
    int w = 4;
    static int g(int) { return 1; }
    int g(double) { return w; }
};

template<class T>
struct Derived : Base {
    static int h(T) { return 3; }
    T v = g(1.0) * 10 + g(1);
    T u = h(1);
};

struct Later {
    int j = f(1.0);
    int w = 6;
    static int f(int) { return 1; }
    int f(double) { return 9; }
};

struct Outer {
    static int k(int) { return 7; }
    int k(double) { return 8; }
    struct Inner {
        int j = k(1);
    };
};

struct Constant {
    int w = 5;
    static constexpr int f(int) { return 1; }
    constexpr int f(double) const { return w + 2; }
    int j = f(1.0);
};
static_assert(Constant{}.j == 7);
static_assert(Constant{6}.j == 8);

int main() {
    A a;
    if (a.a != 7 || a.b != 1 || a.c != 16 || a.d != 7 || a.e != "x5") return 1;
    if (A{8}.a != 10 || (new A)->a != 7) return 2;
    Derived<int> d;
    if (d.v != 41 || d.u != 3) return 3;
    if (Later().j != 9 || Outer::Inner().j != 7) return 4;
    return 0;
}
