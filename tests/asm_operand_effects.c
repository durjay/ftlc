// The side effects of an operand of cpuid, rdtsc and syscall happen once, also if the instruction does not read it.
#if defined(__x86_64__) && defined(__linux__)
static int calls;
static long slot[2] = {39, 39};
static long* at(int i) {
    ++calls;
    return &slot[i];
}

int main(void) {
    int n = 0;
    unsigned u[4] = {0}, a, b, c, d;
    long v[2] = {39, 39}, r;  // 39 is getpid
    struct { unsigned a : 8, b : 20; } s[2] = {{0, 39}, {0, 39}};

    __asm__ volatile("syscall" : "+a"(v[n++]) : : "rcx", "r11", "memory");
    if (n != 1 || v[0] == 39 || v[1] != 39) return 1;
    __asm__ volatile("syscall" : "+a"(*at(1)) : : "rcx", "r11", "memory");
    if (calls != 1 || slot[0] != 39 || slot[1] != v[0]) return 2;
    n = 0;
    __asm__ volatile("syscall" : "+a"(s[n++].b) : : "rcx", "r11", "memory");
    if (n != 1 || s[0].b != (v[0] & 0xfffff) || s[1].b != 39) return 3;
    n = 0;
    __asm__ volatile("cpuid" : "+a"(u[n++]), "=b"(b), "=c"(c), "=d"(d));
    if (n != 1 || !u[0] || u[1]) return 4;
    unsigned leaf0 = u[0];
    n = 0;
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "+c"(u[n++]), "=d"(d) : "0"(0));
    if (n != 1 || !u[0] || u[1]) return 5;

    n = 0;
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "0"(0), "1"(n++), "2"(0));
    if (n != 1) return 6;
    __asm__ volatile("rdtsc" : "=a"(a), "=d"(d) : "c"(n++));
    if (n != 2) return 7;
    __asm__ volatile("syscall" : "=a"(r) : "0"(39L), "b"(n++) : "rcx", "r11", "memory");
    if (n != 3 || r != v[0]) return 8;

    n = 0;  // in order: leaf 0, then the others
    __asm__ volatile("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "0"(n++), "1"(n++), "2"(n++));
    if (n != 3 || a != leaf0) return 9;

    volatile int* none = 0;  // of an input in memory only the address is evaluated
    __asm__ volatile("rdtsc" : "=a"(a), "=d"(d) : "m"(none[n++]));
    return n != 4 ? 10 : 0;
}
#else
int main(void) { return 0; }
#endif
