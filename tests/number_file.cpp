// Build and run twice with the same number file, the second time with one more class and function in front:
//   ftlc -fnumber-file=n.txt number_file.cpp -o a && ./a w && ftlc -fnumber-file=n.txt -DCELL2 number_file.cpp -o b && ./b r
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
#include <functional>
#ifdef CELL2
struct New { virtual int n() { return 77; } virtual ~New() = default; }; int fresh(int x) { return -x; } int (*volatile ff)(int) = fresh;
std::function<int(int)> fl = [](int x) { return x - 1000; };
void other() { struct Local { virtual int l() { return -1; } }; Local l; Local* volatile p = &l; p->l(); }
#endif
struct Shape { virtual int area() { return 0; } virtual ~Shape() = default; };
struct Square : Shape { int s; Square(int s) : s(s) {} int area() override { return s * s; } };
struct L { virtual int l() { return 1; } int a = 5; }; struct R { virtual int r() { return 2; } int b = 6; };
struct LR : L, R { int r() override { return a * b; } };
int twice(int x) { return 2 * x; }
struct Add { int k; int operator()(int x) const { return x + k; } };
std::function<int(int)> adder() { return [](int x) { return x + 3; }; }
struct Up { static int k() { return 1; } std::function<int(int)> f = [](int x) { return x + k(); }; };
struct Down { static int k() { return -1; } std::function<int(int)> f = [](int x) { return x + k(); }; };
struct Maker { template <int M> std::function<int(int)> make() { constexpr int k = M; return [](int x) { return x + k; }; } };
struct State { alignas(8) char fn[6][sizeof(std::function<int(int)>)]; alignas(8) char sq[sizeof(Square)]; alignas(8) char lr[sizeof(LR)]; int (*f)(int); int (Shape::*m)(); };
int main(int c, char** v) {
  static State st;
  #ifndef CELL2
  if (c > 1 && v[1][0] == 'w') { new (st.fn[0]) std::function<int(int)>(Add{5}); new (st.fn[1]) std::function<int(int)>(adder()); new (st.fn[2]) std::function<int(int)>(Up().f); new (st.fn[3]) std::function<int(int)>(Down().f);
    new (st.fn[4]) std::function<int(int)>(Maker().make<1>()); new (st.fn[5]) std::function<int(int)>(Maker().make<2>()); new (st.sq) Square(7); new (st.lr) LR; st.f = twice; st.m = &Shape::area; FILE* o = fopen("number_file.state", "wb"); fwrite(&st, sizeof st, 1, o); fclose(o); return 0; }
#else
  if (fl(1) != -999 || Maker().make<2>()(1) != 3 || Maker().make<1>()(1) != 2 || Down().f(1) != 0 || Up().f(1) != 2) return 7; other();
  New* volatile n = new New; if (n->n() != 77 || ff(1) != -1) return 9;
#endif
  FILE* i = fopen("number_file.state", "rb"); if (fread(&st, sizeof st, 1, i) != 1) return 8; fclose(i);
  Shape* volatile p = (Shape*)st.sq;
  R* volatile r = (LR*)st.lr;
  return p->area() != 49 || r->r() != 30 || st.f(21) != 42 || (p->*st.m)() != 49
      || (*(std::function<int(int)>*)st.fn[0])(4) != 9 || (*(std::function<int(int)>*)st.fn[1])(4) != 7
      || (*(std::function<int(int)>*)st.fn[2])(4) != 5 || (*(std::function<int(int)>*)st.fn[3])(4) != 3
      || (*(std::function<int(int)>*)st.fn[4])(4) != 5 || (*(std::function<int(int)>*)st.fn[5])(4) != 6;
}
