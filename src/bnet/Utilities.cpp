// Functions of bnet/Utilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x14264ae00
// The current system time as whole seconds and the microseconds past them.
void bnet_Utilities_GetCurrentTimestamp(int64_t* seconds, int64_t* microseconds)
{
    std::chrono::system_clock::duration now = std::chrono::system_clock::now().time_since_epoch();
    int64_t whole = std::chrono::duration_cast<std::chrono::seconds>(now).count();
    *seconds = whole;
    *microseconds = std::chrono::duration_cast<std::chrono::microseconds>(now).count() - whole * 1000000;
}

// @f4 0x14264ae70
// Splits a count of 100-nanosecond ticks into whole seconds and the remaining microseconds.
void bnet_Utilities_GetTimestamp(int64_t ticks, int64_t* seconds, int64_t* microseconds)
{
    int64_t wholeSeconds = ticks / 10000000;
    *seconds = wholeSeconds;
    *microseconds = ticks / 10 - wholeSeconds * 1000000;
}
