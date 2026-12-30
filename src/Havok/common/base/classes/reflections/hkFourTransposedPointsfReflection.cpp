// Functions of Havok/common/base/classes/reflections/hkFourTransposedPointsfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7880  Havok/common/base/classes/reflections/hkFourTransposedPointsfReflection.cpp:58
extern unsigned char hkFourTransposedPointsfClass[];

void* hkFourTransposedPointsf_staticClass()
{
    return hkFourTransposedPointsfClass;
}

// @f4 0x141de7890  Havok/common/base/classes/reflections/hkFourTransposedPointsfReflection.cpp:65
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFourTransposedPointsf() {
}

// @f4 0x142affe10  Havok/common/base/classes/reflections/hkFourTransposedPointsfReflection.cpp:55
extern const char hkFourTransposedPointsfClass_Members[];
extern unsigned char hkFourTransposedPointsfClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkFourTransposedPointsfClass()
{
    hkClass_ctor(hkFourTransposedPointsfClass, "hkFourTransposedPointsf", 0, 48, 0, 0, 0, 0, hkFourTransposedPointsfClass_Members, 1, 0, 0, 0, 0);
}
