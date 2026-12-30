// Functions of Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4e0  Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection.cpp:73
extern unsigned char hkbEventInfoClass[];

void* hkbEventInfo_staticClass()
{
    return hkbEventInfoClass;
}

// @f4 0x141a6a4f0  Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection.cpp:80
void cleanupLoadedObjecthkbEventInfo()
{
}

// @f4 0x142ae81c0  Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection.cpp:70
extern unsigned char hkbEventInfoEnums[];
extern unsigned char hkbEventInfoClass_Members[];
extern unsigned char hkbEventInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventInfoClass()
{
    hkClass_ctor(hkbEventInfoClass, "hkbEventInfo", 0, 4, 0, 0, hkbEventInfoEnums, 1, hkbEventInfoClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae8230  Havok/behavior/behavior/classes/reflections/hkbEventInfoReflection.cpp:53
extern uint64_t hkbEventInfoFlagsEnum;
extern uint64_t hkbEventInfoClass_Members_0_m_enum;

void init_hkbEventInfoClass_Members()
{
    hkbEventInfoClass_Members_0_m_enum = hkbEventInfoFlagsEnum;
}
