// Functions of Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea430  Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection.cpp:159
extern unsigned char hkbWorldFromModelModeDataClass[];

void* hkbWorldFromModelModeData_staticClass()
{
    return hkbWorldFromModelModeDataClass;
}

// @f4 0x141dea440  Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection.cpp:166
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbWorldFromModelModeData() {
}

// @f4 0x142b02370  Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection.cpp:156
extern unsigned char hkbWorldFromModelModeData_Default[];
extern unsigned char hkbWorldFromModelModeDataEnums[];
extern unsigned char hkbWorldFromModelModeDataClass_Members[];
extern unsigned char hkbWorldFromModelModeDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbWorldFromModelModeDataClass()
{
    hkClass_ctor(hkbWorldFromModelModeDataClass, "hkbWorldFromModelModeData", 0, 8, 0, 0, hkbWorldFromModelModeDataEnums, 1, hkbWorldFromModelModeDataClass_Members, 4, hkbWorldFromModelModeData_Default, 0, 0, 0);
}

// @f4 0x142b023e0  Havok/behavior/behavior/classes/reflections/hkbWorldFromModelModeDataReflection.cpp:115
extern void* hkbWorldFromModelModeDataWorldFromModelModeEnum;
extern void* hkbWorldFromModelModeDataClass_Members_3_m_enum;

void* init_hkbWorldFromModelModeDataClass_Members()
{
    hkbWorldFromModelModeDataClass_Members_3_m_enum = hkbWorldFromModelModeDataWorldFromModelModeEnum;
    return hkbWorldFromModelModeDataWorldFromModelModeEnum;
}
