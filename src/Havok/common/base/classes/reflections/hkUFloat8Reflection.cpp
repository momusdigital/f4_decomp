// Functions of Havok/common/base/classes/reflections/hkUFloat8Reflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a82ad0  Havok/common/base/classes/reflections/hkUFloat8Reflection.cpp:66
void cleanupLoadedObjecthkUFloat8()
{
}

// @f4 0x142ae8710  Havok/common/base/classes/reflections/hkUFloat8Reflection.cpp:56
extern unsigned char hkUFloat8Class_Members[];
extern unsigned char hkUFloat8Class_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkUFloat8Class()
{
    hkClass_ctor(hkUFloat8Class_2, "hkUFloat8", 0, 1, 0, 0, 0, 0, hkUFloat8Class_Members, 1, 0, 0, 0, 0);
}
