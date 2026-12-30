// Functions of Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df2aa0  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:71
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms() {
}

// @f4 0x141df2ab0  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:77
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms() {
}

// @f4 0x141df2ac0  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:125
extern uint8_t hkpPointToPlaneConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpPointToPlaneConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpPointToPlaneConstraintData_vftable);
  }
  return;
}

// @f4 0x141df2af0  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:131
namespace ns_cleanupLoadedObjecthkpPointToPlaneConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpPointToPlaneConstraintData;

struct hkpPointToPlaneConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpPointToPlaneConstraintData(hkpPointToPlaneConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPointToPlaneConstraintData

// @f4 0x141df2b00  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:135
namespace ns_getVtablehkpPointToPlaneConstraintData {
// src: PC_PDB_2019 0x141df2b00


// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    hkpPointToPlaneConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2b00
const void* getVtablehkpPointToPlaneConstraintData()
{
    hkpPointToPlaneConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpPointToPlaneConstraintData

// @f4 0x141df2b40  Havok/physics/constraint/data/pointtoplane/hkpPointToPlaneConstraintData.h:66
namespace ns_hkpPointToPlaneConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hkpPointToPlaneConstraintData;

struct hkpPointToPlaneConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpPointToPlaneConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpPointToPlaneConstraintData_ctor_hkFinishLoadedObjectFlag(hkpPointToPlaneConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpPointToPlaneConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpPointToPlaneConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b08d30  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:61
extern unsigned char hkpPointToPlaneConstraintData_AtomsClass_Members[];
extern unsigned char hkpPointToPlaneConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPlaneConstraintDataAtomsClass()
{
    hkClass_ctor(hkpPointToPlaneConstraintDataAtomsClass, "hkpPointToPlaneConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpPointToPlaneConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b08d90  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:115
extern unsigned char hkpPointToPlaneConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpPointToPlaneConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPointToPlaneConstraintDataClass()
{
    hkClass_ctor(hkpPointToPlaneConstraintDataClass, "hkpPointToPlaneConstraintData", hkpConstraintDataClass, 192, 0, 0, 0, 0, hkpPointToPlaneConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b08e00  Havok/physics/constraint/classes/reflections/hkpPointToPlaneConstraintDataReflection.cpp:157
extern const void* hkpPointToPlaneConstraintDataTypeInfo;
extern const void* hkpPointToPlaneConstraintDataTypeInfo_m_scopedName;
extern void (*hkpPointToPlaneConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpPointToPlaneConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpPointToPlaneConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpPointToPlaneConstraintDataTypeInfo_m_size;
extern char str_hkpPointToPlaneConstraintData[];
extern char str_hkpPointToPlaneConstraintData_2[];
void* getVtablehkpPointToPlaneConstraintData();
void finishLoadedObjecthkpPointToPlaneConstraintData();
void cleanupLoadedObjecthkpPointToPlaneConstraintData();

void init_hkpPointToPlaneConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpPointToPlaneConstraintData();
	hkpPointToPlaneConstraintDataTypeInfo = str_hkpPointToPlaneConstraintData;
	hkpPointToPlaneConstraintDataTypeInfo_m_scopedName = str_hkpPointToPlaneConstraintData_2;
	hkpPointToPlaneConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPointToPlaneConstraintData;
	hkpPointToPlaneConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPointToPlaneConstraintData;
	hkpPointToPlaneConstraintDataTypeInfo_m_vtable = pResult;
	hkpPointToPlaneConstraintDataTypeInfo_m_size = 0xc0;
}
