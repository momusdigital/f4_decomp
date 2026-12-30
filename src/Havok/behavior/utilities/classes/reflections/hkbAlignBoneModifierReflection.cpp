// Functions of Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141dedbd0  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:113
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbAlignBoneModifier(void* apThis)
{
	if (apThis)
		hkbAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141dedbf0  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:119
namespace ns_cleanupLoadedObjecthkbAlignBoneModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbAlignBoneModifier;

struct hkbAlignBoneModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAlignBoneModifier(hkbAlignBoneModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAlignBoneModifier

// @f4 0x141dedc00  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:123
namespace ns_getVtablehkbAlignBoneModifier {
// src: PC_PDB_2019 0x141dedc00


class hkbAlignBoneModifier
{
public:
    hkbAlignBoneModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtablehkbAlignBoneModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAlignBoneModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbAlignBoneModifier

// @f4 0x142b03ab0  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:76
extern uint64_t hkbAlignBoneModifierAlignModeABAMEnum;
extern uint64_t hkbAlignBoneModifier_Members_0_m_enum;
extern uint64_t hkbAlignBoneModifierAlignTargetModeEnum;
extern uint64_t hkbAlignBoneModifier_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbAlignBoneModifier_Members() {
    hkbAlignBoneModifier_Members_0_m_enum = hkbAlignBoneModifierAlignModeABAMEnum;
    hkbAlignBoneModifier_Members_1_m_enum = hkbAlignBoneModifierAlignTargetModeEnum;
}

// @f4 0x142b03ad0  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:103
extern unsigned char hkbAlignBoneModifierEnums[];
extern unsigned char hkbAlignBoneModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAlignBoneModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAlignBoneModifierClass()
{
    hkClass_ctor(hkbAlignBoneModifierClass, "hkbAlignBoneModifier", hkbModifierClass, 176, 0, 0, hkbAlignBoneModifierEnums, 2, hkbAlignBoneModifier_Members, 11, 0, 0, 0, 0);
}

// @f4 0x142b03b40  Havok/behavior/utilities/classes/reflections/hkbAlignBoneModifierReflection.cpp:145
extern const void* hkbAlignBoneModifierTypeInfo;
extern const void* hkbAlignBoneModifierTypeInfo_m_scopedName;
extern void (*hkbAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbAlignBoneModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAlignBoneModifierTypeInfo_m_size;
extern char str_hkbAlignBoneModifier[];
extern char str_hkbAlignBoneModifier_2[];
void* getVtablehkbAlignBoneModifier();
void finishLoadedObjecthkbAlignBoneModifier();
void cleanupLoadedObjecthkbAlignBoneModifier();

void init_hkbAlignBoneModifierTypeInfo()
{
	void* pResult = getVtablehkbAlignBoneModifier();
	hkbAlignBoneModifierTypeInfo = str_hkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_scopedName = str_hkbAlignBoneModifier_2;
	hkbAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAlignBoneModifier;
	hkbAlignBoneModifierTypeInfo_m_vtable = pResult;
	hkbAlignBoneModifierTypeInfo_m_size = 0xb0;
}
