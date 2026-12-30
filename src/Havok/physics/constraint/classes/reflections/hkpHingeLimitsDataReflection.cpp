// Functions of Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df21b0  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:87
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpHingeLimitsDataAtoms() {
}

// @f4 0x141df21c0  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:93
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpHingeLimitsDataAtoms() {
}

// @f4 0x141df2200  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:147
namespace ns_cleanupLoadedObjecthkpHingeLimitsData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpHingeLimitsData;

struct hkpHingeLimitsData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpHingeLimitsData(hkpHingeLimitsData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpHingeLimitsData

// @f4 0x141df2210  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:151
namespace ns_getVtablehkpHingeLimitsData {
// src: PC_PDB_2019 0x141df2210


// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A wheel constraint's data block, 0xd8 bytes.
class hkpHingeLimitsData : public hkpConstraintData
{
public:
    hkpHingeLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xa8];
};

// src: PC_PDB_2019 0x141df2210
const void* getVtablehkpHingeLimitsData()
{
    hkpHingeLimitsData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpHingeLimitsData

// @f4 0x141df2250  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.h:81
namespace ns_hkpHingeLimitsData_ctor_hkFinishLoadedObjectFlag {
struct hkpHingeLimitsData;

struct hkpHingeLimitsData
{
    void* m0; // +0x0
};

extern unsigned char hkpHingeLimitsData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpHingeLimitsData_ctor(hkpHingeLimitsData* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpHingeLimitsData_vftable;
    return apArg1;
}
}   // namespace ns_hkpHingeLimitsData_ctor_hkFinishLoadedObjectFlag

// @f4 0x142b084d0  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:77
extern unsigned char hkpHingeLimitsDataAtomsEnums[];
extern unsigned char hkpHingeLimitsData_AtomsClass_Members[];
extern unsigned char hkpHingeLimitsDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataAtomsClass()
{
    hkClass_ctor(hkpHingeLimitsDataAtomsClass, "hkpHingeLimitsDataAtoms", 0, 144, 0, 0, hkpHingeLimitsDataAtomsEnums, 1, hkpHingeLimitsData_AtomsClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b08540  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:131
extern unsigned char hkpHingeLimitsDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpHingeLimitsDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpHingeLimitsDataClass()
{
    hkClass_ctor(hkpHingeLimitsDataClass, "hkpHingeLimitsData", hkpConstraintDataClass, 176, 0, 0, 0, 0, hkpHingeLimitsDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b085b0  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:173
extern const void* hkpHingeLimitsDataTypeInfo;
extern const void* hkpHingeLimitsDataTypeInfo_m_scopedName;
extern void (*hkpHingeLimitsDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpHingeLimitsDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpHingeLimitsDataTypeInfo_m_vtable;
extern unsigned __int64 hkpHingeLimitsDataTypeInfo_m_size;
extern char str_hkpHingeLimitsData[];
extern char str_hkpHingeLimitsData_2[];
void* getVtablehkpHingeLimitsData();
void finishLoadedObjecthkpHingeLimitsData();
void cleanupLoadedObjecthkpHingeLimitsData();

void init_hkpHingeLimitsDataTypeInfo()
{
	void* pResult = getVtablehkpHingeLimitsData();
	hkpHingeLimitsDataTypeInfo = str_hkpHingeLimitsData;
	hkpHingeLimitsDataTypeInfo_m_scopedName = str_hkpHingeLimitsData_2;
	hkpHingeLimitsDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpHingeLimitsData;
	hkpHingeLimitsDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpHingeLimitsData;
	hkpHingeLimitsDataTypeInfo_m_vtable = pResult;
	hkpHingeLimitsDataTypeInfo_m_size = 0xb0;
}
