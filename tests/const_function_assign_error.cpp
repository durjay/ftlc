// A const std::function must not be changed by an assignment.
#include <functional>

int one() { return 1; }

int main() {
    const std::function<int()> f(one);
    f = nullptr;
    return f ? 0 : 1;
}
