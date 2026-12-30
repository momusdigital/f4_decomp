// Functions of Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dedab0  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:95
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpWheelConstraintDataAtoms() {
}

// @f4 0x141dedac0  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:101
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpWheelConstraintDataAtoms() {
}

// @f4 0x141dedad0  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:151
namespace ns_finishLoadedObjecthkpWheelConstraintData {
extern uint8_t hkpWheelConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpWheelConstraintData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *p = reinterpret_cast<uint64_t>(hkpWheelConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpWheelConstraintData

// @f4 0x141dedb00  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:157
namespace ns_cleanupLoadedObjecthkpWheelConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpWheelConstraintData;

struct hkpWheelConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpWheelConstraintData(hkpWheelConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpWheelConstraintData

// @f4 0x141dedb10  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:161
namespace ns_getVtablehkpWheelConstraintData {
// src: PC_PDB_2019 0x141dedb10


// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0x188 bytes.
class hkpWheelConstraintData : public hkpConstraintData
{
public:
    hkpWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0x180];
};

// src: PC_PDB_2019 0x141dedb10
const void* getVtablehkpWheelConstraintData()
{
    hkpWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpWheelConstraintData

// @f4 0x141dedb70  Havok/physics/constraint/data/wheel/hkpWheelConstraintData.h:90
namespace ns_hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hkpWheelConstraintData;

struct hkpWheelConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkpWheelConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag(hkpWheelConstraintData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpWheelConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpWheelConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b03970  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:85
extern unsigned char hkpWheelConstraintDataAtomsEnums[];
extern unsigned char hkpWheelConstraintData_AtomsClass_Members[];
extern unsigned char hkpWheelConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelConstraintDataAtomsClass()
{
    hkClass_ctor(hkpWheelConstraintDataAtomsClass, "hkpWheelConstraintDataAtoms", 0, 336, 0, 0, hkpWheelConstraintDataAtomsEnums, 1, hkpWheelConstraintData_AtomsClass_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142b039e0  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:141
namespace ns_init_hkpWheelConstraintDataClass {
extern "C" char hkpWheelConstraintDataClass_Members[];
extern "C" char hkpConstraintDataClass[];
extern "C" char hkpWheelConstraintDataClass[];
// src: the "hkpWheelConstraintData" type-name string in the executable.
extern "C" void hkClass_ctor(void* registry, const char* typeName, const void* typeData, uint32_t typeSize,
    void* a, uint32_t b, void* c, uint32_t d, void* e, uint32_t f, void* g, void* h, uint32_t i, uint32_t j);
void RegisterWheelConstraintDataType()
{
    hkClass_ctor(&hkpWheelConstraintDataClass, "hkpWheelConstraintData", &hkpConstraintDataClass, 0x190,
        nullptr, 0, nullptr, 0, &hkpWheelConstraintDataClass_Members, 3, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkpWheelConstraintDataClass

// @f4 0x142b03a50  Havok/physics/constraint/classes/reflections/hkpWheelConstraintDataReflection.cpp:183
extern const char* hkpWheelConstraintDataTypeInfo;
extern const char* hkpWheelConstraintDataTypeInfo_m_scopedName;
extern void* hkpWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpWheelConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpWheelConstraintDataTypeInfo_m_size;
void* getVtablehkpWheelConstraintData();
void finishLoadedObjecthkpWheelConstraintData(void* apObject);
void cleanupLoadedObjecthkpWheelConstraintData(void* apObject);

void init_hkpWheelConstraintDataTypeInfo()
{
	void* pType = getVtablehkpWheelConstraintData();
	hkpWheelConstraintDataTypeInfo = "hkpWheelConstraintData";
	hkpWheelConstraintDataTypeInfo_m_scopedName = "!hkpWheelConstraintData";
	hkpWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpWheelConstraintData;
	hkpWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpWheelConstraintData;
	hkpWheelConstraintDataTypeInfo_m_vtable = pType;
	hkpWheelConstraintDataTypeInfo_m_size = 0x190;
}
