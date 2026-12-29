// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-c arm_acle.h
#if defined(__aarch64__)
#define __FTL_CRC(n, T) inline unsigned __crc32##n(unsigned c, T v) { return __builtin_arm_crc32##n(c, v); }
__FTL_CRC(b, unsigned char) __FTL_CRC(h, unsigned short) __FTL_CRC(w, unsigned) __FTL_CRC(d, unsigned long)
__FTL_CRC(cb, unsigned char) __FTL_CRC(ch, unsigned short) __FTL_CRC(cw, unsigned) __FTL_CRC(cd, unsigned long)
#undef __FTL_CRC
inline void __nop(void) { __asm__ volatile("nop"); }
inline void __yield(void) { __asm__ volatile("yield"); }
inline void __wfe(void) { __asm__ volatile("wfe"); }
inline void __wfi(void) { __asm__ volatile("wfi"); }
inline void __sev(void) { __asm__ volatile("sev"); }
inline void __sevl(void) { __asm__ volatile("sevl"); }
inline unsigned __swp(unsigned x, volatile unsigned* p) { return __atomic_exchange_n(p, x, 0); }
inline unsigned __ror(unsigned x, unsigned n) { return x >> (n & 31) | x << (-n & 31); }
inline unsigned long __rorl(unsigned long x, unsigned n) { return x >> (n & 63) | x << (-n & 63); }
inline unsigned long __rorll(unsigned long x, unsigned n) { return __rorl(x, n); }
inline unsigned __clz(unsigned x) { return x ? (unsigned)__builtin_clz(x) : 32; }
inline unsigned __clzl(unsigned long x) { return x ? (unsigned)__builtin_clzl(x) : 64; }
inline unsigned __clzll(unsigned long x) { return __clzl(x); }
inline unsigned __cls(unsigned x) { return (unsigned)__builtin_clrsb((int)x); }
inline unsigned __clsl(unsigned long x) { return (unsigned)__builtin_clrsbl((long)x); }
inline unsigned __clsll(unsigned long x) { return __clsl(x); }
inline unsigned __rev(unsigned x) { return __builtin_bswap32(x); }
inline unsigned long __revl(unsigned long x) { return __builtin_bswap64(x); }
inline unsigned long __revll(unsigned long x) { return __revl(x); }
inline unsigned __rev16(unsigned x) { return __ror(__rev(x), 16); }
inline unsigned long __rev16l(unsigned long x) { return (x & 0x00ff00ff00ff00fful) << 8 | (x >> 8 & 0x00ff00ff00ff00fful); }
inline unsigned long __rev16ll(unsigned long x) { return __rev16l(x); }
inline short __revsh(short x) { return (short)__builtin_bswap16((unsigned short)x); }
inline unsigned __rbit(unsigned x) { return (unsigned)__builtin_ftl_asm(35 | (7 | 4 << 4) << 8, x); }
inline unsigned long __rbitl(unsigned long x) { return (unsigned long)__builtin_ftl_asm(35 | (7 | 8 << 4) << 8, x); }
inline unsigned long __rbitll(unsigned long x) { return __rbitl(x); }
#endif
