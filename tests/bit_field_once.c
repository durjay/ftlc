// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Bit-fields that are read and written, in compound assignments and as operands of inline assembly: the expression before
// the "." or "->" is evaluated once.
// C and C++. Exits 0.
struct bits { unsigned a : 5, b : 11, c : 16; };
struct outer { int n; struct bits in[2]; };
static int calls;
static struct bits* get(struct bits* p) { return ++calls, p; }

static int empty(void) {
    struct bits s = {3, 1000, 7};
    calls = 0;
    __asm__("" : "+r"(get(&s)->b));
    return calls == 1 && s.a == 3 && s.b == 1000 && s.c == 7;
}
static int assigned(void) {
    struct bits s = {3, 1000, 7};
    calls = 0;
#ifdef __cplusplus
    (++calls, s).b += 1;
    ++(++calls, s).b;
    (s = s, ++calls, s).b |= 0;
    __asm__("" : "+r"((++calls, s).b));
    return calls == 4 && s.a == 3 && s.b == 1002 && s.c == 7;
#else
    ((struct bits){1, (unsigned)++calls, 2}).b += 1;
    ((struct bits){1, (unsigned)++calls, 2}).b++;
    __asm__("" : "+r"(((struct bits){1, (unsigned)++calls, 2}).b));
    get(&s)->b -= 1;
    return calls == 4 && s.a == 3 && s.b == 999 && s.c == 7;
#endif
}
#if defined(__x86_64__)
static int in_out(void) {
    struct bits s = {3, 1000, 7};
    calls = 0;
    __asm__("addl $1, %k0" : "+r"(get(&s)->a) : : "cc");
    return calls == 1 && s.a == 4 && s.b == 1000 && s.c == 7;
}
static int two(void) {
    struct bits s = {3, 1000, 7};
    calls = 0;
    __asm__("addl $1, %k0\n\taddl $2, %k1" : "+&r"(get(&s)->a), "+&r"(get(&s)->c) : : "cc");
    return calls == 2 && s.a == 4 && s.b == 1000 && s.c == 9;
}
static int moving(void) {
    struct outer o = {1, {{1, 2, 3}, {4, 5, 6}}};
    struct bits* p = o.in;
    int i = 0;
    __asm__("addl $1, %k0" : "+r"((p++)->b) : : "cc");
    __asm__("addl $1, %k0" : "+r"(o.in[i++].c) : : "cc");
    return p == o.in + 1 && i == 1 && o.in[0].b == 3 && o.in[0].c == 4 && o.in[1].b == 5 && o.in[1].c == 6;
}
#else
static int in_out(void) { return 1; }
static int two(void) { return 1; }
static int moving(void) { return 1; }
#endif

int main(void) {
    if (!empty()) return 1;
    if (!in_out()) return 2;
    if (!two()) return 3;
    if (!moving()) return 4;
    if (!assigned()) return 5;
    return 0;
}
