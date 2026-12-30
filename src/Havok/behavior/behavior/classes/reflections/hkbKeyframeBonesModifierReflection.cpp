// Functions of Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/hkTypeInfo.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de4c20  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:141
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo() {
}

// @f4 0x141de4c30  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:147
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo() {
}

// @f4 0x141de4c40  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:222
void hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbKeyframeBonesModifier(void* object)
{
    if (object != 0)
        hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de4c60  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:228
namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifier {
struct hkbKeyframeBonesModifier;

struct hkbKeyframeBonesModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbKeyframeBonesModifier(hkbKeyframeBonesModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifier

// @f4 0x141de4c70  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:232
namespace ns_getVtablehkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x141de4c70


class hkbKeyframeBonesModifier
{
public:
    hkbKeyframeBonesModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbKeyframeBonesModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbKeyframeBonesModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbKeyframeBonesModifier

// @f4 0x142afd400  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:212
extern unsigned char hkbKeyframeBonesModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbKeyframeBonesModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbKeyframeBonesModifierClass()
{
    hkClass_ctor(hkbKeyframeBonesModifierClass, "hkbKeyframeBonesModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbKeyframeBonesModifierClass_Members, 2, 0, 0, 0, 3);
}

// @f4 0x142afd470  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:131
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbKeyframeBonesModifierKeyframeInfoClass;
extern hkClassMember const hkbKeyframeBonesModifier_KeyframeInfoClass_Members[];
extern unsigned char const hkbKeyframeBonesModifierKeyframeInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbKeyframeBonesModifierKeyframeInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbKeyframeBonesModifierKeyframeInfo()
{
    hkClass_ctor(&hkbKeyframeBonesModifierKeyframeInfoClass, "hkbKeyframeBonesModifierKeyframeInfo", 0, 0x30, 0, 0,
                  0, 0, hkbKeyframeBonesModifier_KeyframeInfoClass_Members, 4, hkbKeyframeBonesModifierKeyframeInfo_Default, 0, 0, 0);
}

// @f4 0x142afd4e0  Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection.cpp:254
extern hkTypeInfo hkbKeyframeBonesModifierTypeInfo;
const void* getVtablehkbKeyframeBonesModifier();
void finishLoadedObjecthkbKeyframeBonesModifier(void* object, int finishing);
void cleanupLoadedObjecthkbKeyframeBonesModifier(void* object);

// src: string ("hkbKeyframeBonesModifier" type info registration)
void InitTypeInfo_hkbKeyframeBonesModifier()
{
    const void* vtable = getVtablehkbKeyframeBonesModifier();
    hkbKeyframeBonesModifierTypeInfo.typeName = "hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo.scopedName = "!hkbKeyframeBonesModifier";
    hkbKeyframeBonesModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbKeyframeBonesModifier;
    hkbKeyframeBonesModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbKeyframeBonesModifier;
    hkbKeyframeBonesModifierTypeInfo.vtable = vtable;
    hkbKeyframeBonesModifierTypeInfo.size = 0x70;
}
