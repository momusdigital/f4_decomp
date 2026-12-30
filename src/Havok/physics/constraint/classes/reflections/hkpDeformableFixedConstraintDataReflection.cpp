// Functions of Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df1e80  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:73
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpDeformableFixedConstraintDataAtoms() {
}

// @f4 0x141df1e90  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:79
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpDeformableFixedConstraintDataAtoms() {
}

// @f4 0x141df1ea0  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:127
namespace ns_finishLoadedObjecthkpDeformableFixedConstraintData {
extern uint8_t hkpDeformableFixedConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpDeformableFixedConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpDeformableFixedConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpDeformableFixedConstraintData

// @f4 0x141df1ed0  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:133
namespace ns_cleanupLoadedObjecthkpDeformableFixedConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpDeformableFixedConstraintData;

struct hkpDeformableFixedConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpDeformableFixedConstraintData(hkpDeformableFixedConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpDeformableFixedConstraintData

// @f4 0x141df1ee0  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:137
namespace ns_getVtablehkpDeformableFixedConstraintData {
// src: PC_PDB_2019 0x141df1ee0


// The class constructor is reached by its address.
void hkpConstraintData_ctor(void* object, hkFinishLoadedObjectFlag flag);

// The vtable this helper hands out.
extern char hkpDeformableFixedConstraintData_vftable;

void* getVtablehkpDeformableFixedConstraintData()
{
    unsigned char u[0x170];
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpConstraintData_ctor(u, flag);
    return &hkpDeformableFixedConstraintData_vftable;
}
}   // namespace ns_getVtablehkpDeformableFixedConstraintData

// @f4 0x141df1f30  Havok/physics/constraint/data/deformablefixed/hkpDeformableFixedConstraintData.h:71
namespace ns_hkpDeformableFixedConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hkpDeformableFixedConstraintData;

struct hkpDeformableFixedConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpDeformableFixedConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpDeformableFixedConstraintData_ctor_hkFinishLoadedObjectFlag(hkpDeformableFixedConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpDeformableFixedConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpDeformableFixedConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b080d0  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:63
extern unsigned char hkpDeformableFixedConstraintData_AtomsClass_Members[];
extern unsigned char hkpDeformableFixedConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpDeformableFixedConstraintDataAtomsClass()
{
    hkClass_ctor(hkpDeformableFixedConstraintDataAtomsClass, "hkpDeformableFixedConstraintDataAtoms", 0, 336, 0, 0, 0, 0, hkpDeformableFixedConstraintData_AtomsClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b08130  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:117
namespace ns_init_hkpDeformableFixedConstraintDataClass {
// Builds the static hkClass descriptor for hkpDeformableFixedConstraintData: the
// hkClass named by the string below, derived from hkpConstraintData, 0x170 bytes
// large, with the single declared member "atoms".
// src: string "hkpDeformableFixedConstraintData" in the executable (reasoned name).

struct hkClass;
struct hkClassMember;
struct hkClassEnum;

// hkClass registration constructor: fills the class descriptor from its parts.
void hkClass_ctor(hkClass* self, const char* name, const hkClass* parent, int objectSize,
                   const void* interfaces, int numImplementedInterfaces,
                   const hkClassEnum* enums, int numEnums, const hkClassMember* members,
                   int numMembers, const hkClass* describedClass, void* defaultObject,
                   uint32_t flags, int version);

// The descriptor this unit fills, its parent class, and the class's member table.
extern hkClass hkpDeformableFixedConstraintDataClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClassMember hkpDeformableFixedConstraintDataClass_Members;

void hkpDeformableFixedConstraintData_RegisterClass()
{
    hkClass_ctor(&hkpDeformableFixedConstraintDataClass, "hkpDeformableFixedConstraintData", &hkpConstraintDataClass, 0x170, 0, 0,
                  0, 0, &hkpDeformableFixedConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpDeformableFixedConstraintDataClass

// @f4 0x142b081a0  Havok/physics/constraint/classes/reflections/hkpDeformableFixedConstraintDataReflection.cpp:159
extern const char* hkpDeformableFixedConstraintDataTypeInfo;
extern const char* hkpDeformableFixedConstraintDataTypeInfo_m_scopedName;
extern void* hkpDeformableFixedConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpDeformableFixedConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpDeformableFixedConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpDeformableFixedConstraintDataTypeInfo_m_size;
void* getVtablehkpDeformableFixedConstraintData();
void finishLoadedObjecthkpDeformableFixedConstraintData(void* apObject);
void cleanupLoadedObjecthkpDeformableFixedConstraintData(void* apObject);

void init_hkpDeformableFixedConstraintDataTypeInfo()
{
	void* pType = getVtablehkpDeformableFixedConstraintData();
	hkpDeformableFixedConstraintDataTypeInfo = "hkpDeformableFixedConstraintData";
	hkpDeformableFixedConstraintDataTypeInfo_m_scopedName = "!hkpDeformableFixedConstraintData";
	hkpDeformableFixedConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpDeformableFixedConstraintData;
	hkpDeformableFixedConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpDeformableFixedConstraintData;
	hkpDeformableFixedConstraintDataTypeInfo_m_vtable = pType;
	hkpDeformableFixedConstraintDataTypeInfo_m_size = 0x170;
}
