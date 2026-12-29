// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Inline assembly on x86-64: "%h" of a "Q" operand when other operands compete for rax, rbx, rcx and rdx.
// C and C++. Exits 0.
#if !defined(__x86_64__)
int main(void) { return 0; }
#else
#define NOINLINE __attribute__((noinline))
NOINLINE static int one_left(int a) {
    int r;
    __asm__("movzbl %h1, %0" : "=&r"(r) : "Q"(a) : "rax", "rcx", "rdx");
    return r;
}
NOINLINE static long three_before(int a) {
    long r = 1, s = 2, t = 3;
    __asm__("movzbl %h3, %k0\n\taddq $1, %1\n\taddq $1, %2" : "=&r"(r), "+&r"(s), "+&r"(t) : "Q"(a) : "rax", "cc");
    return r + s * 100 + t * 1000;
}
NOINLINE static int by_name(int a, int b) {
    int r;
    __asm__("movzbl %h[x], %[r]\n\taddl %[b], %[r]" : [r] "=&r"(r) : [b] "r"(b), [x] "Q"(a) : "rcx", "rdx", "cc");
    return r;
}
NOINLINE static int two(int a, int b) {
    int r, s;
    __asm__("movzbl %h2, %0\n\tmovzbl %h3, %1" : "=&r"(r), "=&r"(s) : "Q"(a), "Q"(b) : "rax", "rdx");
    return r * 256 + s;
}
NOINLINE static int in_out(int a) {
    int n = 5;
    __asm__("addl $1, %0\n\tmovb $6, %h1" : "+&r"(n), "+Q"(a) : : "rax", "rcx", "rdx", "cc");
    return a + n;
}
NOINLINE static unsigned low_and_high(unsigned n, unsigned b, unsigned a) {
    __asm__("addl $1, %0\n\txorb %h2, %b1" : "+&r"(n), "+&Q"(b) : "Q"(a) : "rax", "rdx", "cc");
    return n * 65536 + b;
}
NOINLINE static int hidden_number(int r, int s, int x, int y) {
    __asm__("movzbl %h6, %k0\n\taddl %k3, %k1" : "+&r"(r), "+&r"(s), "+&Q"(x) : "r"(y) : "rax", "rcx", "cc");
    return r * 65536 + s;
}
int main(void) {
    if (one_left(0x1234) != 0x12) return 1;
    if (three_before(0x1234) != 4318) return 2;
    if (by_name(0x1234, 3) != 0x15) return 3;
    if (two(0x1234, 0x5678) != 0x1256) return 4;
    if (in_out(0x1234) != 0x63a) return 5;
    if (low_and_high(1, 0x56, 0x1234) != 0x20044) return 6;
    if (hidden_number(1, 2, 0x1234, 5) != 0x120007) return 7;
    return 0;
}
#endif
