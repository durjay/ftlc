// error: calling the closure copies it, but the capture can only be moved.
struct MoveOnly {
    int v;
    MoveOnly(int x) : v(x) {}
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) = default;
};

int main() {
    auto f = [m = MoveOnly(1)](this auto self) { return m.v; };
    return f();
}
