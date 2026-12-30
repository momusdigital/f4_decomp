// Functions of crt/src/gs_support in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937d7c  VC/crt_bld/self_64_amd64/crt/src/gs_support.c:82
struct FILETIME_142937d7c
{
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

union LARGE_INTEGER_142937d7c
{
    struct
    {
        uint32_t LowPart;
        int32_t HighPart;
    } u;
    int64_t QuadPart;
};

union FT_142937d7c
{
    unsigned __int64 ft_scalar;
    FILETIME_142937d7c ft_struct;
};

extern "C" __declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(FILETIME_142937d7c* lpSystemTimeAsFileTime);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER_142937d7c* lpPerformanceCount);

extern "C" uintptr_t __security_cookie;
extern uintptr_t security_cookie_complement;   // __security_cookie_complement

// src: reasoned name unknown; kept as the placeholder (the CRT's __security_init_cookie)
void security_init_cookie()
{
    uintptr_t cookie;
    FT_142937d7c systime = { 0 };
    LARGE_INTEGER_142937d7c perfctr;

    if (__security_cookie != 0x2B992DDFA232)
    {
        security_cookie_complement = ~__security_cookie;
        return;
    }

    GetSystemTimeAsFileTime(&systime.ft_struct);
    cookie = systime.ft_scalar;
    cookie ^= GetCurrentThreadId();
    cookie ^= ((uintptr_t)GetTickCount64()) << 24;
    cookie ^= (uintptr_t)GetTickCount64();
    QueryPerformanceCounter(&perfctr);
    cookie ^= (((uintptr_t)perfctr.u.LowPart << 32) ^ perfctr.QuadPart);
    cookie ^= (uintptr_t)&cookie;
    cookie &= 0x0000FFFFFFFFFFFFi64;

    if (cookie == 0x2B992DDFA232)
    {
        cookie = 0x2B992DDFA232 + 1;
    }

    __security_cookie = cookie;
    security_cookie_complement = ~cookie;
}
