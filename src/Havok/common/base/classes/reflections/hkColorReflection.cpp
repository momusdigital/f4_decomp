// Functions of Havok/common/base/classes/reflections/hkColorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de70d0  Havok/common/base/classes/reflections/hkColorReflection.cpp:54
extern unsigned char hkColorClass[];

void* hkColor_staticClass()
{
    return hkColorClass;
}

// @f4 0x141de70e0  Havok/common/base/classes/reflections/hkColorReflection.cpp:61
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkColor() {
}

// @f4 0x142aff2d0  Havok/common/base/classes/reflections/hkColorReflection.cpp:51
extern unsigned char hkColorClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkColorClass()
{
    hkClass_ctor(hkColorClass, "hkColor", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
