// Functions of Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df1e00  Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection.cpp:141
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSPassByTargetTriggerModifier(void* apThis)
{
	if (apThis)
		BSPassByTargetTriggerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1e20  Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection.cpp:147
namespace ns_cleanupLoadedObjectBSPassByTargetTriggerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSPassByTargetTriggerModifier;

struct BSPassByTargetTriggerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSPassByTargetTriggerModifier(BSPassByTargetTriggerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSPassByTargetTriggerModifier

// @f4 0x141df1e30  Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection.cpp:151
namespace ns_getVtableBSPassByTargetTriggerModifier {
// src: PC_PDB_2019 0x141df1e30


class BSPassByTargetTriggerModifier
{
public:
    BSPassByTargetTriggerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSPassByTargetTriggerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSPassByTargetTriggerModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSPassByTargetTriggerModifier

// @f4 0x142b08000  Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection.cpp:131
extern unsigned char BSPassByTargetTriggerModifier_Default[];
extern unsigned char BSPassByTargetTriggerModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSPassByTargetTriggerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSPassByTargetTriggerModifierClass()
{
    hkClass_ctor(BSPassByTargetTriggerModifierClass, "BSPassByTargetTriggerModifier", hkbModifierClass, 176, 0, 0, 0, 0, BSPassByTargetTriggerModifierClass_Members, 5, BSPassByTargetTriggerModifier_Default, 0, 0, 1);
}

// @f4 0x142b08070  Havok/behavior/custom/classes/reflections/BSPassByTargetTriggerModifierReflection.cpp:173
extern const void* BSPassByTargetTriggerModifierTypeInfo;
extern const void* BSPassByTargetTriggerModifierTypeInfo_m_scopedName;
extern void (*BSPassByTargetTriggerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSPassByTargetTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSPassByTargetTriggerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSPassByTargetTriggerModifierTypeInfo_m_size;
extern char str_BSPassByTargetTriggerModifier[];
extern char str_BSPassByTargetTriggerModifier_2[];
void* getVtableBSPassByTargetTriggerModifier();
void finishLoadedObjectBSPassByTargetTriggerModifier();
void cleanupLoadedObjectBSPassByTargetTriggerModifier();

void init_BSPassByTargetTriggerModifierTypeInfo()
{
	void* pResult = getVtableBSPassByTargetTriggerModifier();
	BSPassByTargetTriggerModifierTypeInfo = str_BSPassByTargetTriggerModifier;
	BSPassByTargetTriggerModifierTypeInfo_m_scopedName = str_BSPassByTargetTriggerModifier_2;
	BSPassByTargetTriggerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSPassByTargetTriggerModifier;
	BSPassByTargetTriggerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSPassByTargetTriggerModifier;
	BSPassByTargetTriggerModifierTypeInfo_m_vtable = pResult;
	BSPassByTargetTriggerModifierTypeInfo_m_size = 0xb0;
}
