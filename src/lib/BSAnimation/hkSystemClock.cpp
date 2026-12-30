// Functions of lib/BSAnimation/hkSystemClock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8d950  Havok/common/base/system/stopwatch/impl/hkwindowssystemclock.h:22
uint64_t hkSystemClock_getTickCounter(void)
{
    return __rdtsc();
}

// @f4 0x141a8d960  Havok/common/base/system/stopwatch/impl/hkwindowssystemclock.h:54
// Cached clock rate, in counter units per second.
extern unsigned __int64 freq_hkSystemClock;

extern "C" __declspec(dllimport) int QueryPerformanceCounter(__int64* count);
extern "C" __declspec(dllimport) int QueryPerformanceFrequency(__int64* frequency);

namespace hkSystemClock
{
unsigned __int64 getTickCounter();

// The delay loop's accumulator has to be re-read from memory every pass.
struct DelayLoop
{
    volatile int x; // src: reasoned
};

unsigned __int64 getTicksPerSecond()
{
    unsigned __int64 result = freq_hkSystemClock;
    if ( result == 0 )
    {
        double sum = 0.0;
        for ( __int64 i = 100; i != 0; --i )
        {
            unsigned __int64 before = getTickCounter();
            __int64 qticks;
            QueryPerformanceCounter(&qticks);

            DelayLoop delay;
            delay.x = 1;
            for ( __int64 j = 50000; j != 0; --j )
                delay.x = delay.x * delay.x + delay.x;

            unsigned __int64 after = getTickCounter();
            __int64 qticks2;
            QueryPerformanceCounter(&qticks2);
            QueryPerformanceFrequency((__int64*)&freq_hkSystemClock);

            sum = sum + (double)(after - before) / (double)(unsigned __int64)(qticks2 - qticks);
        }

        result = (unsigned __int64)(sum * 0.01 * (double)freq_hkSystemClock);
        freq_hkSystemClock = result;
    }
    return result;
}
}
