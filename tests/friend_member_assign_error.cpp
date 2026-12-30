// error: Holder<double> is not a friend of Cell, only Holder<int> is.
template <class T> struct Holder;

class Cell {
    friend struct Holder<int>;
    Cell& operator=(const Cell& o) { v = o.v; return *this; }

public:
    int v = 1;
};

template <class T> struct Holder { Cell c[9]; };

int main() {
    Holder<double> a, b;
    b = a;
}
