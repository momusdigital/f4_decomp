// Functions of Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0e80  Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection.cpp:146
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSComputeAddBoneAnimModifier(void* apThis)
{
	if (apThis)
		BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df0ea0  Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection.cpp:152
namespace ns_cleanupLoadedObjectBSComputeAddBoneAnimModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSComputeAddBoneAnimModifier;

struct BSComputeAddBoneAnimModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSComputeAddBoneAnimModifier(BSComputeAddBoneAnimModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSComputeAddBoneAnimModifier

// @f4 0x141df0eb0  Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection.cpp:156
namespace ns_getVtableBSComputeAddBoneAnimModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSComputeAddBoneAnimModifier()
{
    Result u;
    BSComputeAddBoneAnimModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSComputeAddBoneAnimModifier

// @f4 0x142b06820  Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection.cpp:136
extern unsigned char BSComputeAddBoneAnimModifier_Members[];
extern unsigned char BSComputeAddBoneAnimModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSComputeAddBoneAnimModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSComputeAddBoneAnimModifierClass()
{
    hkClass_ctor(BSComputeAddBoneAnimModifierClass, "BSComputeAddBoneAnimModifier", hkbModifierClass, 160, 0, 0, 0, 0, BSComputeAddBoneAnimModifier_Members, 5, BSComputeAddBoneAnimModifier_Default, 0, 0, 1);
}

// @f4 0x142b06890  Havok/behavior/custom/classes/reflections/BSComputeAddBoneAnimModifierReflection.cpp:178
extern const void* BSComputeAddBoneAnimModifierTypeInfo;
extern const void* BSComputeAddBoneAnimModifierTypeInfo_m_scopedName;
extern void (*BSComputeAddBoneAnimModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSComputeAddBoneAnimModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSComputeAddBoneAnimModifierTypeInfo_m_vtable;
extern unsigned __int64 BSComputeAddBoneAnimModifierTypeInfo_m_size;
extern char str_BSComputeAddBoneAnimModifier[];
extern char str_BSComputeAddBoneAnimModifier_2[];
void* getVtableBSComputeAddBoneAnimModifier();
void finishLoadedObjectBSComputeAddBoneAnimModifier();
void cleanupLoadedObjectBSComputeAddBoneAnimModifier();

void init_BSComputeAddBoneAnimModifierTypeInfo()
{
	void* pResult = getVtableBSComputeAddBoneAnimModifier();
	BSComputeAddBoneAnimModifierTypeInfo = str_BSComputeAddBoneAnimModifier;
	BSComputeAddBoneAnimModifierTypeInfo_m_scopedName = str_BSComputeAddBoneAnimModifier_2;
	BSComputeAddBoneAnimModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSComputeAddBoneAnimModifier;
	BSComputeAddBoneAnimModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSComputeAddBoneAnimModifier;
	BSComputeAddBoneAnimModifierTypeInfo_m_vtable = pResult;
	BSComputeAddBoneAnimModifierTypeInfo_m_size = 0xa0;
}
