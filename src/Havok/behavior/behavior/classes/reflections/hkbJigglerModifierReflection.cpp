// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de49e0  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:134
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbJigglerModifier(void* apThis)
{
	if (apThis)
		hkbJigglerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de4a00  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:140
namespace ns_cleanupLoadedObjecthkbJigglerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbJigglerModifier;

struct hkbJigglerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbJigglerModifier(hkbJigglerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbJigglerModifier

// @f4 0x141de4a10  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:144
namespace ns_getVtablehkbJigglerModifier {
// src: REASONED - constructs an hkbJigglerModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.


class hkbJigglerModifier
{
public:
    hkbJigglerModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *getVtablehkbJigglerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbJigglerModifier u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbJigglerModifier

// @f4 0x142afd240  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:82
extern uint64_t hkbJigglerModifierJiggleCoordinatesEnum;
extern uint64_t hkbJigglerModifier_Members_1_m_enum;

void init_hkbJigglerModifier_Members()
{
    hkbJigglerModifier_Members_1_m_enum = hkbJigglerModifierJiggleCoordinatesEnum;
}

// @f4 0x142afd250  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:124
extern unsigned char hkbJigglerModifier_Default[];
extern unsigned char hkbJigglerModifierEnums[];
extern unsigned char hkbJigglerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbJigglerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerModifierClass()
{
    hkClass_ctor(hkbJigglerModifierClass, "hkbJigglerModifier", hkbModifierClass, 152, 0, 0, hkbJigglerModifierEnums, 1, hkbJigglerModifier_Members, 6, hkbJigglerModifier_Default, 0, 0, 1);
}

// @f4 0x142afd2d0  Havok/behavior/behavior/classes/reflections/hkbJigglerModifierReflection.cpp:166
extern const char* hkbJigglerModifierTypeInfo;
extern const char* hkbJigglerModifierTypeInfo_m_scopedName;
extern void* hkbJigglerModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbJigglerModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbJigglerModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerModifierTypeInfo_m_size;
void* getVtablehkbJigglerModifier();
void finishLoadedObjecthkbJigglerModifier(void* apObject);
void cleanupLoadedObjecthkbJigglerModifier(void* apObject);

void init_hkbJigglerModifierTypeInfo()
{
	void* pType = getVtablehkbJigglerModifier();
	hkbJigglerModifierTypeInfo = "hkbJigglerModifier";
	hkbJigglerModifierTypeInfo_m_scopedName = "!hkbJigglerModifier";
	hkbJigglerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerModifier;
	hkbJigglerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerModifier;
	hkbJigglerModifierTypeInfo_m_vtable = pType;
	hkbJigglerModifierTypeInfo_m_size = 0x98;
}
