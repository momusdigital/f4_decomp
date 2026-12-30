// Functions of Havok/common/base/classes/reflections/hkFloat16TransformReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7870  Havok/common/base/classes/reflections/hkFloat16TransformReflection.cpp:68
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkFloat16Transform() {
}

// @f4 0x142affdb0  Havok/common/base/classes/reflections/hkFloat16TransformReflection.cpp:58
extern unsigned char hkFloat16Transform_Members[];
extern unsigned char hkFloat16TransformClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkFloat16TransformClass()
{
    hkClass_ctor(hkFloat16TransformClass, "hkFloat16Transform", 0, 24, 0, 0, 0, 0, hkFloat16Transform_Members, 1, 0, 0, 0, 0);
}
