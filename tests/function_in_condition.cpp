// A condition can declare a std::function with `=`.
#include <functional>

using Fn = std::function<int()>;

int live = 0;
struct Number {
    int n;
    Number(int n) : n(n) { ++live; }
    Number(const Number& o) : n(o.n) { ++live; }
    ~Number() { --live; }
    int operator()() const { return n; }
};
Fn make(int n) {
    if (n <= 0) return nullptr;
    return Number(n);
}

int main() {
    if (Fn f = make(3)) {
        if (f() != 3) return 1;
    } else return 2;
    if (const Fn f = make(0)) return 3;
    int n = 3, sum = 0;
    while (Fn f = make(n--)) sum += f();
    if (sum != 6) return 4;
    for (int i = 2; Fn f = make(i); --i) sum += f();
    if (sum != 9) return 5;
    if (int k = 4; Fn f = make(k)) sum += f();
    if (sum != 13) return 6;
    return live;
}
