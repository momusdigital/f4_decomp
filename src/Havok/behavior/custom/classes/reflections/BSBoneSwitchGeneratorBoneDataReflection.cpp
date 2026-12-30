// Functions of Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0da0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection.cpp:78
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSBoneSwitchGeneratorBoneData_ctor(void* apThis);

void finishLoadedObjectBSBoneSwitchGeneratorBoneData(void* apThis)
{
	if (apThis)
		BSBoneSwitchGeneratorBoneData_ctor(apThis);
}

// @f4 0x141df0dc0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection.cpp:84
namespace ns_cleanupLoadedObjectBSBoneSwitchGeneratorBoneData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSBoneSwitchGeneratorBoneData;

struct BSBoneSwitchGeneratorBoneData
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSBoneSwitchGeneratorBoneData(BSBoneSwitchGeneratorBoneData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSBoneSwitchGeneratorBoneData

// @f4 0x141df0dd0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection.cpp:88
namespace ns_getVtableBSBoneSwitchGeneratorBoneData {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void BSBoneSwitchGeneratorBoneData_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBoneSwitchGeneratorBoneData()
{
    Result u;
    BSBoneSwitchGeneratorBoneData_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSBoneSwitchGeneratorBoneData

// @f4 0x142b06680  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection.cpp:68
extern unsigned char BSBoneSwitchGeneratorBoneDataClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char BSBoneSwitchGeneratorBoneDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSBoneSwitchGeneratorBoneDataClass()
{
    hkClass_ctor(BSBoneSwitchGeneratorBoneDataClass, "BSBoneSwitchGeneratorBoneData", hkbBindableClass, 64, 0, 0, 0, 0, BSBoneSwitchGeneratorBoneDataClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b066f0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorBoneDataReflection.cpp:110
extern const char* BSBoneSwitchGeneratorBoneDataTypeInfo;
extern const char* BSBoneSwitchGeneratorBoneDataTypeInfo_m_scopedName;
extern void* BSBoneSwitchGeneratorBoneDataTypeInfo_m_finishLoadedObjectFunction;
extern void* BSBoneSwitchGeneratorBoneDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSBoneSwitchGeneratorBoneDataTypeInfo_m_vtable;
extern unsigned __int64 BSBoneSwitchGeneratorBoneDataTypeInfo_m_size;
void* getVtableBSBoneSwitchGeneratorBoneData();
void finishLoadedObjectBSBoneSwitchGeneratorBoneData(void* apObject);
void cleanupLoadedObjectBSBoneSwitchGeneratorBoneData(void* apObject);

void init_BSBoneSwitchGeneratorBoneDataTypeInfo()
{
	void* pType = getVtableBSBoneSwitchGeneratorBoneData();
	BSBoneSwitchGeneratorBoneDataTypeInfo = "BSBoneSwitchGeneratorBoneData";
	BSBoneSwitchGeneratorBoneDataTypeInfo_m_scopedName = "!BSBoneSwitchGeneratorBoneData";
	BSBoneSwitchGeneratorBoneDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSBoneSwitchGeneratorBoneData;
	BSBoneSwitchGeneratorBoneDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSBoneSwitchGeneratorBoneData;
	BSBoneSwitchGeneratorBoneDataTypeInfo_m_vtable = pType;
	BSBoneSwitchGeneratorBoneDataTypeInfo_m_size = 0x40;
}
