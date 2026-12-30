// Functions of Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkTypeInfo.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de5a00  Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection.cpp:128
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbMoveBoneAttachmentModifier(void* apThis)
{
	if (apThis)
		hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5a20  Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection.cpp:134
namespace ns_cleanupLoadedObjecthkbMoveBoneAttachmentModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbMoveBoneAttachmentModifier;

struct hkbMoveBoneAttachmentModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveBoneAttachmentModifier(hkbMoveBoneAttachmentModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMoveBoneAttachmentModifier

// @f4 0x141de5a30  Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection.cpp:138
namespace ns_getVtablehkbMoveBoneAttachmentModifier {
// src: PC_PDB_2019 0x141de5a30


class hkbMoveBoneAttachmentModifier
{
public:
    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbMoveBoneAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMoveBoneAttachmentModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbMoveBoneAttachmentModifier

// @f4 0x142afe080  Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection.cpp:118
extern unsigned char hkbMoveBoneAttachmentModifierClass_Members[];
extern unsigned char hkbMoveBoneAttachmentModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMoveBoneAttachmentModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMoveBoneAttachmentModifierClass()
{
    hkClass_ctor(hkbMoveBoneAttachmentModifierClass, "hkbMoveBoneAttachmentModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbMoveBoneAttachmentModifierClass_Members, 3, hkbMoveBoneAttachmentModifier_Default, 0, 0, 0);
}

// @f4 0x142afe0f0  Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection.cpp:160
extern hkTypeInfo hkbMoveBoneAttachmentModifierTypeInfo;
const void* getVtablehkbMoveBoneAttachmentModifier();
void finishLoadedObjecthkbMoveBoneAttachmentModifier(void* object, int finishing);
void cleanupLoadedObjecthkbMoveBoneAttachmentModifier(void* object);

// src: string ("hkbMoveBoneAttachmentModifier" type info registration)
void InitTypeInfo_hkbMoveBoneAttachmentModifier()
{
    const void* vtable = getVtablehkbMoveBoneAttachmentModifier();
    hkbMoveBoneAttachmentModifierTypeInfo.typeName = "hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo.scopedName = "!hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbMoveBoneAttachmentModifier;
    hkbMoveBoneAttachmentModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbMoveBoneAttachmentModifier;
    hkbMoveBoneAttachmentModifierTypeInfo.vtable = vtable;
    hkbMoveBoneAttachmentModifierTypeInfo.size = 0x70;
}
