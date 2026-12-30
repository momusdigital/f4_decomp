// Functions of crt/rtc/initsect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937e40  VC/crt_bld/self_64_amd64/crt/prebuild/rtc/initsect.cpp:49
typedef void (*HookFn)();

extern HookFn rtc_izz[];

namespace N
{
    extern HookFn rtc_izz[];
}

void RTC_Initialize()
{
    HookFn* f = rtc_izz;
    HookFn* const last = N::rtc_izz;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}

// @f4 0x142937e78  VC/crt_bld/self_64_amd64/crt/prebuild/rtc/initsect.cpp:63
typedef void (*HookFn)();

extern HookFn rtc_tzz[];

namespace N
{
    extern HookFn rtc_tzz[];
}

void RTC_Terminate()
{
    HookFn* f = rtc_tzz;
    HookFn* const last = N::rtc_tzz;
    goto test;

next:
    if (HookFn hook = *f)
        hook();
    ++f;

test:
    if (f < last)
        goto next;
}
