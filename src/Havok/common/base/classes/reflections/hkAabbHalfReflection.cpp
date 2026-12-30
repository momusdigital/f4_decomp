// Functions of Havok/common/base/classes/reflections/hkAabbHalfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ab49f0  Havok/common/base/classes/reflections/hkAabbHalfReflection.cpp:65
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkAabbHalf() {
}

// @f4 0x142aea510  Havok/common/base/classes/reflections/hkAabbHalfReflection.cpp:55
extern unsigned char hkAabbHalfClass_Members[];
extern unsigned char hkAabbHalfClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkAabbHalfClass()
{
    hkClass_ctor(hkAabbHalfClass, "hkAabbHalf", 0, 16, 0, 0, 0, 0, hkAabbHalfClass_Members, 1, 0, 0, 0, 1);
}
