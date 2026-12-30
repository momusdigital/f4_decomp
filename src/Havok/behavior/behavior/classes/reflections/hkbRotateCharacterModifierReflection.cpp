// Functions of Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de61a0  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection.cpp:131
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbRotateCharacterModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbRotateCharacterModifier(void* apThis)
{
	if (apThis)
		hkbRotateCharacterModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de61c0  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection.cpp:137
namespace ns_cleanupLoadedObjecthkbRotateCharacterModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbRotateCharacterModifier;

struct hkbRotateCharacterModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifier(hkbRotateCharacterModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRotateCharacterModifier

// @f4 0x141de61d0  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection.cpp:141
namespace ns_getVtablehkbRotateCharacterModifier {
// src: REASONED 0x141de61d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRotateCharacterModifier
{
public:
	hkbRotateCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbRotateCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRotateCharacterModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbRotateCharacterModifier

// @f4 0x142afeb20  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection.cpp:121
extern unsigned char hkbRotateCharacterModifier_Members[];
extern unsigned char hkbRotateCharacterModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbRotateCharacterModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRotateCharacterModifierClass()
{
    hkClass_ctor(hkbRotateCharacterModifierClass, "hkbRotateCharacterModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbRotateCharacterModifier_Members, 4, hkbRotateCharacterModifier_Default, 0, 0, 1);
}

// @f4 0x142afeb90  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierReflection.cpp:163
extern const void* hkbRotateCharacterModifierTypeInfo;
extern const void* hkbRotateCharacterModifierTypeInfo_m_scopedName;
extern void (*hkbRotateCharacterModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbRotateCharacterModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbRotateCharacterModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbRotateCharacterModifierTypeInfo_m_size;
extern char str_hkbRotateCharacterModifier[];
extern char str_hkbRotateCharacterModifier_2[];
void* getVtablehkbRotateCharacterModifier();
void finishLoadedObjecthkbRotateCharacterModifier();
void cleanupLoadedObjecthkbRotateCharacterModifier();

void init_hkbRotateCharacterModifierTypeInfo()
{
	void* pResult = getVtablehkbRotateCharacterModifier();
	hkbRotateCharacterModifierTypeInfo = str_hkbRotateCharacterModifier;
	hkbRotateCharacterModifierTypeInfo_m_scopedName = str_hkbRotateCharacterModifier_2;
	hkbRotateCharacterModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRotateCharacterModifier;
	hkbRotateCharacterModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRotateCharacterModifier;
	hkbRotateCharacterModifierTypeInfo_m_vtable = pResult;
	hkbRotateCharacterModifierTypeInfo_m_size = 0x80;
}
