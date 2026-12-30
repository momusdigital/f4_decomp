// Functions of Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141e064d0  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:72
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpBridgeConstraintAtom() {
}

// @f4 0x141e064e0  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:78
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpBridgeConstraintAtom() {
}

// @f4 0x141e064f0  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:128
void hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpMalleableConstraintData(void* object)
{
    if (object != 0)
        hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141e06510  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:134
namespace ns_cleanupLoadedObjecthknpMalleableConstraintData {
struct hknpMalleableConstraintData;

struct hknpMalleableConstraintData
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMalleableConstraintData(hknpMalleableConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMalleableConstraintData

// @f4 0x141e06520  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:138
namespace ns_getVtablehknpMalleableConstraintData {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction


struct LocalHkMemoryResourceContainer
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(LocalHkMemoryResourceContainer* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpMalleableConstraintData()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceContainer u;
    hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehknpMalleableConstraintData

// @f4 0x142b110f0  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:62
extern unsigned char hknpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hknpBridgeConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBridgeConstraintAtomClass()
{
    hkClass_ctor(hknpBridgeConstraintAtomClass, "hknpBridgeConstraintAtom", hkpConstraintAtomClass, 24, 0, 0, 0, 0, hknpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b11160  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:118
struct ReflectionClass;
struct ReflectionMember;

extern ReflectionClass hknpMalleableConstraintDataClass;
extern const ReflectionClass hkpWrappedConstraintDataClass;
extern const ReflectionMember hknpMalleableConstraintDataClass_Members[];

void hkClass_ctor(ReflectionClass* type, const char* name,
    const ReflectionClass* base, int32_t objectSize,
    const void* interfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount,
    const ReflectionMember* members, int32_t memberCount,
    const void* defaults, const void* attributes,
    uint32_t flags, int32_t version);

void init_hknpMalleableConstraintDataClass()
{
    hkClass_ctor(&hknpMalleableConstraintDataClass, "hknpMalleableConstraintData",
        &hkpWrappedConstraintDataClass, 0x40, 0, 0, 0, 0, hknpMalleableConstraintDataClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b111d0  Havok/physics/physics/classes/reflections/hknpBridgeConstraintAtomReflection.cpp:160
extern const char* hknpMalleableConstraintDataTypeInfo;
extern const char* hknpMalleableConstraintDataTypeInfo_m_scopedName;
extern void* hknpMalleableConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpMalleableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpMalleableConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hknpMalleableConstraintDataTypeInfo_m_size;
void* getVtablehknpMalleableConstraintData();
void finishLoadedObjecthknpMalleableConstraintData(void* apObject);
void cleanupLoadedObjecthknpMalleableConstraintData(void* apObject);

void init_hknpMalleableConstraintDataTypeInfo()
{
	void* pType = getVtablehknpMalleableConstraintData();
	hknpMalleableConstraintDataTypeInfo = "hknpMalleableConstraintData";
	hknpMalleableConstraintDataTypeInfo_m_scopedName = "!hknpMalleableConstraintData";
	hknpMalleableConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMalleableConstraintData;
	hknpMalleableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMalleableConstraintData;
	hknpMalleableConstraintDataTypeInfo_m_vtable = pType;
	hknpMalleableConstraintDataTypeInfo_m_size = 0x40;
}
