// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9240  Havok/behavior/behavior/classes/reflections/hkbHandIkControlDataReflection.cpp:262
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbHandIkControlData() {
}

// @f4 0x141de9250  Havok/behavior/behavior/classes/reflections/hkbHandIkControlDataReflection.cpp:268
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbHandIkControlData() {
}

// @f4 0x141de9260  Havok/behavior/behavior/modifier/handik/hkbHandIkControlData.h:22
class hkbHandIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbHandIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b01260  Havok/behavior/behavior/classes/reflections/hkbHandIkControlDataReflection.cpp:252
extern const char hkbHandIkControlData_Default[];
extern unsigned char hkbHandIkControlDataEnums[];
extern unsigned char hkbHandIkControlDataClass_Members[];
extern unsigned char hkbHandIkControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkControlDataClass()
{
    hkClass_ctor(hkbHandIkControlDataClass, "hkbHandIkControlData", 0, 96, 0, 0, hkbHandIkControlDataEnums, 1, hkbHandIkControlDataClass_Members, 12, hkbHandIkControlData_Default, 0, 0, 2);
}

// @f4 0x142b012e0  Havok/behavior/behavior/classes/reflections/hkbHandIkControlDataReflection.cpp:208
extern void* hkbHandIkControlDataHandleChangeModeEnum;
extern void* hkbHandIkControlDataClass_Members_10_m_enum;

void* init_hkbHandIkControlDataClass_Members()
{
    hkbHandIkControlDataClass_Members_10_m_enum = hkbHandIkControlDataHandleChangeModeEnum;
    return hkbHandIkControlDataHandleChangeModeEnum;
}
