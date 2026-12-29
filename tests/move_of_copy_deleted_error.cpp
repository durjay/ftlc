// Must not compile: `Owner` has no move, and its copy is deleted. Expected: call to deleted copy constructor of 'Owner'
#include <memory>
#include <utility>

struct Owner {
    std::unique_ptr<int> p;
    ~Owner() {}
};

int main() {
    Owner a{std::make_unique<int>(3)};
    Owner b = std::move(a);
    return *b.p != 3;
}
