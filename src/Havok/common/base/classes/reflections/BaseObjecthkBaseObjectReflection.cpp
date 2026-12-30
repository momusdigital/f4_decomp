// Functions of Havok/common/base/classes/reflections/BaseObjecthkBaseObjectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae30e0  Havok/common/base/classes/reflections/BaseObjecthkBaseObjectReflection.cpp:53
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkBaseObjectClass()
{
    hkClass_ctor(hkBaseObjectClass_2, "hkBaseObject", 0, 8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}
