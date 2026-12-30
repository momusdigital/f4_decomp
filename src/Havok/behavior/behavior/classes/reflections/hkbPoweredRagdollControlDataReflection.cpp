// Functions of Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9ab0  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection.cpp:158
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbPoweredRagdollControlData() {
}

// @f4 0x141de9ac0  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection.cpp:164
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbPoweredRagdollControlData() {
}

// @f4 0x141de9ad0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlData.h:47
struct Obj
{
    void* hkbPoweredRagdollControlData_ctor();
};

void* Obj::hkbPoweredRagdollControlData_ctor()
{
    return this;
}

// @f4 0x141de9ae0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlData.h:20
// src: PC_PDB_2019 0x141de9ae0
class hkbPoweredRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbPoweredRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b01a20  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlDataReflection.cpp:148
extern unsigned char hkbPoweredRagdollControlData_Default[];
extern unsigned char hkbPoweredRagdollControlDataClass_Members[];
extern unsigned char hkbPoweredRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlDataClass()
{
    hkClass_ctor(hkbPoweredRagdollControlDataClass, "hkbPoweredRagdollControlData", 0, 32, 0, 0, 0, 0, hkbPoweredRagdollControlDataClass_Members, 5, hkbPoweredRagdollControlData_Default, 0, 0, 3);
}
