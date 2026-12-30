// Functions of Havok/common/base/classes/reflections/hkMultiThreadCheckReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8a40  Havok/common/base/classes/reflections/hkMultiThreadCheckReflection.cpp:86
extern unsigned char hkMultiThreadCheckClass[];

void* hkMultiThreadCheck_staticClass()
{
    return hkMultiThreadCheckClass;
}

// @f4 0x141de8a50  Havok/common/base/classes/reflections/hkMultiThreadCheckReflection.cpp:93
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMultiThreadCheck() {
}

// @f4 0x142b00700  Havok/common/base/classes/reflections/hkMultiThreadCheckReflection.cpp:83
extern unsigned char hkMultiThreadCheckEnums[];
extern unsigned char hkMultiThreadCheck_Members[];
extern unsigned char hkMultiThreadCheckClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultiThreadCheckClass()
{
    hkClass_ctor(hkMultiThreadCheckClass, "hkMultiThreadCheck", 0, 12, 0, 0, hkMultiThreadCheckEnums, 2, hkMultiThreadCheck_Members, 4, 0, 0, 0, 0);
}
