// Functions of Havok/common/base/thread/criticalsection/win32/hkWin32CriticalSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e170  Havok/common/base/thread/criticalsection/win32/hkWin32CriticalSection.cpp:23
int hkHardwareInfo_calcNumHardwareThreads();

CRITICAL_SECTION* hkCriticalSection_ctor(CRITICAL_SECTION* section, DWORD spinCount)
{
    DWORD count = spinCount;
    if (count == 0)
        count = hkHardwareInfo_calcNumHardwareThreads() * 1000;
    InitializeCriticalSectionAndSpinCount(section, count);
    return section;
}
