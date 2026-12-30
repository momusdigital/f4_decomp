// Functions of Havok/common/base/system/stopwatch/hkStopwatch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a772f0  Havok/common/base/system/stopwatch/hkStopwatch.cpp:18
void hkSystemClock_getTickCounter();

void hkStopwatch_getTickCounter(void)
{
    hkSystemClock_getTickCounter();
    return;
}

// @f4 0x141a77300  Havok/common/base/system/stopwatch/hkStopwatch.cpp:23
namespace ns_hkStopwatch_getTicksPerSecond {
void hkSystemClock_getTicksPerSecond();

void hkStopwatch_getTicksPerSecond(void)
{
    hkSystemClock_getTicksPerSecond();
    return;
}
}   // namespace ns_hkStopwatch_getTicksPerSecond

// @f4 0x141a77310  Havok/common/base/system/stopwatch/hkStopwatch.cpp:28
extern void hkStopwatch_divide64(uint64_t, uint64_t);
extern uint64_t hkSystemClock_getTicksPerSecond(void);

void hkStopwatch_secondsFromTicks(uint64_t ticks)
{
  uint64_t ticksPerSecond;

  ticksPerSecond = hkSystemClock_getTicksPerSecond();
  hkStopwatch_divide64((uint64_t)(ticks), (uint64_t)(ticksPerSecond));
  return;
}

// @f4 0x141a77340  Havok/common/base/system/stopwatch/hkStopwatch.cpp:13
namespace ns_hkStopwatch_divide64 {
float hkStopwatch_divide64(int64_t a,int64_t b)
{
  return (float)((double)a / (double)b);
}
}   // namespace ns_hkStopwatch_divide64
