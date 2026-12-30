// Functions of Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/ConstructedObject.h"
#include "shared/hkTypeInfo.h"

// @f4 0x141df1900  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:73
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms()
{
}

// @f4 0x141df1910  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:79
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms()
{
}

// @f4 0x141df1920  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:127
namespace ns_finishLoadedObjecthkpBallAndSocketConstraintData {
uint64_t hkpConstraintData_ctor(uint64_t);

extern unsigned char hkpBallAndSocketConstraintData_vftable[];

void finishLoadedObjecthkpBallAndSocketConstraintData(uint64_t p)
{
    if (!(p == 0)) {
        hkpConstraintData_ctor(p);
        *reinterpret_cast<uint64_t*>(p) = reinterpret_cast<uintptr_t>(hkpBallAndSocketConstraintData_vftable);
    }
}
}   // namespace ns_finishLoadedObjecthkpBallAndSocketConstraintData

// @f4 0x141df1950  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:133
namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpBallAndSocketConstraintData;

struct hkpBallAndSocketConstraintData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpBallAndSocketConstraintData(hkpBallAndSocketConstraintData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpBallAndSocketConstraintData

// @f4 0x141df1960  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:137
namespace ns_getVtablehkpBallAndSocketConstraintData {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

extern void* hkpBallAndSocketConstraintData_vftable[];
void hkpConstraintData_ctor(void*, unsigned int);

void* getVtablehkpBallAndSocketConstraintData()
{
	Localm78 u;
	hkpConstraintData_ctor(&u, 0);
	return hkpBallAndSocketConstraintData_vftable;
}
}   // namespace ns_getVtablehkpBallAndSocketConstraintData

// @f4 0x141df19a0  Havok/physics/constraint/data/ballandsocket/hkpBallAndSocketConstraintData.h:69
// Base constructor of the object.
void hkpConstraintData_ctor(ConstructedObject* object);

extern const char hkpBallAndSocketConstraintData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkpBallAndSocketConstraintData_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hkpConstraintData_ctor(object);
    object->vtable = &hkpBallAndSocketConstraintData_vftable;
    return object;
}

// @f4 0x142b07b00  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:63
namespace ns_init_hkpBallAndSocketConstraintDataAtomsClass {
extern unsigned char hkpBallAndSocketConstraintData_AtomsClass_Members[];
extern unsigned char hkpBallAndSocketConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpBallAndSocketConstraintDataAtomsClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataAtomsClass, "hkpBallAndSocketConstraintDataAtoms", 0, 80, 0, 0, 0, 0, hkpBallAndSocketConstraintData_AtomsClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkpBallAndSocketConstraintDataAtomsClass

// @f4 0x142b07b70  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:117
extern unsigned char hkpBallAndSocketConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpBallAndSocketConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBallAndSocketConstraintDataClass()
{
    hkClass_ctor(hkpBallAndSocketConstraintDataClass, "hkpBallAndSocketConstraintData", hkpConstraintDataClass, 112, 0, 0, 0, 0, hkpBallAndSocketConstraintDataClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b07be0  Havok/physics/constraint/classes/reflections/hkpBallAndSocketConstraintDataReflection.cpp:159
namespace ns_init_hkpBallAndSocketConstraintDataTypeInfo {
extern hkTypeInfo hkpBallAndSocketConstraintDataTypeInfo;
const void* getVtablehkpBallAndSocketConstraintData();
void finishLoadedObjecthkpBallAndSocketConstraintData(void* object, int finishing);
void cleanupLoadedObjecthkpBallAndSocketConstraintData(void* object);

// src: string ("hkpBallAndSocketConstraintData" type info registration)
void InitTypeInfo_hkpBallAndSocketConstraintData()
{
    const void* vtable = getVtablehkpBallAndSocketConstraintData();
    hkpBallAndSocketConstraintDataTypeInfo.typeName = "hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo.scopedName = "!hkpBallAndSocketConstraintData";
    hkpBallAndSocketConstraintDataTypeInfo.finishLoadedObject = finishLoadedObjecthkpBallAndSocketConstraintData;
    hkpBallAndSocketConstraintDataTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkpBallAndSocketConstraintData;
    hkpBallAndSocketConstraintDataTypeInfo.vtable = vtable;
    hkpBallAndSocketConstraintDataTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkpBallAndSocketConstraintDataTypeInfo
