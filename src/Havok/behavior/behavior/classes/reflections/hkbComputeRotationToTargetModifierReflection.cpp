// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1510  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection.cpp:179
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeRotationToTargetModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbComputeRotationToTargetModifier(void* apThis)
{
	if (apThis)
		hkbComputeRotationToTargetModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de1530  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection.cpp:185
namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbComputeRotationToTargetModifier;

struct hkbComputeRotationToTargetModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifier(hkbComputeRotationToTargetModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifier

// @f4 0x142afae40  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection.cpp:169
extern unsigned char hkbComputeRotationToTargetModifierClass_Members[];
extern unsigned char hkbComputeRotationToTargetModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeRotationToTargetModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierClass, "hkbComputeRotationToTargetModifier", hkbModifierClass, 208, 0, 0, 0, 0, hkbComputeRotationToTargetModifierClass_Members, 7, hkbComputeRotationToTargetModifier_Default, 0, 0, 0);
}

// @f4 0x142afaeb0  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection.cpp:211
extern const void* hkbComputeRotationToTargetModifierTypeInfo;
extern const void* hkbComputeRotationToTargetModifierTypeInfo_m_scopedName;
extern void (*hkbComputeRotationToTargetModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbComputeRotationToTargetModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbComputeRotationToTargetModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeRotationToTargetModifierTypeInfo_m_size;
extern char str_hkbComputeRotationToTargetModifier[];
extern char str_hkbComputeRotationToTargetModifier_2[];
void* getVtablehkbComputeRotationToTargetModifier();
void finishLoadedObjecthkbComputeRotationToTargetModifier();
void cleanupLoadedObjecthkbComputeRotationToTargetModifier();

void init_hkbComputeRotationToTargetModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeRotationToTargetModifier();
	hkbComputeRotationToTargetModifierTypeInfo = str_hkbComputeRotationToTargetModifier;
	hkbComputeRotationToTargetModifierTypeInfo_m_scopedName = str_hkbComputeRotationToTargetModifier_2;
	hkbComputeRotationToTargetModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeRotationToTargetModifier;
	hkbComputeRotationToTargetModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeRotationToTargetModifier;
	hkbComputeRotationToTargetModifierTypeInfo_m_vtable = pResult;
	hkbComputeRotationToTargetModifierTypeInfo_m_size = 0xd0;
}
