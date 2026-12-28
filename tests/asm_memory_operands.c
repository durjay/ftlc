// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Inline assembly on x86-64 that needs more registers than are free: operands that may be in memory ("g", "rm") go
// there. C and C++. Exits 0.
#if !defined(__x86_64__)
int main(void) { return 0; }
#else
#include <stdint.h>
#include <string.h>
/* every register but rbp and rsp is taken, as in secp256k1_scalar_mul_512 */
static uint64_t f(uint64_t a, uint64_t b) {
    uint64_t r[2] = {a, b}, *p = r;
    __asm__ volatile("movq (%%rdx), %%rax\n movq 8(%%rdx), %%r15\n leaq (%%rax,%%r15,2), %%rbx\n movq %%rbx, (%%rsi)\n addq $8, %0"
        : "+d"(p) : "S"(r), "D"(b) : "rax", "rbx", "rcx", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "cc", "memory");
    return r[0] + (p == r + 1);
}
/* 14 register operands */
static long g(long x) {
    long a=x,b=x,c=x,d=x,e=x,h=x,i=x,j=x,k=x,l=x,m=x,n=x,o=x,q=x;
    __asm__("addq $1,%0\n addq $2,%1\n addq $3,%2\n addq $4,%3\n addq $5,%4\n addq $6,%5\n addq $7,%6\n addq $8,%7\n addq $9,%8\n addq $10,%9\n addq $11,%10\n addq $12,%11\n addq $13,%12\n addq $14,%13"
      :"+r"(a),"+r"(b),"+r"(c),"+r"(d),"+r"(e),"+r"(h),"+r"(i),"+r"(j),"+r"(k),"+r"(l),"+r"(m),"+r"(n),"+r"(o),"+r"(q)::"cc");
    return a+2*b+3*c+4*d+5*e+6*h+7*i+8*j+9*k+10*l+11*m+12*n+13*o+14*q;
}
/* matching constraints, struct fields, array elements, bool and short in memory; the frame must survive */
struct S { short s; unsigned char c; _Bool b; int i; };
static int h(struct S* s, long* v, int n) {
    char big[n]; memset(big, 7, (unsigned long)n);
    long t = 5;
    __asm__ volatile("addw $3, %0\n addb $4, %1\n movb $1, %2\n addl $9, %3\n addq $2, %4\n addq %6, %5"
        : "+&g"(s->s), "+&g"(s->c), "=&g"(s->b), "+&g"(s->i), "+&g"(v[1]), "=r"(t) : "r"(v[0]), "5"(t)
        : "rax","rbx","rcx","r8","r9","r10","r11","r12","r13","cc");
    int sum = 0; for (int i = 0; i < n; i++) sum += big[i];
    return sum + (int)t;
}
/* seven outputs and nine clobbers, as in secp256k1_scalar_reduce_512 */
static uint64_t outputs(void) {
    uint64_t a, b, c, d, e, f, g;
    __asm__("movq $1, %q0\n movq $2, %q1\n movq $3, %q2\n movq $4, %q3\n movq $5, %q4\n movq $6, %q5\n movq $7, %q6"
        : "=&g"(a), "=&g"(b), "=&g"(c), "=g"(d), "=g"(e), "=rm"(f), "=mr"(g)
        : : "rax", "rdx", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "cc");
    return a + 10 * b + 100 * c + 1000 * d + 10000 * e + 100000 * f + 1000000 * g;
}
/* an operand printed as an address keeps its register, the others go to memory */
static long address(long x) {
    long z = 9, y = x;
    __asm__("cmpq $1, %1\n movq $1, %a0\n cmpq $2, %[y]"
        : : "rm"(&z), "rm"(x), [y] "g"(y)
        : "rax", "rbx", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "r12", "r13", "cc", "memory");
    return z;
}
int main(int c, char** v) {
    (void)v;
    struct S s = {(short)(c - 4), 250, 0, c}; long a[2] = {(long)c * 10, -5};
    if (f(3, 4) != 12) return 1;
    long w = 0; for (int i = 1; i <= 14; i++) w += (long)i * (c + i);
    if (g(c) != w) return 2;
    if (h(&s, a, 40) != 295 || s.s != 0 || s.c != 254 || s.b != 1 || s.i != 10 || a[1] != -3) return 3;
    if (outputs() != 7654321) return 4;
    if (address(c) != 1) return 5;
    return 0;
}
#endif
