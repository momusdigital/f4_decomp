// Functions of Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de8760  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:93
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void* object)
{
    if (object != 0)
        hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de8780  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:99
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms() {
}

// @f4 0x141de8790  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:147
extern uint8_t hkpPrismaticConstraintData_vftable[];
extern void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPrismaticConstraintData(uint64_t *p,uint32_t finishing)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpPrismaticConstraintData_vftable);
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint64_t)(p + 4), (uint64_t)(finishing));
  }
  return;
}

// @f4 0x141de87d0  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:153
namespace ns_cleanupLoadedObjecthkpPrismaticConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpPrismaticConstraintData;

struct hkpPrismaticConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPrismaticConstraintData(hkpPrismaticConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPrismaticConstraintData

// @f4 0x141de87e0  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:157
namespace ns_getVtablehkpPrismaticConstraintData {
extern uint8_t hkpPrismaticConstraintData_vftable;

void hkpConstraintData_ctor(void* object, uint32_t flags);
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct LocalState
{
    void* vtable;
    uint8_t unk08[0x118];
};

void* getVtablehkpPrismaticConstraintData()
{
    LocalState u;
    hkpConstraintData_ctor(&u, 0);
    u.vtable = &hkpPrismaticConstraintData_vftable;
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint8_t*)&u + 0x20, 0);
    return u.vtable;
}
}   // namespace ns_getVtablehkpPrismaticConstraintData

// @f4 0x141de8820  Havok/physics/constraint/data/prismatic/hkpPrismaticConstraintData.h:90
namespace ns_hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction


extern "C" {
void hkpConstraintData_ctor(void* self, hkFinishLoadedObjectFlag flag);
void hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
extern char hkpPrismaticConstraintData_vftable[];
}

struct hkpPrismaticConstraintData {
    char base[0x20];
    char atoms[1];
};

hkpPrismaticConstraintData* hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag(hkpPrismaticConstraintData* self, hkFinishLoadedObjectFlag f)
{
    hkpConstraintData_ctor(self, f);
    *(void**)self = hkpPrismaticConstraintData_vftable;
    hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(self->atoms, f);
    return self;
}
}   // namespace ns_hkpPrismaticConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b00380  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:83
extern unsigned char hkpPrismaticConstraintDataAtomsEnums[];
extern unsigned char hkpPrismaticConstraintData_AtomsClass_Members[];
extern unsigned char hkpPrismaticConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataAtomsClass, "hkpPrismaticConstraintDataAtoms", 0, 256, 0, 0, hkpPrismaticConstraintDataAtomsEnums, 1, hkpPrismaticConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142b003f0  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:137
extern unsigned char hkpPrismaticConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPrismaticConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPrismaticConstraintDataClass()
{
    hkClass_ctor(hkpPrismaticConstraintDataClass, "hkpPrismaticConstraintData", hkpConstraintDataClass, 288, 0, 0, 0, 0, hkpPrismaticConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b00460  Havok/physics/constraint/classes/reflections/hkpPrismaticConstraintDataReflection.cpp:179
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkpPrismaticConstraintData();
void finishLoadedObjecthkpPrismaticConstraintData();

extern const char* hkpPrismaticConstraintDataTypeInfo;
extern const char* hkpPrismaticConstraintDataTypeInfo_m_scopedName;
extern void (*hkpPrismaticConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void* hkpPrismaticConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpPrismaticConstraintDataTypeInfo_m_vtable;
extern uint64_t hkpPrismaticConstraintDataTypeInfo_m_size;
extern unsigned char cleanupLoadedObjecthkpPrismaticConstraintData[];

void init_hkpPrismaticConstraintDataTypeInfo()
{
    void* parent = getVtablehkpPrismaticConstraintData();
    hkpPrismaticConstraintDataTypeInfo_m_size = 0x120;
    hkpPrismaticConstraintDataTypeInfo = "hkpPrismaticConstraintData";
    hkpPrismaticConstraintDataTypeInfo_m_scopedName = "!hkpPrismaticConstraintData";
    hkpPrismaticConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPrismaticConstraintData;
    hkpPrismaticConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPrismaticConstraintData;
    hkpPrismaticConstraintDataTypeInfo_m_vtable = parent;
}
