// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de43c0  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection.cpp:115
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGetWorldFromModelModifier(void* apThis)
{
	if (apThis)
		hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de43e0  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection.cpp:121
namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGetWorldFromModelModifier;

struct hkbGetWorldFromModelModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifier(hkbGetWorldFromModelModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifier

// @f4 0x141de43f0  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection.cpp:125
namespace ns_getVtablehkbGetWorldFromModelModifier {
// src: PC_PDB_2019 0x141de43f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag;
};

struct hkbGetWorldFromModelModifier
{
    hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    void* vfptr;
    int   unk08[0x1c];
};

void* getVtablehkbGetWorldFromModelModifier()
{
    hkbGetWorldFromModelModifier u(hkFinishLoadedObjectFlag(0));
    return u.vfptr;
}
}   // namespace ns_getVtablehkbGetWorldFromModelModifier

// @f4 0x142afcc70  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection.cpp:105
extern unsigned char hkbGetWorldFromModelModifierClass_Members[];
extern unsigned char hkbGetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbGetWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbGetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierClass, "hkbGetWorldFromModelModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbGetWorldFromModelModifierClass_Members, 2, hkbGetWorldFromModelModifier_Default, 0, 0, 0);
}

// @f4 0x142afcce0  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection.cpp:147
extern const void* hkbGetWorldFromModelModifierTypeInfo;
extern const void* hkbGetWorldFromModelModifierTypeInfo_m_scopedName;
extern void (*hkbGetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGetWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGetWorldFromModelModifierTypeInfo_m_size;
extern char str_hkbGetWorldFromModelModifier[];
extern char str_hkbGetWorldFromModelModifier_2[];
void* getVtablehkbGetWorldFromModelModifier();
void finishLoadedObjecthkbGetWorldFromModelModifier();
void cleanupLoadedObjecthkbGetWorldFromModelModifier();

void init_hkbGetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbGetWorldFromModelModifier();
	hkbGetWorldFromModelModifierTypeInfo = str_hkbGetWorldFromModelModifier;
	hkbGetWorldFromModelModifierTypeInfo_m_scopedName = str_hkbGetWorldFromModelModifier_2;
	hkbGetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetWorldFromModelModifier;
	hkbGetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetWorldFromModelModifier;
	hkbGetWorldFromModelModifierTypeInfo_m_vtable = pResult;
	hkbGetWorldFromModelModifierTypeInfo_m_size = 0x80;
}
