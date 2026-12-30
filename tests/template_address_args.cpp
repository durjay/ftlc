// 'f<args>' without a call keeps every template that the arguments fit; the target type chooses.
template<class>
struct Box {};

template<class T>
int one(int) { return 1; }
template<int N>
int one(int) { return 2; }
template<template<class> class X>
int one(int) { return 3; }

template<class T, class U>
int two(U) { return 1; }
template<int N, class U>
int two(U) { return 2; }

template<class T>
int three(T) { return 1; }
template<class T, class U = T>
int three(U) { return 2; }

template<bool B>
int four(int) { return 1; }
template<int N>
int four(int) { return 2; }

template<class T>
int five(T t) { return t + 1; }
template<class T, class U>
int five(U*, T) { return 2; }

enum class Color { Red, Green };
int object;
int call_zero(int) { return 0; }

template<unsigned char N>
int six(int) { return 1; }
template<int N>
int six(int) { return 2; }
template<int* P>
int six(int) { return 3; }
template<Color C>
int six(int) { return 4; }

template<int* P>
int pointer(int) { return 1; }
template<int (*F)(int)>
int pointer(int) { return 2; }

int* address(int) { return &object; }
int numbers[3] = {1, 2, 3};
constexpr int constant = 5;

template<int* (*F)(int)>
int seven(int i) { return F(i) == &object; }
template<int F(int)>
int eight(int i) { return F(i) + 1; }
template<int A[3]>
int nine(int i) { return A[i]; }
template<const int& R>
int ten(int) { return R; }
template<class T>
int ten(int) { return 1; }

template<double D>
int eleven(int) { return int(D * 2); }

struct S {
    template<class T>
    static int st(T) { return 1; }
    template<int N, class U>
    static int st(U) { return 2; }
    template<class T, class U>
    int me(U) { return 3; }
    template<int N>
    int me(int) { return 4; }
    template<class T>
    int me(T) const { return 5; }
    template<class T, class U = T>
    int cv(U) { return 6; }
    template<class T, class U = T>
    int cv(U) const { return 7; }
    template<class T, class U = T>
    int single(U) { return 10; }
    template<class T, class U>
    int part(U) { return 8; }
    template<class T, class U>
    int part(U) const { return 9; }
};

using Fn = int (*)(int);
int call(Fn f) { return f(0); }

int main() {
    Fn a = one<int>, b = one<5>, c = &one<Box>;
    if (a(0) != 1 || b(0) != 2 || c(0) != 3) return 1;
    if (call(two<char>) != 1 || call(two<7>) != 2 || call(four<5>) != 2) return 2;
    Fn d;
    d = three<char>;
    if (d(0) != 2 || static_cast<Fn>(one<9>)(0) != 2) return 3;
    Fn e = S::st<int>, f = &S::st<1>;
    if (e(0) != 1 || f(0) != 2) return 4;
    int (S::*g)(int) = &S::me<char>;
    int (S::*h)(int) = &S::me<6>;
    int (S::*k)(int) const = &S::me<int>;
    S s;
    if ((s.*g)(0) != 3 || (s.*h)(0) != 4 || (s.*k)(0) != 5) return 5;
    int (S::*l)(int) = &S::cv<int>;
    int (S::*m)(int) const = &S::cv<int>;
    int (S::*n)(int) = &S::part<char>;
    int (S::*o)(int) const = &S::part<char>;
    if ((s.*l)(0) != 6 || (s.*m)(0) != 7 || (s.*n)(0) != 8 || (s.*o)(0) != 9) return 6;
    Fn w = six<300>, x = six<Color::Green>, y = six<&object>;
    if (w(0) != 2 || x(0) != 4 || y(0) != 3) return 9;
    if (six<300>(0) != 2 || six<Color::Green>(0) != 4 || six<&object>(0) != 3 || pointer<&object>(0) != 1 || pointer<&call_zero>(0) != 2) return 10;
    if (seven<address>(0) != 1 || eight<call_zero>(0) != 1 || nine<numbers>(1) != 2 || ten<constant>(0) != 5) return 11;
    if (eleven<1.5>(0) != 3) return 12;
    // An explicit cast converts the one function that the arguments complete.
    using Other = void (S::*)();
    auto t = reinterpret_cast<Other>(&S::single<int>);
    auto u = (Other)&S::single<int>;
    if ((s.*reinterpret_cast<int (S::*)(int)>(t))(0) != 10 || t != u) return 8;
    // Without a target type, the one function that the arguments complete.
    auto p = five<int>;
    Fn q = a ? five<int> : nullptr;
    void* v = (void*)five<int>;
    int (*r)(char*, int);
    r = five<int>;
    if (p(1) != 2 || q(1) != 2 || (*five<int>)(1) != 2 || !v || r(nullptr, 0) != 2) return 7;
    return 0;
}
