// Functions of Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418baa30  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:64
extern unsigned char hknpRagdollDataClass[];

void* hknpRagdollData_staticClass()
{
    return hknpRagdollDataClass;
}

// @f4 0x1418baa40  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:71
void hknpRagdollData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpRagdollData(void* object)
{
    if (object != 0)
        hknpRagdollData_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x1418baa60  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:77
namespace ns_cleanupLoadedObjecthknpRagdollData {
struct hknpRagdollData;

struct hknpRagdollData
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpRagdollData(hknpRagdollData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpRagdollData

// @f4 0x1418baa70  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:81
namespace ns_getVtablehknpRagdollData {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int f = 0) : m_finishing(f) {}
    int m_finishing;
};

class hknpRagdollData
{
public:
    hknpRagdollData(hkFinishLoadedObjectFlag f);
    virtual void v0();
    char pad[0x80];
};

// src: PC_PDB_2019 0x1418baa70
const void* getVtablehknpRagdollData()
{
    hknpRagdollData u(hkFinishLoadedObjectFlag(0));
    return *(const void**)&u;
}
}   // namespace ns_getVtablehknpRagdollData

// @f4 0x142ae26a0  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:61
extern unsigned char hknpRagdollDataClass_Members[];
extern unsigned char hknpRagdollDataClass[];
extern unsigned char hknpPhysicsSystemDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRagdollDataClass()
{
    hkClass_ctor(hknpRagdollDataClass, "hknpRagdollData", hknpPhysicsSystemDataClass, 144, 0, 0, 0, 0, hknpRagdollDataClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae2710  Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection.cpp:103
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpRagdollData();
void finishLoadedObjecthknpRagdollData();
void cleanupLoadedObjecthknpRagdollData();

extern const char* hknpRagdollDataTypeInfo;
extern const char* hknpRagdollDataTypeInfo_m_scopedName;
extern void (*hknpRagdollDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpRagdollDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpRagdollDataTypeInfo_m_vtable;
extern uint64_t hknpRagdollDataTypeInfo_m_size;

void init_hknpRagdollDataTypeInfo()
{
    void* parent = getVtablehknpRagdollData();
    hknpRagdollDataTypeInfo_m_size = 0x90;
    hknpRagdollDataTypeInfo = "hknpRagdollData";
    hknpRagdollDataTypeInfo_m_scopedName = "!hknpRagdollData";
    hknpRagdollDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpRagdollData;
    hknpRagdollDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpRagdollData;
    hknpRagdollDataTypeInfo_m_vtable = parent;
}
