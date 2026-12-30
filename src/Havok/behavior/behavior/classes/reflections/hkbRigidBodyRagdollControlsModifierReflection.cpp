// Functions of Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141de6130  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection.cpp:118
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbRigidBodyRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbRigidBodyRagdollControlsModifier(void* apThis)
{
	if (apThis)
		hkbRigidBodyRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de6150  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection.cpp:124
namespace ns_cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbRigidBodyRagdollControlsModifier;

struct hkbRigidBodyRagdollControlsModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier(hkbRigidBodyRagdollControlsModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier

// @f4 0x141de6160  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection.cpp:128
// src: PC_PDB_2019 0x141de6160
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbRigidBodyRagdollControlsModifier
{
public:
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbCharacterControllerModifier()
{
    hkbRigidBodyRagdollControlsModifier modifier(hkFinishLoadedObjectFlag(0));
    return modifier.m_pFirst;
}

// @f4 0x142afea50  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection.cpp:108
extern unsigned char hkbRigidBodyRagdollControlsModifierClass_Members[];
extern unsigned char hkbRigidBodyRagdollControlsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbRigidBodyRagdollControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbRigidBodyRagdollControlsModifierClass()
{
    hkClass_ctor(hkbRigidBodyRagdollControlsModifierClass, "hkbRigidBodyRagdollControlsModifier", hkbModifierClass, 176, 0, 0, 0, 0, hkbRigidBodyRagdollControlsModifierClass_Members, 3, hkbRigidBodyRagdollControlsModifier_Default, 0, 0, 4);
}

// @f4 0x142afeac0  Havok/behavior/behavior/classes/reflections/hkbRigidBodyRagdollControlsModifierReflection.cpp:150
extern hkTypeInfo hkbRigidBodyRagdollControlsModifierTypeInfo;
const void* getVtablehkbRigidBodyRagdollControlsModifier();
void finishLoadedObjecthkbRigidBodyRagdollControlsModifier(void* object, int finishing);
void cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier(void* object);

// src: string ("hkbRigidBodyRagdollControlsModifier" type info registration)
void InitTypeInfo_hkbRigidBodyRagdollControlsModifier()
{
    const void* vtable = getVtablehkbRigidBodyRagdollControlsModifier();
    hkbRigidBodyRagdollControlsModifierTypeInfo.typeName = "hkbRigidBodyRagdollControlsModifier";
    hkbRigidBodyRagdollControlsModifierTypeInfo.scopedName = "!hkbRigidBodyRagdollControlsModifier";
    hkbRigidBodyRagdollControlsModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbRigidBodyRagdollControlsModifier;
    hkbRigidBodyRagdollControlsModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbRigidBodyRagdollControlsModifier;
    hkbRigidBodyRagdollControlsModifierTypeInfo.vtable = vtable;
    hkbRigidBodyRagdollControlsModifierTypeInfo.size = 0xb0;
}
