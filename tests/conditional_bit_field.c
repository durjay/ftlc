// A bit-field operand of ?: is promoted like in other arithmetic. Also compile this file as C++.
#include <stdio.h>

struct S {
    unsigned bits : 3;
    unsigned long long wide : 20;
    unsigned full : 32;
    int sign : 4;
};

static int calls;
static struct S s = {2, 2, 2, -2}, zero = {0, 0, 0, 0};
static struct { volatile unsigned bits : 6; } reg = {3};
static struct S* get(void) { return calls++, &s; }

#ifdef __cplusplus
template <class T> static int negative(bool c, T other) { return (c ? s.bits : other) < 0; }
constexpr int constant(bool c) {
    S x = {3, 1, 1, -1};
    int n = -4;
    return (c ? x.bits : n) / 2;
}
static_assert(constant(false) == -2 && constant(true) == 1);
static int kind(int) { return 1; }
static int kind(unsigned) { return 2; }
static int kind(unsigned long long) { return 3; }
#endif

static const char* name(const char (*text)[4]) { return *text ?: "none"; }
static int one(void) { return 1; }

int main(void) {
    volatile int no = 0, yes = 1;
    int n = -4;
    unsigned u = 5;
    if ((no ? s.bits : n) >= 0 || (yes ? n : s.bits) / 2 != -2 || (no ? s.wide : n) >= 0) return 1;
    if ((no ? s.wide : (long long)n) >= 0 || (no ? s.bits : s.sign) >= 0) return 2;
    if ((double)(no ? s.bits : n) != -4 || (no ? (yes ? s.bits : n) : n) >= 0) return 3;
    if ((no ? get()->bits : n) >= 0 || calls != 0 || (yes ? get()->bits : n) != 2 || calls != 1) return 4;
    if ((zero.bits ?: n) >= 0 || (zero.wide ?: n) >= 0 || (s.bits ?: n) != 2 || (get()->bits ?: n) != 2 || calls != 2)
        return 5;
    const char text[4] = "abc";
    if (name(&text) != text || ("x" ?: text)[0] != 'x' || (one ?: 0)() != 1) return 10;
    // These stay unsigned.
    if ((no ? s.full : n) < 0 || (no ? s.bits : u) - 6 < 0 || (zero.full ?: n) < 0) return 6;
    if (((unsigned)reg.bits ?: n) - 9 < 0 || (unsigned)reg.bits - 9 < 0 || reg.bits - 9 >= 0) return 11;
#ifdef __cplusplus
    if (!negative(false, -4) || !negative(false, -4L) || negative(false, 4u)) return 7;
    if (kind(no ? s.bits : n) != 1 || kind(no ? s.bits : u) != 2 || kind(no ? s.wide : 1ull) != 3) return 8;
#endif
#ifdef __cplusplus
    // The value of s.bits++ is not a bit-field in C++.
    if ((no ? s.bits++ : n) < 0 || s.bits++ - 9 < 0 || (no ? ++s.bits : n) >= 0) return 9;
#endif
    return 0;
}
