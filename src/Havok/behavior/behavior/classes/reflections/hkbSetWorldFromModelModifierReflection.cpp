// Functions of Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de70f0  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:130
extern unsigned char hkbSetWorldFromModelModifierClass[];

void* hkbSetWorldFromModelModifier_staticClass()
{
    return hkbSetWorldFromModelModifierClass;
}

// @f4 0x141de7120  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:143
namespace ns_cleanupLoadedObjecthkbSetWorldFromModelModifier {
struct hkbSetWorldFromModelModifier;

struct hkbSetWorldFromModelModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetWorldFromModelModifier(hkbSetWorldFromModelModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetWorldFromModelModifier

// @f4 0x141de7130  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:147
namespace ns_getVtablehkbSetWorldFromModelModifier {
// src: PC_PDB_2019 0x141de7130
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbSetWorldFromModelModifier
{
public:
	hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbSetWorldFromModelModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbSetWorldFromModelModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbSetWorldFromModelModifier

// @f4 0x142aff330  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:127
extern unsigned char hkbSetWorldFromModelModifierClass_Members[];
extern unsigned char hkbSetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbSetWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbSetWorldFromModelModifierClass, "hkbSetWorldFromModelModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbSetWorldFromModelModifierClass_Members, 4, hkbSetWorldFromModelModifier_Default, 0, 0, 0);
}

// @f4 0x142aff3a0  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:169
extern const void* hkbSetWorldFromModelModifierTypeInfo;
extern const void* hkbSetWorldFromModelModifierTypeInfo_m_scopedName;
extern void (*hkbSetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbSetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbSetWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbSetWorldFromModelModifierTypeInfo_m_size;
extern char str_hkbSetWorldFromModelModifier[];
extern char str_hkbSetWorldFromModelModifier_2[];
void* getVtablehkbSetWorldFromModelModifier();
void finishLoadedObjecthkbSetWorldFromModelModifier();
void cleanupLoadedObjecthkbSetWorldFromModelModifier();

void init_hkbSetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbSetWorldFromModelModifier();
	hkbSetWorldFromModelModifierTypeInfo = str_hkbSetWorldFromModelModifier;
	hkbSetWorldFromModelModifierTypeInfo_m_scopedName = str_hkbSetWorldFromModelModifier_2;
	hkbSetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetWorldFromModelModifier;
	hkbSetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetWorldFromModelModifier;
	hkbSetWorldFromModelModifierTypeInfo_m_vtable = pResult;
	hkbSetWorldFromModelModifierTypeInfo_m_size = 0x90;
}
