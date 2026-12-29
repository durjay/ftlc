// The result of `l = v` as an lvalue: `v` is evaluated before `l`, and `l` is evaluated once.

struct P {
    int x, y;
};
struct B {
    unsigned x : 5, y : 9;
};
struct N {
    N* next;
    int v;
};

static P make(int i) { return {i, i * 10}; }
static void add(int& r, int n) { r += n; }

static constexpr int folded() {
    int a[4]{0, 1, 2, 3}, i = 3;
    (a[--i] = i) += 5;
    (a[a[0]] = 3) += 1;
    return a[0] * 10 + a[2];
}
static_assert(folded() == 48);

template <class T>
static bool ordered() {
    T a[4]{};
    int i = 3;
    (a[--i] = i) += 5;
    if (a[2] != 8 || i != 2) return false;
    (a[i--] = i) *= 3;
    if (a[1] != 0 || a[2] != 6 || i != 1) return false;
    ++(a[--i] = i);
    return a[0] == 2 && a[1] == 0;
}

template <class A, class B>
constexpr bool chains = requires(A* a, A x, B y) { (a[0] = x) = y; };
static_assert(chains<char*, char*> && chains<const char*, char*> && !chains<char*, const char*>);

int main() {
    if (!ordered<int>() || !ordered<char>() || !ordered<long long>() || !ordered<double>()) return 1;

    int a[4]{}, i = 3;
    (a[--i] = i) <<= 3;
    if (a[2] != 24) return 2;
    (a[--i] = i)++;
    if (a[1] != 3) return 3;
    int& r = (a[--i] = i);
    r += 5;
    if (a[0] != 6) return 4;
    i = 2;
    add(a[i--] = i, 7);
    if (a[2] != 9 || a[1] != 3) return 5;
    int k = 0, j = 1;
    (a[(k++, j)] = k) -= 0;
    if (a[1] != 0) return 6;

    // The store changes the index that chose the element.
    int s[4]{0, 1, 2, 3};
    (s[s[0]] = 3) += 1;
    if (s[0] != 4 || s[3] != 3) return 7;
    s[0] = 0;
    (s[s[0]] = 3) = 2;
    if (s[0] != 2 || s[3] != 3) return 8;
    N z{nullptr, 3}, y{&z, 2}, x{&y, 1}, *p = &x;
    (p->next = p->next->next)->v += 5;
    if (x.next != &z || z.v != 8 || y.v != 2) return 9;

    B b[4]{};
    i = 3;
    (b[--i].y = i) += 5;
    if (b[2].y != 8) return 10;
    ++(b[i].y = i--);
    if (b[1].y != 3 || b[2].y != 8) return 11;

    P q[4]{{1, 1}, {2, 2}, {3, 3}, {4, 4}};
    i = 3;
    (q[--i] = q[i]).x += 5;
    if (q[2].x != 9 || q[2].y != 4) return 12;
    P& t = (q[--i] = make(i));
    t.y++;
    if (q[1].x != 2 || q[1].y != 21) return 13;
    (q[i--] = q[3]) = make(7);
    if (i != 0 || q[1].x != 7 || q[0].x != 1) return 14;
    int n = 1;
    (q[n] = P{1, 2}) = (q[1] = P{3, 4});
    if (q[1].x != 1) return 15;
    i = 3;
    (q[--i] = q[0]) = {i, 5};
    if (q[2].x != 3 || q[2].y != 5 || i != 2) return 16;
    P w{};
    (w = P{7, 8}) = P{w.x + 3, w.y};
    i = 1;
    (i = 5) = {i + 2};
    return w.x == 3 && w.y == 0 && i == 3 ? 0 : 17;
}
