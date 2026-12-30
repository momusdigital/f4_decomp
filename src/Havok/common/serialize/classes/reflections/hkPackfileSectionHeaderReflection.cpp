// Functions of Havok/common/serialize/classes/reflections/hkPackfileSectionHeaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419410e0  Havok/common/serialize/classes/reflections/hkPackfileSectionHeaderReflection.cpp:67
extern unsigned char hkPackfileSectionHeaderClass[];

void* hkPackfileSectionHeader_staticClass()
{
    return hkPackfileSectionHeaderClass;
}

// @f4 0x1419410f0  Havok/common/serialize/classes/reflections/hkPackfileSectionHeaderReflection.cpp:74
void cleanupLoadedObjecthkPackfileSectionHeader()
{
}

// @f4 0x142ae3410  Havok/common/serialize/classes/reflections/hkPackfileSectionHeaderReflection.cpp:64
extern unsigned char hkPackfileSectionHeaderClass_Members[];
extern unsigned char hkPackfileSectionHeaderClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkPackfileSectionHeaderClass()
{
    hkClass_ctor(hkPackfileSectionHeaderClass, "hkPackfileSectionHeader", 0, 64, 0, 0, 0, 0, hkPackfileSectionHeaderClass_Members, 10, 0, 0, 0, 1);
}
