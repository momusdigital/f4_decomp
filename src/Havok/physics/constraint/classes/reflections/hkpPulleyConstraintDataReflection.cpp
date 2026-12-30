// Functions of Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2c90  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:71
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpPulleyConstraintDataAtoms() {
}

// @f4 0x141df2ca0  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:77
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPulleyConstraintDataAtoms() {
}

// @f4 0x141df2cb0  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:125
extern uint8_t hkpPulleyConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPulleyConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpPulleyConstraintData_vftable);
  }
  return;
}

// @f4 0x141df2ce0  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:131
namespace ns_cleanupLoadedObjecthkpPulleyConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpPulleyConstraintData;

struct hkpPulleyConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPulleyConstraintData(hkpPulleyConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPulleyConstraintData

// @f4 0x141df2cf0  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:135
namespace ns_getVtablehkpPulleyConstraintData {

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    hkpPulleyConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x88];  // 0x08
};

void* getVtablehkpPulleyConstraintData()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpPulleyConstraintData u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkpPulleyConstraintData

// @f4 0x141df2d40  Havok/physics/constraint/data/pulley/hkpPulleyConstraintData.h:63
namespace ns_hkpPulleyConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hkpPulleyConstraintData;

struct hkpPulleyConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpPulleyConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpPulleyConstraintData_ctor_hkFinishLoadedObjectFlag(hkpPulleyConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpPulleyConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpPulleyConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b09000  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:61
extern unsigned char hkpPulleyConstraintData_AtomsClass_Members[];
extern unsigned char hkpPulleyConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPulleyConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPulleyConstraintDataAtomsClass, "hkpPulleyConstraintDataAtoms", 0, 112, 0, 0, 0, 0, hkpPulleyConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b09060  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:115
extern unsigned char hkpPulleyConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPulleyConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPulleyConstraintDataClass()
{
    hkClass_ctor(hkpPulleyConstraintDataClass, "hkpPulleyConstraintData", hkpConstraintDataClass, 144, 0, 0, 0, 0, hkpPulleyConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b090d0  Havok/physics/constraint/classes/reflections/hkpPulleyConstraintDataReflection.cpp:157
extern const void* hkpPulleyConstraintDataTypeInfo;
extern const void* hkpPulleyConstraintDataTypeInfo_m_scopedName;
extern void (*hkpPulleyConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpPulleyConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpPulleyConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpPulleyConstraintDataTypeInfo_m_size;
extern char str_hkpPulleyConstraintData[];
extern char str_hkpPulleyConstraintData_2[];
void* getVtablehkpPulleyConstraintData();
void finishLoadedObjecthkpPulleyConstraintData();
void cleanupLoadedObjecthkpPulleyConstraintData();

void init_hkpPulleyConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPulleyConstraintData();
	hkpPulleyConstraintDataTypeInfo = str_hkpPulleyConstraintData;
	hkpPulleyConstraintDataTypeInfo_m_scopedName = str_hkpPulleyConstraintData_2;
	hkpPulleyConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPulleyConstraintData;
	hkpPulleyConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPulleyConstraintData;
	hkpPulleyConstraintDataTypeInfo_m_vtable = pResult;
	hkpPulleyConstraintDataTypeInfo_m_size = 0x90;
}
