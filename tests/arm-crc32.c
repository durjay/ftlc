// <arm_acle.h>: the CRC32 instructions, against a bit-by-bit version, and the other scalar intrinsics.
#include <stdint.h>
#include <string.h>

#if defined(__aarch64__)
#if !defined(__clang__) || defined(__FTLC__)
#define BUILTIN __builtin_aarch64_crc32cx // GCC's names, which need no header
#else
#define BUILTIN __builtin_arm_crc32cd
#endif
#if defined(__APPLE__) || defined(__FTLC__)
static uint32_t no_header(uint32_t c, uint64_t v) { return BUILTIN(c, v); }
#endif
#include <arm_acle.h>

#define CHECK(x) do { if (!(x)) return __LINE__ & 127 ? __LINE__ & 127 : 1; } while (0)

static uint32_t slow(uint32_t crc, uint64_t v, int bytes, uint32_t poly) {
    for (int i = 0; i < bytes * 8; ++i, v >>= 1) crc = crc >> 1 ^ (((crc ^ (uint32_t)v) & 1) ? poly : 0);
    return crc;
}
static uint32_t crc32c(const unsigned char* p, size_t n) {
    uint32_t c = ~0u;
    for (; n >= 8; p += 8, n -= 8) {
        uint64_t w;
        memcpy(&w, p, 8);
        c = __crc32cd(c, w);
    }
    for (; n; ++p, --n) c = __crc32cb(c, *p);
    return ~c;
}

static uint32_t by_asm(uint32_t c, uint64_t v) { // zlib's crc32.c
    __asm__ volatile("crc32x %w0, %w0, %x1" : "+r"(c) : "r"(v));
    __asm__ volatile("crc32b %w0, %w0, %w1" : "+r"(c) : "r"((unsigned char)v));
    return c;
}
static uint32_t by_named_asm(uint32_t c, uint64_t v) {
    uint32_t r;
    __asm__("crc32cx %w[Out], %w[in], %x[v]" : [Out] "=r"(r) : [in] "r"(c), [v] "r"(v));
    return r;
}
static uint32_t by_matching_asm(uint32_t c, uint64_t v) {
    __asm__("crc32cx %w0, %w0, %x1" : "=r"(c) : "r"(v), "0"(c));
    __asm__("crc32cb %w[c], %w[c], %w2" : [c] "=r"(c) : "[c]"(c), "r"((unsigned char)v));
    return c;
}
static int calls;
static uint32_t once(uint32_t v) { return ++calls, v; }
// Behind a check for CPUs without the instruction, which must stay in front of it.
__attribute__((noinline)) static uint32_t guarded(uint32_t a, uint32_t b, int n, int has) {
    uint32_t s = 0;
    int i = 0;
    if (has) do s += __crc32w(a, b);
        while (++i != n);
    return s;
}

int main(void) {
    uint64_t v = 0x0123456789abcdef;
    uint32_t c = ~0u;
    for (int i = 0; i < 500; ++i) {
        v = v * 6364136223846793005u + 1442695040888963407u;
        CHECK(__crc32b(c, (uint8_t)v) == slow(c, v, 1, 0xedb88320));
        CHECK(__crc32h(c, (uint16_t)v) == slow(c, v, 2, 0xedb88320));
        CHECK(__crc32w(c, (uint32_t)v) == slow(c, v, 4, 0xedb88320));
        CHECK(__crc32d(c, v) == slow(c, v, 8, 0xedb88320));
        CHECK(__crc32cb(c, (uint8_t)v) == slow(c, v, 1, 0x82f63b78));
        CHECK(__crc32ch(c, (uint16_t)v) == slow(c, v, 2, 0x82f63b78));
        CHECK(__crc32cw(c, (uint32_t)v) == slow(c, v, 4, 0x82f63b78));
        CHECK(__crc32cd(c, v) == slow(c, v, 8, 0x82f63b78));
        CHECK(by_asm(c, v) == __crc32b(__crc32d(c, v), (uint8_t)v) && by_named_asm(c, v) == __crc32cd(c, v));
        CHECK(by_matching_asm(c, v) == __crc32cb(__crc32cd(c, v), (uint8_t)v));
        CHECK(no_header(c, v) == __crc32cd(c, v));
        uint64_t bits = 0;
        for (int k = 0; k < 64; ++k) bits |= (v >> k & 1) << (63 - k);
        CHECK(__rbitll(v) == bits && __rbit((uint32_t)(v >> 32)) == (uint32_t)bits);
        CHECK(__ror(__ror(c, i), 32 - i % 32) == c && __rorll(__rorll(v, i), 64 - i % 64) == v);
        CHECK(__revll(__rev16ll(v)) == (v << 48 | (v & 0xffff0000) << 16 | (v >> 16 & 0xffff0000) | v >> 48));
        c = __crc32cd(c, v);
    }
    CHECK(__crc32cb(__crc32cd(~0u, 5), 1) == 0x9c800024);
    CHECK(crc32c((const unsigned char*)"123456789", 9) == 0xe3069283);
    CHECK(__crc32cb(0, 0) == 0 && __crc32cd(0, 0) == 0);
    CHECK(__clz(0) == 32 && __clzll(0) == 64 && __clz(1) == 31 && __cls(0) == 31 && __clsll(-1) == 63);
    CHECK(__rev(0x01020304) == 0x04030201 && __rev16(0x01020304) == 0x02010403 && __revsh(0x0180) == (int16_t)0x8001);
    uint32_t r;
    __asm__("crc32cw %w0, %w1, %w1" : "=r"(r) : "r"(once(c)));
    CHECK(calls == 1 && r == __crc32cw(c, c));
    __asm__("crc32cw %w0, %w0, %w0" : "=r"(r) : "0"(once(c)), "r"(once(1)));
    CHECK(calls == 3 && r == __crc32cw(c, c));
    struct { uint32_t a : 9, b : 7; uint32_t next; } s = {1, 2, 3};
    __asm__("crc32w %w0, %w0, %w1" : "+r"(s.b) : "r"(9u));
    CHECK(s.a == 1 && s.b == (__crc32w(2, 9) & 127) && s.next == 3);
    __asm__("crc32w %w[r], %w[c], %w[C]" : [r] "=r"(r) : [c] "r"(1u), [C] "r"(2u));
    CHECK(r == __crc32w(1, 2));
    CHECK(guarded(c, 5, 3, 0) == 0 && guarded(c, 5, 3, 1) == 3 * __crc32w(c, 5));
    CHECK(__arm_rsr64("cntfrq_el0") != 0);
    uint32_t lock = 7;
    CHECK(__swp(9, &lock) == 7 && lock == 9);
    __pld(&lock);
    __dmb(11);
    __dsb(15);
    __isb(15);
    __yield();
    __nop();
#if defined(__APPLE__) && !defined(__ARM_FEATURE_CRC32)
    return 1;
#endif
    return 0;
}
#else
int main(void) {
#if __has_include(<arm_acle.h>)
    return 1;
#endif
    return 0;
}
#endif
