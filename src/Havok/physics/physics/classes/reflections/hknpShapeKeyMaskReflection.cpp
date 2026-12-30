// Functions of Havok/physics/physics/classes/reflections/hknpShapeKeyMaskReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3e20  Havok/physics/physics/classes/reflections/hknpShapeKeyMaskReflection.cpp:53
extern unsigned char hknpShapeKeyMaskClass[];
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpShapeKeyMaskClass()
{
    hkClass_ctor(hknpShapeKeyMaskClass, "hknpShapeKeyMask", hkBaseObjectClass_2, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
