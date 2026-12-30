// Functions of Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df13a0  Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection.cpp:99
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSGetTimeStepModifier(void* apThis)
{
	if (apThis)
		BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df13c0  Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection.cpp:105
namespace ns_cleanupLoadedObjectBSGetTimeStepModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSGetTimeStepModifier;

struct BSGetTimeStepModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSGetTimeStepModifier(BSGetTimeStepModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSGetTimeStepModifier

// @f4 0x141df13d0  Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection.cpp:109
namespace ns_getVtableBSGetTimeStepModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSGetTimeStepModifier()
{
    Result u;
    BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSGetTimeStepModifier

// @f4 0x142b071d0  Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection.cpp:89
extern unsigned char BSGetTimeStepModifierClass_Members[];
extern unsigned char BSGetTimeStepModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSGetTimeStepModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSGetTimeStepModifierClass()
{
    hkClass_ctor(BSGetTimeStepModifierClass, "BSGetTimeStepModifier", hkbModifierClass, 96, 0, 0, 0, 0, BSGetTimeStepModifierClass_Members, 1, BSGetTimeStepModifier_Default, 0, 0, 0);
}

// @f4 0x142b07240  Havok/behavior/custom/classes/reflections/BSGetTimeStepModifierReflection.cpp:131
extern const char* BSGetTimeStepModifierTypeInfo;
extern const char* BSGetTimeStepModifierTypeInfo_m_scopedName;
extern void* BSGetTimeStepModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSGetTimeStepModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSGetTimeStepModifierTypeInfo_m_vtable;
extern unsigned __int64 BSGetTimeStepModifierTypeInfo_m_size;
void* getVtableBSGetTimeStepModifier();
void finishLoadedObjectBSGetTimeStepModifier(void* apObject);
void cleanupLoadedObjectBSGetTimeStepModifier(void* apObject);

void init_BSGetTimeStepModifierTypeInfo()
{
	void* pType = getVtableBSGetTimeStepModifier();
	BSGetTimeStepModifierTypeInfo = "BSGetTimeStepModifier";
	BSGetTimeStepModifierTypeInfo_m_scopedName = "!BSGetTimeStepModifier";
	BSGetTimeStepModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSGetTimeStepModifier;
	BSGetTimeStepModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSGetTimeStepModifier;
	BSGetTimeStepModifierTypeInfo_m_vtable = pType;
	BSGetTimeStepModifierTypeInfo_m_size = 0x60;
}
