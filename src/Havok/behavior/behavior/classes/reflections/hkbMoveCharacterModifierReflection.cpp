// Functions of Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5a70  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection.cpp:99
namespace ns_finishLoadedObjecthkbMoveCharacterModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMoveCharacterModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbMoveCharacterModifier(void* p)
{
	if (p)
		hkbMoveCharacterModifier_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbMoveCharacterModifier

// @f4 0x141de5a90  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection.cpp:105
namespace ns_cleanupLoadedObjecthkbMoveCharacterModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbMoveCharacterModifier;

struct hkbMoveCharacterModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveCharacterModifier(hkbMoveCharacterModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMoveCharacterModifier

// @f4 0x141de5aa0  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection.cpp:109
namespace ns_getVtablehkbMoveCharacterModifier {
// src: PC_PDB_2019 0x141de5aa0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbMoveCharacterModifier
{
public:
	hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbMoveCharacterModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbMoveCharacterModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbMoveCharacterModifier

// @f4 0x142afe150  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection.cpp:89
extern unsigned char hkbMoveCharacterModifier_Members[];
extern unsigned char hkbMoveCharacterModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMoveCharacterModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMoveCharacterModifierClass()
{
    hkClass_ctor(hkbMoveCharacterModifierClass, "hkbMoveCharacterModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbMoveCharacterModifier_Members, 2, hkbMoveCharacterModifier_Default, 0, 0, 0);
}

// @f4 0x142afe1c0  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierReflection.cpp:131
// init_hkbMoveCharacterModifierTypeInfo: registers a Havok behaviour modifier type in the engine's type
// registry.  // src: the strings "hkbMoveCharacterModifier" in the executable.

extern "C" {
void* getVtablehkbMoveCharacterModifier();
extern char finishLoadedObjecthkbMoveCharacterModifier;
extern char cleanupLoadedObjecthkbMoveCharacterModifier;
extern void* hkbMoveCharacterModifierTypeInfo;
extern void* hkbMoveCharacterModifierTypeInfo_m_scopedName;
extern void* hkbMoveCharacterModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMoveCharacterModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMoveCharacterModifierTypeInfo_m_vtable;
extern void* hkbMoveCharacterModifierTypeInfo_m_size;
}

void init_hkbMoveCharacterModifierTypeInfo() {
    void* obj = getVtablehkbMoveCharacterModifier();
    hkbMoveCharacterModifierTypeInfo = (void*)"hkbMoveCharacterModifier";
    hkbMoveCharacterModifierTypeInfo_m_size = (void*)0x80;
    hkbMoveCharacterModifierTypeInfo_m_scopedName = (void*)"!hkbMoveCharacterModifier";
    hkbMoveCharacterModifierTypeInfo_m_finishLoadedObjectFunction = &finishLoadedObjecthkbMoveCharacterModifier;
    hkbMoveCharacterModifierTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthkbMoveCharacterModifier;
    hkbMoveCharacterModifierTypeInfo_m_vtable = obj;
}
