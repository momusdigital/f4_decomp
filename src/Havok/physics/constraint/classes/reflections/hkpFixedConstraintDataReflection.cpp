// Functions of Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df2020  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:75
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpFixedConstraintDataAtoms() {
}

// @f4 0x141df2030  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:81
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpFixedConstraintDataAtoms() {
}

// @f4 0x141df2040  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:129
extern uint8_t hkpFixedConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpFixedConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpFixedConstraintData_vftable);
  }
  return;
}

// @f4 0x141df2070  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:135
namespace ns_cleanupLoadedObjecthkpFixedConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpFixedConstraintData;

struct hkpFixedConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpFixedConstraintData(hkpFixedConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpFixedConstraintData

// @f4 0x141df2080  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:139
namespace ns_getVtablehkpFixedConstraintData {
// src: PC_PDB_2019 0x141df2080


// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpFixedConstraintData : public hkpConstraintData
{
public:
    hkpFixedConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd0];
};

// src: PC_PDB_2019 0x141df2080
const void* getVtablehkpFixedConstraintData()
{
    hkpFixedConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpFixedConstraintData

// @f4 0x141df20d0  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.h:72
namespace ns_hkpFixedConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hkpFixedConstraintData;

struct hkpFixedConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpFixedConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpFixedConstraintData_ctor_hkFinishLoadedObjectFlag(hkpFixedConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpFixedConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpFixedConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b082d0  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:65
extern unsigned char hkpFixedConstraintData_AtomsClass_Members[];
extern unsigned char hkpFixedConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpFixedConstraintDataAtomsClass()
{
    hkClass_ctor(hkpFixedConstraintDataAtomsClass, "hkpFixedConstraintDataAtoms", 0, 192, 0, 0, 0, 0, hkpFixedConstraintData_AtomsClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b08330  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:119
extern unsigned char hkpFixedConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpFixedConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpFixedConstraintDataClass()
{
    hkClass_ctor(hkpFixedConstraintDataClass, "hkpFixedConstraintData", hkpConstraintDataClass, 224, 0, 0, 0, 0, hkpFixedConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b083a0  Havok/physics/constraint/classes/reflections/hkpFixedConstraintDataReflection.cpp:161
namespace ns_init_hkpFixedConstraintDataTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkpFixedConstraintDataTypeInfo;

void finishLoadedObjecthkpFixedConstraintData(void* object, int finishing);
void cleanupLoadedObjecthkpFixedConstraintData(void* object);
const void* getVtablehkpFixedConstraintData();

// Start-up construction of the type description of hkpFixedConstraintData.
// src: STRING "hkpFixedConstraintData"
void init_hkpFixedConstraintDataTypeInfo()
{
    const void* vtable = getVtablehkpFixedConstraintData();
    hkpFixedConstraintDataTypeInfo.m_typeName = "hkpFixedConstraintData";
    hkpFixedConstraintDataTypeInfo.m_scopedName = "!hkpFixedConstraintData";
    hkpFixedConstraintDataTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkpFixedConstraintData;
    hkpFixedConstraintDataTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpFixedConstraintData;
    hkpFixedConstraintDataTypeInfo.m_vtable = vtable;
    hkpFixedConstraintDataTypeInfo.m_size = 0xE0;
}
}   // namespace ns_init_hkpFixedConstraintDataTypeInfo
