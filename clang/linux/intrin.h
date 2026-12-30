// Stand-in for Visual C++'s <intrin.h> on native Linux. Clang has most of it built in with -fms-extensions; this adds what it does not.
#pragma once
#include <x86intrin.h>
#undef _rotl    // built in, with Visual C++'s types
#undef _rotr
#undef _lrotl
#undef _lrotr
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void __nop(void);
void __cpuid(int *, int);
void __cpuidex(int *, int, int);
static inline void __stosd(unsigned int *d, unsigned int v, size_t n) { __asm__ volatile("rep stosl" : "+D"(d), "+c"(n) : "a"(v) : "memory"); }
#ifdef __cplusplus
}
#endif
