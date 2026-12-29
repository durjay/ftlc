// A syscall statement can have inputs in memory besides the registers of the system call.
#if defined(__x86_64__) && defined(__linux__)
static long call3(long nr, long a, const void* b, long n) {
    long r;
    __asm__ volatile("syscall" : "=a"(r) : "a"(nr), "D"(a), "S"(b), "d"(n), "m"(*(const char(*)[4])b) : "rcx", "r11");
    return r;
}

static long call6(long nr, long a, long b, long c, long d, long e, long f, const int* in) {
    long r;
    register long r10 __asm__("r10") = d;
    register long r8 __asm__("r8") = e;
    register long r9 __asm__("r9") = f;
    __asm__ volatile("syscall" : "=a"(r) : "0"(nr), "D"(a), "S"(b), "d"(c), "r"(r10), "r"(r8), "r"(r9), "m"(*in)
                     : "rcx", "r11");
    return r;
}

int main(void) {
    int fd[2] = {0, 0}, x = 5, n = 0;
    char in[4], out[4] = {0};
    long r, pid;
    __asm__ volatile("syscall" : "=a"(r), "=m"(fd) : "0"(22L), "D"(fd) : "rcx", "r11");  // pipe
    if (r) return 1;
    for (int i = 0; i < 4; i++) in[i] = (char)('a' + i);
    if (call3(1, fd[1], in, 4) != 4) return 2;  // write
    __asm__ volatile("syscall" : "=a"(r), "=m"(out) : "0"(0L), "D"((long)fd[0]), "S"(out), "d"(4L) : "rcx", "r11");
    if (r != 4 || out[0] != 'a' || out[3] != 'd') return 3;

    r = call6(9, 0, 4096, 3, 0x22, -1, 0, &x);  // mmap
    if (r <= 0 || r & 4095) return 4;
    *(int*)r = 7;
    if (*(int*)r != 7) return 5;

    __asm__ volatile("syscall" : "=a"(pid) : "0"(39L) : "rcx", "r11");  // getpid
    __asm__ volatile("syscall" : "=a"(r) : "0"(39L), "m"(fd[n++]) : "rcx", "r11");
    if (r != pid || n != 1) return 6;
#ifndef __cplusplus
    __asm__ volatile("syscall" : "=a"(r) : "0"(39L), "m"(*(const void*)&in[n++]) : "rcx", "r11");
    if (r != pid || n != 2) return 7;
#endif
    return 0;
}
#else
int main(void) { return 0; }
#endif
