// Functions of Havok/behavior/behavior/classes/reflections/hkbCustomIdSelectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9690  Havok/behavior/behavior/classes/reflections/hkbCustomIdSelectorReflection.cpp:52
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCustomIdSelectorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbCustomIdSelectorClass()
{
    hkClass_ctor(hkbCustomIdSelectorClass, "hkbCustomIdSelector", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
