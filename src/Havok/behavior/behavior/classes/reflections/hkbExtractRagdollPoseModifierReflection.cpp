// Functions of Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3520  Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection.cpp:148
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apThis)
{
	if (apThis)
		hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de3540  Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection.cpp:154
namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbExtractRagdollPoseModifier;

struct hkbExtractRagdollPoseModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtractRagdollPoseModifier(hkbExtractRagdollPoseModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier

// @f4 0x141de3550  Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection.cpp:158
namespace ns_getVtablehkbExtractRagdollPoseModifier {
// src: REASONED 0x141de3550

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbExtractRagdollPoseModifier
{
public:
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthkbExtractRagdollPoseModifierName()
{
    hkbExtractRagdollPoseModifier u(hkFinishLoadedObjectFlag(false));
    return u.m_name;
}
}   // namespace ns_getVtablehkbExtractRagdollPoseModifier

// @f4 0x142afc170  Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection.cpp:138
extern unsigned char hkbExtractRagdollPoseModifierClass_Members[];
extern unsigned char hkbExtractRagdollPoseModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbExtractRagdollPoseModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbExtractRagdollPoseModifierClass()
{
    hkClass_ctor(hkbExtractRagdollPoseModifierClass, "hkbExtractRagdollPoseModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbExtractRagdollPoseModifierClass_Members, 4, hkbExtractRagdollPoseModifier_Default, 0, 0, 1);
}

// @f4 0x142afc1e0  Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection.cpp:180
extern const char* hkbExtractRagdollPoseModifierTypeInfo;
extern const char* hkbExtractRagdollPoseModifierTypeInfo_m_scopedName;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbExtractRagdollPoseModifierTypeInfo_m_size;
void* getVtablehkbExtractRagdollPoseModifier();
void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);
void cleanupLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);

void init_hkbExtractRagdollPoseModifierTypeInfo()
{
	void* pType = getVtablehkbExtractRagdollPoseModifier();
	hkbExtractRagdollPoseModifierTypeInfo = "hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_scopedName = "!hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_vtable = pType;
	hkbExtractRagdollPoseModifierTypeInfo_m_size = 0x60;
}
