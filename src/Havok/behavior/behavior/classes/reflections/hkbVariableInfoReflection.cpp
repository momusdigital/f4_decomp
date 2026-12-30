// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4050  Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection.cpp:83
extern unsigned char hkbVariableInfoClass[];

void* hkbVariableInfo_staticClass()
{
    return hkbVariableInfoClass;
}

// @f4 0x1419b4060  Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection.cpp:90
// Nothing to unload for a variable info record.
// src: PC_PDB_2019 0x1419b4060
void cleanupLoadedObjecthkbVariableInfo()
{
}

// @f4 0x142ae5000  Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection.cpp:80
extern unsigned char hkbVariableInfoEnums[];
extern unsigned char hkbVariableInfoClass_Members[];
extern unsigned char hkbVariableInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableInfoClass()
{
    hkClass_ctor(hkbVariableInfoClass, "hkbVariableInfo", 0, 6, 0, 0, hkbVariableInfoEnums, 1, hkbVariableInfoClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142ae5070  Havok/behavior/behavior/classes/reflections/hkbVariableInfoReflection.cpp:63
extern uint64_t hkbVariableInfoVariableTypeEnum;
extern uint64_t hkbVariableInfoClass_Members_1_m_enum;

void init_hkbVariableInfoClass_Members()
{
    hkbVariableInfoClass_Members_1_m_enum = hkbVariableInfoVariableTypeEnum;
}
