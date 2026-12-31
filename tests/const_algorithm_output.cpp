// Algorithms do not write through iterators to const elements. Each case of REJECT (1 to 12) must be a compile error;
// without REJECT the program compiles and exits with 0.
#include <algorithm>
#include <deque>
#include <iterator>
#include <map>
#include <memory>
#include <numeric>
#include <set>
#include <string>
#include <vector>

// Can be assigned even if it is const.
struct Slot {
    mutable int n = 0;
    Slot(int n = 0) : n(n) {}
    Slot(const Slot& o) : n(o.n) {}
    const Slot& operator=(const Slot& o) const { return n = o.n, *this; }
};

#ifndef REJECT
#define REJECT 0
#endif

int main() {
    int a[3] = {1, 2, 3};
    const int* p = a;
    const std::vector<int> v{1, 2, 3};
    const std::vector<std::string> words{"a", "b"};
    const std::deque<int> d{1, 2, 3};
    std::set<int> s{1, 2, 3};
#if REJECT == 1
    std::fill(v.begin(), v.end(), 9);
#elif REJECT == 2
    std::fill(p, p + 3, 9);
#elif REJECT == 3
    std::copy(a, a + 3, v.begin());
#elif REJECT == 4
    std::transform(a, a + 3, s.begin(), [](int x) { return x + 1; });
#elif REJECT == 5
    std::iota(d.begin(), d.end(), 7);
#elif REJECT == 6
    std::sort(p, p + 3);
#elif REJECT == 7
    std::stable_sort(p, p + 3, std::greater<int>());
#elif REJECT == 8
    std::reverse(p, p + 3);
#elif REJECT == 9
    std::fill(words.begin(), words.end(), "x");
#elif REJECT == 10
    std::uninitialized_fill(p, p + 3, 9);
#elif REJECT == 11
    std::uninitialized_value_construct_n(p, 3);
#elif REJECT == 12
    std::partial_sum(a, a + 3, v.cbegin());
#endif

    // Reading from const elements and writing to others is still allowed.
    std::vector<int> out(3);
    std::copy(p, p + 3, out.begin());
    std::transform(d.begin(), d.end(), out.begin(), out.begin(), std::plus<int>());
    if (out != std::vector<int>{2, 4, 6}) return 1;
    std::reverse(out.begin(), out.end());
    std::sort(out.data(), out.data() + 3);
    if (out[0] != 2 || out[2] != 6) return 2;
    std::vector<std::string> more;
    std::copy(words.begin(), words.end(), std::back_inserter(more));
    if (more != words) return 3;

    const Slot slots[3] = {3, 1, 2};
    std::fill(slots, slots + 1, Slot(5));
    if (slots[0].n != 5 || slots[1].n != 1) return 4;
    std::copy(slots, slots + 1, slots + 2);
    if (slots[2].n != 5) return 5;

    std::shared_ptr<const int> shared = std::make_shared<int>(4);
    *std::const_pointer_cast<int>(shared) = 8;
    std::map<const int, int> squares{{2, 4}};
    squares[3] = 9;
    if (squares.size() != 2 || squares[2] != 4) return 7;
    std::set<const int> keys{1, 2, 3};
    keys.erase(1);
    if (keys.size() != 2 || *keys.begin() != 2) return 8;
    return *shared == 8 && v[0] == 1 && p[0] == 1 && s.size() == 3 ? 0 : 6;
}
