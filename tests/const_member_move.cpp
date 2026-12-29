// The move constructor of a class copies a const member.
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <class T> struct Holder { const T x; };
template <class T> constexpr bool moves = std::is_move_constructible_v<T>;

static_assert(!moves<Holder<std::unique_ptr<int>>> && !moves<Holder<std::unique_ptr<int>[2]>>);
static_assert(!moves<std::pair<const std::unique_ptr<int>, int>> && !moves<Holder<std::optional<std::unique_ptr<int>>>>);
static_assert(moves<Holder<std::shared_ptr<int>>> && moves<std::pair<const std::string, std::unique_ptr<int>>>);

struct Mixed {
    const std::shared_ptr<int> p;
    const std::string s;
    const std::vector<int> v[2];
    const std::optional<std::string> o;
    std::unique_ptr<int> u;
};

int main() {
    Mixed a{std::make_shared<int>(3), "a", {{1, 2}, {3}}, "b", std::make_unique<int>(4)};
    Mixed b(std::move(a));
    if (a.p.use_count() != 2 || a.s != "a" || a.v[0].size() != 2 || a.o != "b" || a.u) return 1;
    if (*b.p != 3 || b.s != "a" || b.v[1][0] != 3 || b.o != "b" || *b.u != 4) return 2;
    std::pair<const std::string, std::unique_ptr<int>> c("key", std::make_unique<int>(5)), d(std::move(c));
    if (c.first != "key" || d.first != "key" || c.second || *d.second != 5) return 3;
    return 0;
}
