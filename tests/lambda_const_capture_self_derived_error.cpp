// error: calling the lambda copies the derived object, but its member can only be moved.
struct MoveOnly {
    int v = 1;
    MoveOnly() = default;
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) = default;
};
template <class L> struct Derived : L {
    MoveOnly m;
    Derived(L l) : L(l) {}
};

int main() {
    auto f = [](this auto self) { return self.m.v; };
    Derived<decltype(f)> d(f);
    return d();
}
