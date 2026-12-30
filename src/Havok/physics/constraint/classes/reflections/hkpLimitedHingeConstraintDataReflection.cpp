// Functions of Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2330  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:95
namespace ns_finishLoadedObjecthkpLimitedHingeConstraintDataAtoms {
void hkpLimitedHingeConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void* p)
{
    if (p != 0)
        hkpLimitedHingeConstraintData_Atoms_ctor(p);
}
}   // namespace ns_finishLoadedObjecthkpLimitedHingeConstraintDataAtoms

// @f4 0x141df2350  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:101
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms() {
}

// @f4 0x141df2360  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:149
namespace ns_finishLoadedObjecthkpLimitedHingeConstraintData {
extern uint8_t hkpLimitedHingeConstraintData_vftable[];
extern void hkpLimitedHingeConstraintData_Atoms_ctor(uint64_t, uint64_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpLimitedHingeConstraintData(uint64_t *p,uint32_t finishing)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpLimitedHingeConstraintData_vftable);
    hkpLimitedHingeConstraintData_Atoms_ctor((uint64_t)(p + 4), (uint64_t)(finishing));
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpLimitedHingeConstraintData

// @f4 0x141df23a0  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:155
namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpLimitedHingeConstraintData;

struct hkpLimitedHingeConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLimitedHingeConstraintData(hkpLimitedHingeConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpLimitedHingeConstraintData

// @f4 0x141df23b0  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:159
extern unsigned char hkpLimitedHingeConstraintData_vftable[];
void hkpLimitedHingeConstraintData_Atoms_ctor(void*, int);
void hkpConstraintData_ctor(void*, int);

void* getVtablehkpLimitedHingeConstraintData(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[280];
    hkpConstraintData_ctor(&tmp, 0);
    tmp = hkpLimitedHingeConstraintData_vftable;
    hkpLimitedHingeConstraintData_Atoms_ctor(&tmp2[0x10], 0);
    return tmp;
}

// @f4 0x141df23f0  Havok/physics/constraint/data/limitedhinge/hkpLimitedHingeConstraintData.h:96
namespace ns_hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction


extern "C" {
void hkpConstraintData_ctor(void* self, hkFinishLoadedObjectFlag flag);
void hkpLimitedHingeConstraintData_Atoms_ctor(void* self, hkFinishLoadedObjectFlag flag);
extern char hkpLimitedHingeConstraintData_vftable[];
}

struct hkpLimitedHingeConstraintData {
    char base[0x20];
    char atoms[1];
};

hkpLimitedHingeConstraintData* hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag(hkpLimitedHingeConstraintData* self, hkFinishLoadedObjectFlag f)
{
    hkpConstraintData_ctor(self, f);
    *(void**)self = hkpLimitedHingeConstraintData_vftable;
    hkpLimitedHingeConstraintData_Atoms_ctor(self->atoms, f);
    return self;
}
}   // namespace ns_hkpLimitedHingeConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b086e0  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:85
namespace ns_init_hkpLimitedHingeConstraintDataAtomsClass {
extern unsigned char hkpLimitedHingeConstraintDataAtomsEnums[];
extern unsigned char hkpLimitedHingeConstraintData_AtomsClass_Members[];
extern unsigned char hkpLimitedHingeConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpLimitedHingeConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataAtomsClass, "hkpLimitedHingeConstraintDataAtoms", 0, 272, 0, 0, hkpLimitedHingeConstraintDataAtomsEnums, 1, hkpLimitedHingeConstraintData_AtomsClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpLimitedHingeConstraintDataAtomsClass

// @f4 0x142b08750  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:139
extern unsigned char hkpLimitedHingeConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpLimitedHingeConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLimitedHingeConstraintDataClass()
{
    hkClass_ctor(hkpLimitedHingeConstraintDataClass, "hkpLimitedHingeConstraintData", hkpConstraintDataClass, 304, 0, 0, 0, 0, hkpLimitedHingeConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b087c0  Havok/physics/constraint/classes/reflections/hkpLimitedHingeConstraintDataReflection.cpp:181
namespace ns_init_hkpLimitedHingeConstraintDataTypeInfo {
extern const char* hkpLimitedHingeConstraintDataTypeInfo;
extern const char* hkpLimitedHingeConstraintDataTypeInfo_m_scopedName;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpLimitedHingeConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpLimitedHingeConstraintDataTypeInfo_m_size;
void* getVtablehkpLimitedHingeConstraintData();
void finishLoadedObjecthkpLimitedHingeConstraintData(void* apObject);
void cleanupLoadedObjecthkpLimitedHingeConstraintData(void* apObject);

void init_hkpLimitedHingeConstraintDataTypeInfo()
{
	void* pType = getVtablehkpLimitedHingeConstraintData();
	hkpLimitedHingeConstraintDataTypeInfo = "hkpLimitedHingeConstraintData";
	hkpLimitedHingeConstraintDataTypeInfo_m_scopedName = "!hkpLimitedHingeConstraintData";
	hkpLimitedHingeConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpLimitedHingeConstraintData;
	hkpLimitedHingeConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpLimitedHingeConstraintData;
	hkpLimitedHingeConstraintDataTypeInfo_m_vtable = pType;
	hkpLimitedHingeConstraintDataTypeInfo_m_size = 0x130;
}
}   // namespace ns_init_hkpLimitedHingeConstraintDataTypeInfo
