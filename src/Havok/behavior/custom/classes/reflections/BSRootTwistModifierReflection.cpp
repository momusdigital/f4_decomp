// Functions of Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df29b0  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:129
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRootTwistModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRootTwistModifier(void* apThis)
{
	if (apThis)
		BSRootTwistModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df29d0  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:135
namespace ns_cleanupLoadedObjectBSRootTwistModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSRootTwistModifier;

struct BSRootTwistModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRootTwistModifier(BSRootTwistModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRootTwistModifier

// @f4 0x141df29e0  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:139
namespace ns_getVtableBSRootTwistModifier {
// src: PC_PDB_2019 0x141df29e0


class BSRootTwistModifier
{
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtableBSRootTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRootTwistModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSRootTwistModifier

// @f4 0x142b08b70  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:80
extern uint64_t BSRootTwistModifierSetTwistMethodEnum;
extern uint64_t BSRootTwistModifier_Members_1_m_enum;

// src: REASONED; Copies the static scalar value.
void init_BSRootTwistModifier_Members() {
    BSRootTwistModifier_Members_1_m_enum = BSRootTwistModifierSetTwistMethodEnum;
}

// @f4 0x142b08b80  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:119
extern const char BSRootTwistModifierEnums[];
extern unsigned char BSRootTwistModifier_Default[];
extern unsigned char BSRootTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRootTwistModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSRootTwistModifierClass()
{
    hkClass_ctor(BSRootTwistModifierClass, "BSRootTwistModifier", hkbModifierClass, 144, 0, 0, BSRootTwistModifierEnums, 1, BSRootTwistModifier_Members, 3, BSRootTwistModifier_Default, 0, 0, 1);
}

// @f4 0x142b08c00  Havok/behavior/custom/classes/reflections/BSRootTwistModifierReflection.cpp:161
extern const void* BSRootTwistModifierTypeInfo;
extern const void* BSRootTwistModifierTypeInfo_m_scopedName;
extern void (*BSRootTwistModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSRootTwistModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSRootTwistModifierTypeInfo_m_vtable;
extern unsigned __int64 BSRootTwistModifierTypeInfo_m_size;
extern char str_BSRootTwistModifier[];
extern char str_BSRootTwistModifier_2[];
void* getVtableBSRootTwistModifier();
void finishLoadedObjectBSRootTwistModifier();
void cleanupLoadedObjectBSRootTwistModifier();

void init_BSRootTwistModifierTypeInfo()
{
	void* pResult = getVtableBSRootTwistModifier();
	BSRootTwistModifierTypeInfo = str_BSRootTwistModifier;
	BSRootTwistModifierTypeInfo_m_scopedName = str_BSRootTwistModifier_2;
	BSRootTwistModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSRootTwistModifier;
	BSRootTwistModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSRootTwistModifier;
	BSRootTwistModifierTypeInfo_m_vtable = pResult;
	BSRootTwistModifierTypeInfo_m_size = 0x90;
}
