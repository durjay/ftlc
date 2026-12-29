// The right operand of a compound assignment is evaluated before the left one, also if only the left one has side effects.
#include <string>
#include <vector>

struct S {
    int x;
    unsigned bits : 7;
};

constexpr int constant() {
    int a[] = {1, 2, 3}, i = 0;
    a[i++] += i;
    a[i++] *= i;
    return a[0] * 100 + a[1] * 10 + i;
}
static_assert(constant() == 122);

struct Number {
    const int* p;
    operator int() const { return *p; }
};

template <class T> T sum(T* p, int n) {
    T s{};
    for (int i = 0; i < n;) s += p[i++] += T(i);
    return s;
}

int calls = 0;
int& next(int* a) { return a[calls++]; }

int global[] = {10, 20}, at = 0, result = (global[at++] += at);

int main() {
    int a[] = {10, 20, 30, 40}, i = 0;
    a[i++] += i;
    a[i++] <<= i;
    a[i--] -= i;
    if (a[0] != 10 || a[1] != 40 || a[2] != 28 || i != 1) return 1;
    int* p = a;
    *p++ += *p;
    *p++ += int(p - a);
    if (a[0] != 20 || a[1] != 41 || p != a + 2) return 2;
    S s[] = {{1, 5}, {2, 6}}, *q = s;
    q++->bits += q->x;
    (--q)->x += int(q - s);
    if (s[0].bits != 6 || s[0].x != 2 || q != s) return 3;
    double d[] = {1, 2};
    i = 0;
    d[i++] *= i + 2;
    if (d[0] != 2 || constant() != 122 || result != 10) return 4;
    next(a) += calls;
    if (a[0] != 20 || calls != 1) return 5;
    long l[] = {1, 2, 3};
    if (sum(l, 3) != 9 || l[0] != 1 || l[2] != 5) return 6;
    std::vector<int> v{1, 2};
    std::string text = "ab";
    i = 0;
    v[i++] += i;
    text[i++] += i;
    if (v[0] != 1 || text != "ac") return 7;
    i = 0;
    int& r = a[i++] += i;
    r++;
    a[i++] += a[i++] += i;
    if (a[0] != 21 || a[1] != 42 || a[2] != 70 || i != 3) return 8;
    int n[] = {-10, -20};
    i = 0;
    n[i++] /= s[0].bits;
    n[i++] %= s[0].bits;
    i = 0;
    ((s[i++].bits += i) += i) -= n[1];
    if (n[0] != -1 || n[1] != -2 || s[0].bits != 8 || i != 1) return 9;
    i = 0;
    a[i++] += Number{&i};
    v[i++] /= s[0].bits;
    if (a[0] != 21 || v[1] != 0 || i != 2) return 10;
    n[0] = -10;
    n[0] /= s[0].bits++;  // its value is not a bit-field, but unsigned
    return unsigned(n[0]) != (0u - 10) / 8 || s[0].bits != 9 ? 11 : 0;
}
