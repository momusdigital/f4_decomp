// Functions of Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0060  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:110
namespace ns_finishLoadedObjecthkpRagdollConstraintDataAtoms {
void hkpRagdollConstraintData_Atoms_ctor(void* object);

void finishLoadedObjecthkpRagdollConstraintDataAtoms(void* p)
{
    if (p != 0)
        hkpRagdollConstraintData_Atoms_ctor(p);
}
}   // namespace ns_finishLoadedObjecthkpRagdollConstraintDataAtoms

// @f4 0x141df0080  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:116
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRagdollConstraintDataAtoms() {
}

// @f4 0x141df0090  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:164
namespace ns_finishLoadedObjecthkpRagdollConstraintData {
extern uint8_t hkpRagdollConstraintData_vftable[];
extern void hkpRagdollConstraintData_Atoms_ctor(uint64_t, uint32_t);
extern void hkpRagdollConstraintData_setConeLimitStabilization(uint64_t, uint8_t);
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRagdollConstraintData(uint64_t *p,int finishing)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpRagdollConstraintData_vftable);
    hkpRagdollConstraintData_Atoms_ctor((uint64_t)(p + 4), (uint32_t)(finishing));
    if ((finishing != 0) && (*(char *)((int64_t)p + 0x156) != '\0')) {
      hkpRagdollConstraintData_setConeLimitStabilization((uint64_t)(p), (uint8_t)(1));
    }
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpRagdollConstraintData

// @f4 0x141df00f0  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:170
namespace ns_cleanupLoadedObjecthkpRagdollConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpRagdollConstraintData;

struct hkpRagdollConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRagdollConstraintData(hkpRagdollConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpRagdollConstraintData

// @f4 0x141df0100  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:174
extern unsigned char hkpRagdollConstraintData_vftable[];
void hkpRagdollConstraintData_Atoms_ctor(void*, int);
void hkpConstraintData_ctor(void*, int);

void* getVtablehkpRagdollConstraintData(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    void* tmp;
    unsigned char tmp2[392];
    hkpConstraintData_ctor(&tmp, 0);
    tmp = hkpRagdollConstraintData_vftable;
    hkpRagdollConstraintData_Atoms_ctor(&tmp2[0x10], 0);
    return tmp;
}

// @f4 0x142b05b00  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:100
namespace ns_init_hkpRagdollConstraintDataAtomsClass {
extern unsigned char hkpRagdollConstraintDataAtomsEnums[];
extern unsigned char hkpRagdollConstraintData_AtomsClass_Members[];
extern unsigned char hkpRagdollConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpRagdollConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRagdollConstraintDataAtomsClass, "hkpRagdollConstraintDataAtoms", 0, 384, 0, 0, hkpRagdollConstraintDataAtomsEnums, 1, hkpRagdollConstraintData_AtomsClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpRagdollConstraintDataAtomsClass

// @f4 0x142b05b70  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:154
extern unsigned char hkpRagdollConstraintDataEnums[];
extern unsigned char hkpRagdollConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpRagdollConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRagdollConstraintDataClass()
{
    hkClass_ctor(hkpRagdollConstraintDataClass, "hkpRagdollConstraintData", hkpConstraintDataClass, 416, 0, 0, hkpRagdollConstraintDataEnums, 1, hkpRagdollConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b05be0  Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection.cpp:196
namespace ns_init_hkpRagdollConstraintDataTypeInfo {
extern const char* hkpRagdollConstraintDataTypeInfo;
extern const char* hkpRagdollConstraintDataTypeInfo_m_scopedName;
extern void* hkpRagdollConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpRagdollConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpRagdollConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpRagdollConstraintDataTypeInfo_m_size;
void* getVtablehkpRagdollConstraintData();
void finishLoadedObjecthkpRagdollConstraintData(void* apObject);
void cleanupLoadedObjecthkpRagdollConstraintData(void* apObject);

void init_hkpRagdollConstraintDataTypeInfo()
{
	void* pType = getVtablehkpRagdollConstraintData();
	hkpRagdollConstraintDataTypeInfo = "hkpRagdollConstraintData";
	hkpRagdollConstraintDataTypeInfo_m_scopedName = "!hkpRagdollConstraintData";
	hkpRagdollConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpRagdollConstraintData;
	hkpRagdollConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpRagdollConstraintData;
	hkpRagdollConstraintDataTypeInfo_m_vtable = pType;
	hkpRagdollConstraintDataTypeInfo_m_size = 0x1a0;
}
}   // namespace ns_init_hkpRagdollConstraintDataTypeInfo
