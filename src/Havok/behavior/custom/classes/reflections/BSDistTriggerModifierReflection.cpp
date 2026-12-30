// Functions of Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1170  Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection.cpp:141
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDistTriggerModifier(void* apThis)
{
	if (apThis)
		BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1190  Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection.cpp:147
namespace ns_cleanupLoadedObjectBSDistTriggerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSDistTriggerModifier;

struct BSDistTriggerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSDistTriggerModifier(BSDistTriggerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSDistTriggerModifier

// @f4 0x141df11a0  Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection.cpp:151
namespace ns_getVtableBSDistTriggerModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDistTriggerModifier()
{
    Result u;
    BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSDistTriggerModifier

// @f4 0x142b06dc0  Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection.cpp:131
extern unsigned char BSDistTriggerModifierClass_Members[];
extern unsigned char BSDistTriggerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSDistTriggerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSDistTriggerModifierClass()
{
    hkClass_ctor(BSDistTriggerModifierClass, "BSDistTriggerModifier", hkbModifierClass, 144, 0, 0, 0, 0, BSDistTriggerModifierClass_Members, 4, BSDistTriggerModifier_Default, 0, 0, 1);
}

// @f4 0x142b06e30  Havok/behavior/custom/classes/reflections/BSDistTriggerModifierReflection.cpp:173
extern const void* BSDistTriggerModifierTypeInfo;
extern const void* BSDistTriggerModifierTypeInfo_m_scopedName;
extern void (*BSDistTriggerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSDistTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSDistTriggerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSDistTriggerModifierTypeInfo_m_size;
extern char str_BSDistTriggerModifier[];
extern char str_BSDistTriggerModifier_2[];
void* getVtableBSDistTriggerModifier();
void finishLoadedObjectBSDistTriggerModifier();
void cleanupLoadedObjectBSDistTriggerModifier();

void init_BSDistTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSDistTriggerModifier();
	BSDistTriggerModifierTypeInfo = str_BSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_scopedName = str_BSDistTriggerModifier_2;
	BSDistTriggerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSDistTriggerModifier;
	BSDistTriggerModifierTypeInfo_m_vtable = pResult;
	BSDistTriggerModifierTypeInfo_m_size = 0x90;
}
