// error: a reference capture cannot bind to a bit-field that is not const.
struct Bits {
    int a : 5;
    int b : 7;
};
template <class T> int in_template(T& t) {
    auto f = [&r = t.b] { return r; };
    return f();
}
int main() {
    Bits s{3, 9};
    return in_template(s);
}
