// Included ahead of every file for the Windows target.
#pragma once
#pragma init_seg(".f4i$m")   // keeps each global's initializer a function of its own, as the original compiler does; Clang puts them all into one otherwise
#ifdef __cplusplus
extern "C" int __cdecl atexit(void(__cdecl *)(void));
extern "C" void *__cdecl __RTDynamicCast(void *, long, void *, void *, int);
extern "C" void f4_elided();   // never defined: stands in what copies a smart pointer that Clang makes in place
template <class T> inline auto f4_added(T *p, int) -> decltype(p->AddRef(), void()) { p->AddRef(); }   // the same smart pointer to a class that does count is copied
template <class T> inline void f4_added(T *, long) { f4_elided(); }
struct f4_lvalue {};   // "f4_lvalue()->*X()" is X() as something a non-const reference can be bound to, which Visual C++ allows
template <class T> struct f4_never; template <long long N> struct f4_number;   // never defined: bases that only a template nobody uses has
template <class T> inline T &operator->*(const f4_lvalue &, T &&x) { return x; }
#endif
