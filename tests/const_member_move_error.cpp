// Must not compile: the const member can neither be moved nor copied.
#include <memory>
#include <utility>

struct Widget {
    const std::unique_ptr<int> p;
};

int main() {
    Widget a{std::make_unique<int>(1)};
    Widget b(std::move(a));
    return *b.p;
}
