// Functions of bscore/win32/BSTimer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "fields/BSTimer.h"

// @f4 0x141b1a0f0  bscore/win32/BSTimer_Win32.cpp:17
extern uint64_t BSTimer_uiFrequency;

void BSTimer_Init(uint64_t *self,uint32_t auiTime)

{

  uint64_t uStackX_8;

  if (BSTimer_uiFrequency == 0) {

    QueryPerformanceFrequency((LARGE_INTEGER*)(&uStackX_8));

    BSTimer_uiFrequency = uStackX_8;

  }

  uStackX_8 = 0;

  QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

  *self = uStackX_8;

  *(uint32_t *)(self + 7) = 0;

  self[1] = 0;

  self[2] = 0;

  self[3] = 0;

  if (auiTime == 0) {

    uStackX_8 = 0;

    QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

    self[4] = ((uStackX_8 - *self) * 1000) / BSTimer_uiFrequency & 0xffffffff;

  }

  else {

    self[4] = (uint64_t)auiTime;

  }

  *(uint8_t *)&((fields::BSTimer *)self)->bUseGlobalTimeMultiplierTarget = 0;

  return;

}

// @f4 0x141b1a1a0  bscore/win32/BSTimer_Win32.cpp:49
namespace ns_BSTimer_GetHighPrecisionTime {
class BSTimer;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter (a member form). Name unknown.
long long BSTimer_GetHighPrecisionTime(const BSTimer* unused)
{
    long long itimer = 0;
    QueryPerformanceCounter(&itimer);
    return itimer;
}
}   // namespace ns_BSTimer_GetHighPrecisionTime
