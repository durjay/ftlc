// The argument of `at()` is evaluated before the size and the address of the elements are read.
#include <stdexcept>
#include <string>
#include <vector>

struct Counted {
    std::vector<int> items = {1, 2, 3};
    int add(int n) {
        items.push_back(n);
        return (int)items.size() - 1;
    }
    int last(int n) { return items.at(add(n)); }
};

constexpr int folded() {
    std::vector<int> v = {1, 2, 3};
    return v.at((v.push_back(4), 3));
}
static_assert(folded() == 4);

template <class C> bool throws(C& c, std::size_t n) {
    try {
        (void)c.at((c.pop_back(), n));
    } catch (const std::out_of_range&) {
        return true;
    }
    return false;
}

int main() {
    std::vector<int> v = {1, 2, 3};
    if (v.at((v.push_back(4), 3)) != 4) return 1;
    for (int n = 5; n < 200; ++n)  // with and without new storage
        if (v.at((v.push_back(n), n - 1)) != n) return 2;
    v.at((v.push_back(0), 199)) = 200;
    v.at((v.push_back(0), 200)) += 201;
    if (v[199] != 200 || v[200] != 201) return 3;

    std::string s = "abc";
    if (s.at((s.push_back('d'), 3)) != 'd') return 4;
    if (s.at((s.append(100, 'x'), 103)) != 'x') return 5;

    std::vector<bool> b = {false, false};
    if (!b.at((b.push_back(true), 2))) return 6;

    std::vector<std::string> t = {"a"};
    if (t.at((t.push_back("b"), 1)) != "b") return 7;
    Counted c;
    if (c.last(7) != 7 || c.last(8) != 8) return 8;

    // An argument that makes the container smaller.
    if (!throws(v, 200) || !throws(s, 103) || !throws(b, 2) || !throws(t, 1)) return 9;

    // The container is chosen before the argument.
    std::vector<int> x = {1, 2}, y = {3, 4, 5}, *p = &x;
    if (p->at((p = &y, 1)) != 2) return 10;
    int i = 0;
    std::vector<std::vector<int>> rows = {{0, 1}, {10, 11}};
    if (rows[i].at(++i) != 1 || rows.at(i).at(i--) != 11 || i != 0) return 11;
    long k = 0, n = 0;
    if (rows[i].at(i = 1) != 1 || rows[i].at(k += 1) != 11 || rows[k].at(n = --k) != 10 || n != 0) return 12;
    if (s.at(k++) != 'a' || s.at((k += 1) + (n = 1)) != 'x' && s.at(1) != 'b') return 13;
    return 0;
}
