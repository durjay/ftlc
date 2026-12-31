// Build and run twice with the same number file, the second time with one more class and function in front:
//   ftlc -fnumber-file=n.txt number_file.cpp -o a && ./a w && ftlc -fnumber-file=n.txt -DCELL2 number_file.cpp -o b && ./b r
#include <cmath>
#include <compare>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
#include <functional>
#include <typeinfo>
#include <csignal>
#include <csetjmp>
#ifdef CELL2
struct New { virtual int n() { return 77; } virtual ~New() = default; }; int fresh(int x) { return -x; } int (*volatile ff)(int) = fresh;
std::function<int(int)> fl = [](int x) { return x - 1000; };
void other() { struct Local { virtual int l() { return -1; } }; Local l; Local* volatile p = &l; p->l(); }
#endif
struct Shape { virtual int area() { return 0; } virtual ~Shape() = default; };
struct Square : Shape { int s; Square(int s) : s(s) {} int area() override { return s * s; } };
// Changes its layout, so an old object has a number that no class of the second program has.
struct Grown : Shape {
#ifdef CELL2
  long extra = 5;
#endif
  int area() override { return 3; } };
struct Mid : Shape { int in; Mid() { in = area(); } int area() override { return 4; } }; struct Leaf : Mid { int area() override { return 5; } };
jmp_buf stop;
template <class F> bool stops(F f) { std::signal(SIGABRT, [](int) { longjmp(stop, 1); }); bool r = setjmp(stop); if (!r) f(); std::signal(SIGABRT, SIG_DFL); return r; }
#ifndef CELL2
int gone(int x) { return x; } struct Has { int k = 2; int gone(int x) { return x; } };
#else
struct Has { int k = 2; int here(int x) { return x + k; } };
#endif
// Only the first program calls these members and makes a Cond<long>.
struct Unused { Shape* local(void* p) { struct Loc : Shape { int area() override { return 21; } }; return new (p) Loc; }
  std::function<int(int)> fn() { return [](int x) { return x + 30; }; } };
template <class T> struct Cond : Shape { int area() override { return 22; } };
// Types of the same size: only the first program has a Wide<double>, only the second a Wide<long double> and a Wide<_Float64>.
template <class T> struct Wide : Shape { T t = 1; int area() override { return sizeof(T) + 40; } };
int kind(double) { return 1; } int kind(long double) { return 2; } int kind(_Float64) { return 3; }
// The same names in an unnamed namespace of another source file, and a function that returns another type.
int order(std::strong_ordering o) { return o < 0; }
#ifdef CELL2
#line 1 "other.cpp"
long result(int) { return 6; }
#else
int result(int) { return 6; }
#endif
namespace { struct Later; struct Own { char c; }; enum class Pick { a }; }
int later(Later*) { return 9; }
template <class T> int size(T) { return sizeof(T); }
auto unnamed() { struct { int a = 8; } u; return u; }
#line 100 "number_file.cpp"
struct L { virtual int l() { return 1; } int a = 5; }; struct R { virtual int r() { return 2; } int b = 6; };
struct LR : L, R { int r() override { return a * b; } };
int twice(int x) { return 2 * x; }
struct Add { int k; int operator()(int x) const { return x + k; } };
std::function<int(int)> adder() { return [](int x) { return x + 3; }; }
struct Up { static int k() { return 1; } std::function<int(int)> f = [](int x) { return x + k(); }; };
struct Down { static int k() { return -1; } std::function<int(int)> f = [](int x) { return x + k(); }; };
struct Maker { template <int M> std::function<int(int)> make() { constexpr int k = M; return [](int x) { return x + k; }; } };
struct State { alignas(8) char fn[6][sizeof(std::function<int(int)>)]; alignas(8) char sq[sizeof(Square)]; alignas(8) char lr[sizeof(LR)]; alignas(8) char gr[64]; int (*f)(int); int (Shape::*m)(); int (*g)(int); int (Has::*hm)(int); double (*sn)(double); int (*kd)(double); int (*kl)(long double); int (*k6)(_Float64); int (*od)(std::strong_ordering); int (*rs)(int); int (*ow)(Own); int (*pk)(Pick); int (*lt)(Later*); decltype(unnamed()) (*un1)(); alignas(8) char wd[64]; alignas(8) char un[3][sizeof(std::function<int(int)>)]; };
int main(int c, char** v) {
  static State st;
  #ifndef CELL2
  if (c > 1 && v[1][0] == 'w') { new (st.fn[0]) std::function<int(int)>(Add{5}); new (st.fn[1]) std::function<int(int)>(adder()); new (st.fn[2]) std::function<int(int)>(Up().f); new (st.fn[3]) std::function<int(int)>(Down().f);
    new (st.fn[4]) std::function<int(int)>(Maker().make<1>()); new (st.fn[5]) std::function<int(int)>(Maker().make<2>()); new (st.sq) Square(7); new (st.lr) LR; new (st.gr) Grown; st.f = twice; st.m = &Shape::area; st.g = gone; st.hm = &Has::gone; st.sn = std::sin; st.kd = kind; st.kl = kind; st.k6 = kind; st.od = order; st.rs = result; st.ow = size<Own>; st.pk = size<Pick>; st.lt = later; st.un1 = unnamed; new (st.wd) Wide<double>; Unused().local(st.un[0]); new (st.un[1]) std::function<int(int)>(Unused().fn()); new (st.un[2]) Cond<long>; FILE* o = fopen("number_file.state", "wb"); fwrite(&st, sizeof st, 1, o); fclose(o); return 0; }
#else
  if (fl(1) != -999 || Maker().make<2>()(1) != 3 || Maker().make<1>()(1) != 2 || Down().f(1) != 0 || Up().f(1) != 2) return 7; other();
  New* volatile n = new New; if (n->n() != 77 || ff(1) != -1) return 9;
#endif
  FILE* i = fopen("number_file.state", "rb"); if (fread(&st, sizeof st, 1, i) != 1) return 8; fclose(i);
  Shape* volatile p = (Shape*)st.sq;
  R* volatile r = (LR*)st.lr;
#ifdef CELL2
  Shape* volatile g = (Shape*)st.gr; Leaf leaf; Shape* volatile live = &leaf; Grown now; Shape* volatile gn = &now;
  if (leaf.in != 4 || live->area() != 5 || dynamic_cast<Grown*>(live) || !dynamic_cast<Grown*>(gn) || dynamic_cast<void*>(live) != live || typeid(*gn) != typeid(Grown)) return 10;
  if (!stops([&] { g->area(); }) || !stops([&] { g->~Shape(); }) || !stops([&] { if (dynamic_cast<Grown*>(g)) puts("!"); })
      || !stops([&] { if (dynamic_cast<void*>(g)) puts("!"); }) || !stops([&] { puts(typeid(*g).name()); })) return 11;
  if constexpr (sizeof(int) == 1) printf("%zu", sizeof(Cond<long>));
  Shape* volatile lo = (Shape*)st.un[0]; Shape* volatile co = (Cond<long>*)st.un[2];
  if (lo->area() != 21 || (*(std::function<int(int)>*)st.un[1])(1) != 31 || co->area() != 22) return 13;
  Wide<long double> wl; Wide<_Float64> w6; Shape* volatile wp = &wl; Shape* volatile wq = &w6; Shape* volatile wd = (Shape*)st.wd;
  if (wp->area() != sizeof(long double) + 40 || wq->area() != 48 || !stops([&] { wd->area(); })) return 14;
  long (*volatile rs)(int) = result; int (*volatile ow)(Own) = size<Own>; int (*volatile pk)(Pick) = size<Pick>;
  if (rs(1) != 6 || ow({}) != 1 || pk({}) != 4 || !stops([&] { st.rs(1); }) || !stops([&] { st.ow({}); }) || !stops([&] { st.pk({}); }) || !stops([&] { st.lt(nullptr); })) return 17;
  double (*volatile sn)(double) = std::sin; if (sn != st.sn) return 15;
  Has h; int (Has::*volatile hm)(int) = &Has::here;
  if ((h.*hm)(5) != 7 || !stops([&] { st.g(1); }) || !stops([&] { (h.*st.hm)(1); })) return 12;
#endif
  if (st.sn(0.5) != std::sin(0.5) || st.kd(0) != 1 || st.kl(0) != 2 || st.k6(0) != 3 || st.un1().a != 8 || st.od(std::strong_ordering::less) != 1) return 16;
  return p->area() != 49 || r->r() != 30 || st.f(21) != 42 || (p->*st.m)() != 49
      || (*(std::function<int(int)>*)st.fn[0])(4) != 9 || (*(std::function<int(int)>*)st.fn[1])(4) != 7
      || (*(std::function<int(int)>*)st.fn[2])(4) != 5 || (*(std::function<int(int)>*)st.fn[3])(4) != 3
      || (*(std::function<int(int)>*)st.fn[4])(4) != 5 || (*(std::function<int(int)>*)st.fn[5])(4) != 6;
}
