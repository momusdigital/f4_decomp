// Functions of Havok/common/internal/misc/hkSystemTime in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>

// @f4 0x141932670  Havok/common/internal/misc/hkSystemTime.cpp:102
// src: PC_PDB_2019 0x141932670
extern "C" unsigned __int64 hkGetSystemTime()
{
    return (unsigned __int64)_time64(0);
}

// @f4 0x141932680  VC/time.inl:132
extern void (*imp_time64)(void);

void time_hkSystemTime(void)
{
    imp_time64();
    return;
}
