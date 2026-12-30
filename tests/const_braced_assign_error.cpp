// A braced list must not change a const object.
struct Value {
    int a;
    Value(int x = 3) : a(x) {}
};

int main() {
    const Value v;
    v = {5};
    return v.a;
}
