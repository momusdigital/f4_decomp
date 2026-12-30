// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2a00  Havok/behavior/behavior/classes/reflections/hkbGeneratorReflection.cpp:62
extern unsigned char hkbGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbNodeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorClass()
{
    hkClass_ctor(hkbGeneratorClass, "hkbGenerator", hkbNodeClass, 136, 0, 0, 0, 0, hkbGenerator_Members, 3, 0, 0, 0, 0);
}
