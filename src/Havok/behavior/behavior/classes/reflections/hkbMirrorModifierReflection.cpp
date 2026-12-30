// Functions of Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de56d0  Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection.cpp:97
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMirrorModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbMirrorModifier(void* apThis)
{
	if (apThis)
		hkbMirrorModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de56f0  Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection.cpp:103
namespace ns_cleanupLoadedObjecthkbMirrorModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbMirrorModifier;

struct hkbMirrorModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirrorModifier(hkbMirrorModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMirrorModifier

// @f4 0x141de5700  Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection.cpp:107
namespace ns_getVtablehkbMirrorModifier {
// src: REASONED - constructs an hkbMirrorModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.


class hkbMirrorModifier
{
public:
    hkbMirrorModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbMirrorModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMirrorModifier u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbMirrorModifier

// @f4 0x142afdd40  Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection.cpp:87
extern unsigned char hkbMirrorModifierClass_Members[];
extern unsigned char hkbMirrorModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMirrorModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMirrorModifierClass()
{
    hkClass_ctor(hkbMirrorModifierClass, "hkbMirrorModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbMirrorModifierClass_Members, 1, hkbMirrorModifier_Default, 0, 0, 0);
}

// @f4 0x142afddb0  Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection.cpp:129
extern const char* hkbMirrorModifierTypeInfo;
extern const char* hkbMirrorModifierTypeInfo_m_scopedName;
extern void* hkbMirrorModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMirrorModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMirrorModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbMirrorModifierTypeInfo_m_size;
void* getVtablehkbMirrorModifier();
void finishLoadedObjecthkbMirrorModifier(void* apObject);
void cleanupLoadedObjecthkbMirrorModifier(void* apObject);

void init_hkbMirrorModifierTypeInfo()
{
	void* pType = getVtablehkbMirrorModifier();
	hkbMirrorModifierTypeInfo = "hkbMirrorModifier";
	hkbMirrorModifierTypeInfo_m_scopedName = "!hkbMirrorModifier";
	hkbMirrorModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMirrorModifier;
	hkbMirrorModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMirrorModifier;
	hkbMirrorModifierTypeInfo_m_vtable = pType;
	hkbMirrorModifierTypeInfo_m_size = 0x60;
}
