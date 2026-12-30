// Native Linux: build.py puts this at the start of each Windows SDK header, and sdk_end.h at its end: only those headers see "64-bit Windows".
#ifndef F4_SDK
#define F4_SDK
#include <string.h>
#include "intrin.h"
#ifdef __cplusplus
#include <bits/stdc++.h>   // ahead of the min and max macros, which the C++ library cannot take
struct IUnknown;
#endif
#define NOWINBASEINTERLOCK   // the intrinsics do it
#define _WINSOCKAPI_   // the C library has its own select() and timeval
#endif
#pragma push_macro("_WIN32")
#pragma push_macro("_WIN64")
#pragma push_macro("_M_AMD64")
#pragma push_macro("_M_X64")
#pragma push_macro("_AMD64_")
#pragma push_macro("_MSC_VER")
#pragma push_macro("_mm_prefetch")
#undef _WIN32
#undef _WIN64
#undef _M_AMD64
#undef _M_X64
#undef _AMD64_
#undef _MSC_VER
#undef _mm_prefetch
#define _WIN32 1
#define _WIN64 1
#define _M_AMD64 100
#define _M_X64 100
#define _AMD64_ 1
#define _MSC_VER 1700
