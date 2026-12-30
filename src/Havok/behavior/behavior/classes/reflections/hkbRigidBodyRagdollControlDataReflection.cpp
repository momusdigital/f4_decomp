// Functions of Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9680  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:257
extern unsigned char hkbKeyFrameControlDataClass[];

void* hkbKeyFrameControlData_staticClass()
{
    return hkbKeyFrameControlDataClass;
}

// @f4 0x141de9690  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:356
extern unsigned char hkbRigidBodyRagdollControlDataClass[];

void* hkbRigidBodyRagdollControlData_staticClass()
{
    return hkbRigidBodyRagdollControlDataClass;
}

// @f4 0x141de96a0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:264
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyFrameControlData() {
}

// @f4 0x141de96b0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:270
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyFrameControlData() {
}

// @f4 0x141de96c0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:363
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbRigidBodyRagdollControlData() {
}

// @f4 0x141de96d0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:369
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRigidBodyRagdollControlData() {
}

// @f4 0x141de96e0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlData.h:125
struct Obj
{
    void* hkbKeyFrameControlData_ctor();
};

void* Obj::hkbKeyFrameControlData_ctor()
{
    return this;
}

// @f4 0x141de96f0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlData.h:159
namespace ns_hkbRigidBodyRagdollControlData_ctor {
class hkbRigidBodyRagdollControlData {
public:
    hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag);
};

hkbRigidBodyRagdollControlData::hkbRigidBodyRagdollControlData(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbRigidBodyRagdollControlData_ctor

// @f4 0x141de9700  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlData.h:21
namespace ns_hkbKeyFrameControlData_operator_new {
// src: PC_PDB_2019 0x141de9700
class hkbRigidBodyRagdollControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRigidBodyRagdollControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbKeyFrameControlData_operator_new

// @f4 0x141de9710  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlData.h:134
void* hkbRigidBodyRagdollControlData_operator_new(__int64, void* p)
{
    return p;
}

// @f4 0x142b015b0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:254
extern unsigned char hkbKeyFrameControlDataClass_Members[];
extern const char hkbKeyFrameControlData_Default[];
extern unsigned char hkbKeyFrameControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbKeyFrameControlDataClass()
{
    hkClass_ctor(hkbKeyFrameControlDataClass, "hkbKeyFrameControlData", 0, 48, 0, 0, 0, 0, hkbKeyFrameControlDataClass_Members, 12, hkbKeyFrameControlData_Default, 0, 0, 0);
}

// @f4 0x142b01620  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlDataReflection.cpp:353
extern unsigned char hkbRigidBodyRagdollControlData_Default[];
extern unsigned char hkbRigidBodyRagdollControlDataClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlDataClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlDataClass, "hkbRigidBodyRagdollControlData", 0, 64, 0, 0, 0, 0, hkbRigidBodyRagdollControlDataClass_Members, 2, hkbRigidBodyRagdollControlData_Default, 0, 0, 2);
}
