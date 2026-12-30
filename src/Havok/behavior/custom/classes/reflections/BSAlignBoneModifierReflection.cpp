// Functions of Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df02a0  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:260
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSAlignBoneModifier(void* apThis)
{
	if (apThis)
		BSAlignBoneModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df02c0  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:266
namespace ns_cleanupLoadedObjectBSAlignBoneModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSAlignBoneModifier;

struct BSAlignBoneModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSAlignBoneModifier(BSAlignBoneModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSAlignBoneModifier

// @f4 0x141df02d0  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:270
namespace ns_getVtableBSAlignBoneModifier {
// src: REASONED - constructs a BSAlignBoneModifier on the stack (zeroed align mode) and returns the
// pointer-sized field at its start.

struct AlignMode
{
    unsigned char m_mode;   // 0x00
};

class BSAlignBoneModifier
{
public:
    BSAlignBoneModifier(AlignMode mode);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtableBSAlignBoneModifier()
{
    AlignMode mode = { 0 };
    BSAlignBoneModifier u(mode);
    return u.m_first;
}
}   // namespace ns_getVtableBSAlignBoneModifier

// @f4 0x142b05e10  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:193
extern void* BSAlignBoneModifierCONTEXTEnum;
extern void* BSAlignBoneModifier_Members_0_m_enum;

void* init_BSAlignBoneModifier_Members()
{
    BSAlignBoneModifier_Members_0_m_enum = BSAlignBoneModifierCONTEXTEnum;
    return BSAlignBoneModifierCONTEXTEnum;
}

// @f4 0x142b05e20  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:250
extern unsigned char BSAlignBoneModifierEnums[];
extern unsigned char BSAlignBoneModifier_Default[];
extern unsigned char BSAlignBoneModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSAlignBoneModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSAlignBoneModifierClass()
{
    hkClass_ctor(BSAlignBoneModifierClass, "BSAlignBoneModifier", hkbModifierClass, 224, 0, 0, BSAlignBoneModifierEnums, 1, BSAlignBoneModifier_Members, 14, BSAlignBoneModifier_Default, 0, 0, 1);
}

// @f4 0x142b05ea0  Havok/behavior/custom/classes/reflections/BSAlignBoneModifierReflection.cpp:292
extern const void* BSAlignBoneModifierTypeInfo;
extern const void* BSAlignBoneModifierTypeInfo_m_scopedName;
extern void (*BSAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSAlignBoneModifierTypeInfo_m_vtable;
extern unsigned __int64 BSAlignBoneModifierTypeInfo_m_size;
extern char str_BSAlignBoneModifier[];
extern char str_BSAlignBoneModifier_2[];
void* getVtableBSAlignBoneModifier();
void finishLoadedObjectBSAlignBoneModifier();
void cleanupLoadedObjectBSAlignBoneModifier();

void init_BSAlignBoneModifierTypeInfo()
{
	void* pResult = getVtableBSAlignBoneModifier();
	BSAlignBoneModifierTypeInfo = str_BSAlignBoneModifier;
	BSAlignBoneModifierTypeInfo_m_scopedName = str_BSAlignBoneModifier_2;
	BSAlignBoneModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSAlignBoneModifier;
	BSAlignBoneModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSAlignBoneModifier;
	BSAlignBoneModifierTypeInfo_m_vtable = pResult;
	BSAlignBoneModifierTypeInfo_m_size = 0xe0;
}
