// Must be rejected: the key can be neither copied nor moved.
#include <memory>
#include <set>
#include <utility>

struct Key {
    std::unique_ptr<int> p;
    ~Key() {}
    bool operator<(const Key& o) const { return p < o.p; }
};

int main() {
    std::set<Key> s;
    Key k{std::make_unique<int>(3)};
    s.insert(std::move(k));
}
