// Native Linux: Visual C++'s 64-bit intrinsics. Clang's built-in ones take long long, but __int64 has to be long here (it is size_t's and int64_t's
// type), so build.py renames each use X to f4X and these take its place. Included ahead of every file.
#pragma once
#ifdef __cplusplus
#define F4_WIDE extern "C" inline __attribute__((always_inline))
#else
#define F4_WIDE static inline __attribute__((always_inline))
#endif
F4_WIDE long f4_InterlockedCompareExchange64(volatile long *p, long x, long c) { __atomic_compare_exchange_n(p, &c, x, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return c; }
F4_WIDE unsigned char f4_InterlockedCompareExchange128(volatile long *p, long hi, long lo, long *c) {
    unsigned char ok; __asm__ volatile("lock cmpxchg16b %1\n\tsete %0" : "=q"(ok), "+m"(*(volatile __int128 *)p), "+a"(c[0]), "+d"(c[1]) : "b"(lo), "c"(hi) : "cc", "memory"); return ok; }
F4_WIDE long f4_InterlockedExchange64(volatile long *p, long x) { return __atomic_exchange_n(p, x, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedExchangeAdd64(volatile long *p, long x) { return __atomic_fetch_add(p, x, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedIncrement64(volatile long *p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedDecrement64(volatile long *p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedAnd64(volatile long *p, long x) { return __atomic_fetch_and(p, x, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedOr64(volatile long *p, long x) { return __atomic_fetch_or(p, x, __ATOMIC_SEQ_CST); }
F4_WIDE long f4_InterlockedXor64(volatile long *p, long x) { return __atomic_fetch_xor(p, x, __ATOMIC_SEQ_CST); }
F4_WIDE unsigned char f4_BitScanForward64(unsigned int *i, unsigned long m) { if (!m) return 0; *i = __builtin_ctzl(m); return 1; }
F4_WIDE unsigned char f4_BitScanReverse64(unsigned int *i, unsigned long m) { if (!m) return 0; *i = 63 - __builtin_clzl(m); return 1; }
F4_WIDE unsigned long f4__rdtsc(void) { return __builtin_ia32_rdtsc(); }
F4_WIDE long f4__mulh(long a, long b) { return (long)(((__int128)a * b) >> 64); }
F4_WIDE unsigned long f4__umulh(unsigned long a, unsigned long b) { return (unsigned long)(((unsigned __int128)a * b) >> 64); }
F4_WIDE long f4_mul128(long a, long b, long *hi) { __int128 r = (__int128)a * b; *hi = (long)(r >> 64); return (long)r; }
F4_WIDE unsigned long f4_umul128(unsigned long a, unsigned long b, unsigned long *hi) { unsigned __int128 r = (unsigned __int128)a * b; *hi = (unsigned long)(r >> 64); return (unsigned long)r; }
F4_WIDE unsigned long f4__shiftleft128(unsigned long lo, unsigned long hi, unsigned char n) { return (unsigned long)(((((unsigned __int128)hi << 64) | lo) << (n & 63)) >> 64); }
F4_WIDE unsigned long f4__shiftright128(unsigned long lo, unsigned long hi, unsigned char n) { return (unsigned long)((((unsigned __int128)hi << 64) | lo) >> (n & 63)); }
F4_WIDE void f4__stosq(unsigned long *d, unsigned long v, unsigned long n) { __asm__ volatile("rep stosq" : "+D"(d), "+c"(n) : "a"(v) : "memory"); }
F4_WIDE void f4__movsq(unsigned long *d, const unsigned long *s, unsigned long n) { __asm__ volatile("rep movsq" : "+D"(d), "+S"(s), "+c"(n) : : "memory"); }
#ifdef __cplusplus
extern "C" void f4_elided();   // never defined: stands in what copies a smart pointer that Clang makes in place
template <class T> inline auto f4_added(T *p, int) -> decltype(p->AddRef(), void()) { p->AddRef(); }   // the same smart pointer to a class that does count is copied
template <class T> inline void f4_added(T *, long) { f4_elided(); }
struct f4_lvalue {};   // "f4_lvalue()->*X()" is X() as something a non-const reference can be bound to, which Visual C++ allows
template <class T> struct f4_never; template <long long N> struct f4_number;   // never defined: bases that only a template nobody uses has
template <class T> inline T &operator->*(const f4_lvalue &, T &&x) { return x; }
extern "C" void *__RTDynamicCast(void *, int, void *, void *, int);
namespace std {   // what Visual C++'s own library calls to throw; declarations only
[[noreturn]] void _Xbad_alloc();
[[noreturn]] void _Xbad_function_call();
[[noreturn]] void _Xlength_error(const char *);
[[noreturn]] void _Xout_of_range(const char *);
}
#endif
