// Functions of Havok/common/base/classes/reflections/hkBaseTypesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7690  Havok/common/base/classes/reflections/hkBaseTypesReflection.cpp:88
extern unsigned char hkFloat16Class[];

void* hkFloat16_staticClass()
{
    return hkFloat16Class;
}

// @f4 0x141de76a0  Havok/common/base/classes/reflections/hkBaseTypesReflection.cpp:95
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFloat16() {
}

// @f4 0x142affc80  Havok/common/base/classes/reflections/hkBaseTypesReflection.cpp:85
extern unsigned char hkFloat16_Members[];
extern unsigned char hkFloat16Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkFloat16Class()
{
    hkClass_ctor(hkFloat16Class, "hkFloat16", 0, 2, 0, 0, 0, 0, hkFloat16_Members, 1, 0, 0, 0, 0);
}
