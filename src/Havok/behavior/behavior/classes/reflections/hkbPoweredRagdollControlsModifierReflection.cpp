// Functions of Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de5ce0  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:150
extern unsigned char hkbPoweredRagdollControlsModifierClass[];

void* hkbPoweredRagdollControlsModifier_staticClass()
{
    return hkbPoweredRagdollControlsModifierClass;
}

// @f4 0x141de5cf0  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:157
void hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbPoweredRagdollControlsModifier(void* object)
{
    if (object != 0)
        hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de5d10  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:163
namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlsModifier {
struct hkbPoweredRagdollControlsModifier;

struct hkbPoweredRagdollControlsModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbPoweredRagdollControlsModifier(hkbPoweredRagdollControlsModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlsModifier

// @f4 0x141de5d20  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:167
namespace ns_getVtablehkbPoweredRagdollControlsModifier {

struct hkbPoweredRagdollControlsModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;

    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de5d20
void* getVtablehkbPoweredRagdollControlsModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoweredRagdollControlsModifier u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbPoweredRagdollControlsModifier

// @f4 0x142afe4b0  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:147
extern unsigned char hkbPoweredRagdollControlsModifier_Default[];
extern unsigned char hkbPoweredRagdollControlsModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbPoweredRagdollControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlsModifierClass()
{
    hkClass_ctor(hkbPoweredRagdollControlsModifierClass, "hkbPoweredRagdollControlsModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbPoweredRagdollControlsModifierClass_Members, 5, hkbPoweredRagdollControlsModifier_Default, 0, 0, 6);
}

// @f4 0x142afe520  Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection.cpp:189
extern const void* hkbPoweredRagdollControlsModifierTypeInfo;
extern const void* hkbPoweredRagdollControlsModifierTypeInfo_m_scopedName;
extern void (*hkbPoweredRagdollControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoweredRagdollControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoweredRagdollControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbPoweredRagdollControlsModifierTypeInfo_m_size;
extern char str_hkbPoweredRagdollControlsModifier[];
extern char str_hkbPoweredRagdollControlsModifier_2[];
void* getVtablehkbPoweredRagdollControlsModifier();
void finishLoadedObjecthkbPoweredRagdollControlsModifier();
void cleanupLoadedObjecthkbPoweredRagdollControlsModifier();

void init_hkbPoweredRagdollControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbPoweredRagdollControlsModifier();
	hkbPoweredRagdollControlsModifierTypeInfo = str_hkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_scopedName = str_hkbPoweredRagdollControlsModifier_2;
	hkbPoweredRagdollControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_vtable = pResult;
	hkbPoweredRagdollControlsModifierTypeInfo_m_size = 0xa0;
}
