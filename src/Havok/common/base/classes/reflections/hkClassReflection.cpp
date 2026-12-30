// Functions of Havok/common/base/classes/reflections/hkClassReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419357c0  Havok/common/base/classes/reflections/hkClassReflection.cpp:95
extern unsigned char hkClassClass[];

void* hkClass_staticClass()
{
    return hkClassClass;
}

// @f4 0x1419357d0  Havok/common/base/classes/reflections/hkClassReflection.cpp:102
void cleanupLoadedObjecthkClass()
{
}

// @f4 0x142ae3320  Havok/common/base/classes/reflections/hkClassReflection.cpp:75
extern uint64_t hkClassFlagValuesEnum;
extern uint64_t hkClass_Members_8_m_enum;

void init_hkClass_Members()
{
    hkClass_Members_8_m_enum = hkClassFlagValuesEnum;
}

// @f4 0x142ae3330  Havok/common/base/classes/reflections/hkClassReflection.cpp:92
extern unsigned char hkClassEnums[];
extern unsigned char hkClass_Members[];
extern unsigned char hkClassClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkClassClass()
{
    hkClass_ctor(hkClassClass, "hkClass", 0, 80, 0, 0, hkClassEnums, 2, hkClass_Members, 10, 0, 0, 0, 1);
}
