// Functions of Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de78a0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:110
extern unsigned char hkbTimerModifierClass[];

void* hkbTimerModifier_staticClass()
{
    return hkbTimerModifierClass;
}

// @f4 0x141de78b0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:117
void hkbTimerModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbTimerModifier(void* object)
{
    if (object != 0)
        hkbTimerModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de78d0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:123
namespace ns_cleanupLoadedObjecthkbTimerModifier {
struct hkbTimerModifier;

struct hkbTimerModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbTimerModifier(hkbTimerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTimerModifier

// @f4 0x141de78e0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:127
namespace ns_getVtablehkbTimerModifier {
// src: PC_PDB_2019 0x141de78e0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbTimerModifier
{
public:
	hkbTimerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbTimerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbTimerModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbTimerModifier

// @f4 0x142affe70  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:107
extern unsigned char hkbTimerModifier_Members[];
extern unsigned char hkbTimerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTimerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbTimerModifierClass()
{
    hkClass_ctor(hkbTimerModifierClass, "hkbTimerModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbTimerModifier_Members, 3, hkbTimerModifier_Default, 0, 0, 1);
}

// @f4 0x142affee0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierReflection.cpp:149
extern const void* hkbTimerModifierTypeInfo;
extern const void* hkbTimerModifierTypeInfo_m_scopedName;
extern void (*hkbTimerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbTimerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbTimerModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbTimerModifierTypeInfo_m_size;
extern char str_hkbTimerModifier[];
extern char str_hkbTimerModifier_2[];
void* getVtablehkbTimerModifier();
void finishLoadedObjecthkbTimerModifier();
void cleanupLoadedObjecthkbTimerModifier();

void init_hkbTimerModifierTypeInfo()
{
	void* pResult = getVtablehkbTimerModifier();
	hkbTimerModifierTypeInfo = str_hkbTimerModifier;
	hkbTimerModifierTypeInfo_m_scopedName = str_hkbTimerModifier_2;
	hkbTimerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbTimerModifier;
	hkbTimerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTimerModifier;
	hkbTimerModifierTypeInfo_m_vtable = pResult;
	hkbTimerModifierTypeInfo_m_size = 0x78;
}
