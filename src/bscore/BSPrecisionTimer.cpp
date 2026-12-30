// Functions of bscore/BSPrecisionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x141b158a0  bscore/BSPrecisionTimer.cpp:27
namespace ns_BSPrecisionTimer_Initialize {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);

extern float BSPrecisionTimer_fFrequencyMS;
extern float BSPrecisionTimer_fFrequencyMSRecip;

void BSPrecisionTimer_Initialize()
{
    int64_t iperformanceCounterFrequency;
    QueryPerformanceFrequency(&iperformanceCounterFrequency);
    const float ticksPerMillisecond = static_cast<float>(iperformanceCounterFrequency) * 0.001f;
    const float millisecondsPerTick = 1.0f / ticksPerMillisecond;
    BSPrecisionTimer_fFrequencyMS = ticksPerMillisecond;
    BSPrecisionTimer_fFrequencyMSRecip = millisecondsPerTick;
}
}   // namespace ns_BSPrecisionTimer_Initialize

// @f4 0x141b158f0  bscore/BSPrecisionTimer.cpp:44
namespace ns_BSPrecisionTimer_GetTimer {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter. Name unknown.
long long BSPrecisionTimer_GetTimer()
{
    long long itimer = 0;
    QueryPerformanceCounter(&itimer);
    return itimer;
}
}   // namespace ns_BSPrecisionTimer_GetTimer

// @f4 0x141b15920  bscore/BSPrecisionTimer.cpp:59
namespace ns_BSPrecisionTimerInitializer_ctor {
class BSPrecisionTimerInitializer;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* freq);
extern "C" float real_3f800000;
extern "C" float real_3a83126f;
extern "C" float BSPrecisionTimer_fFrequencyMS;
extern "C" float BSPrecisionTimer_fFrequencyMSRecip;

extern "C" void* BSPrecisionTimerInitializer_ctor(BSPrecisionTimerInitializer* self)
{
    long long freq;
    QueryPerformanceFrequency(&freq);
    float xmm1 = static_cast<float>(freq);
    xmm1 = xmm1 * real_3a83126f;
    float xmm0 = real_3f800000 / xmm1;
    BSPrecisionTimer_fFrequencyMS = xmm1;
    BSPrecisionTimer_fFrequencyMSRecip = xmm0;
    return self;
}
}   // namespace ns_BSPrecisionTimerInitializer_ctor

// @f4 0x142aecdc0  bscore/BSPrecisionTimer.cpp:62
namespace ns_init_PrecisionTimerInitializer {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float real_3f800000;
extern float real_3a83126f;
extern float BSPrecisionTimer_fFrequencyMS;
extern float BSPrecisionTimer_fFrequencyMSRecip;

void init_PrecisionTimerInitializer()
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    float ticks = (float)frequency.QuadPart * real_3a83126f;
    float value = real_3f800000 / ticks;
    BSPrecisionTimer_fFrequencyMS = ticks;
    BSPrecisionTimer_fFrequencyMSRecip = value;
}
}   // namespace ns_init_PrecisionTimerInitializer
