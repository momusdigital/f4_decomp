// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141de09f0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:219
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterControllerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCharacterControllerModifier(void* apThis)
{
	if (apThis)
		hkbCharacterControllerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de0a10  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:225
namespace ns_cleanupLoadedObjecthkbCharacterControllerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacterControllerModifier;

struct hkbCharacterControllerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterControllerModifier(hkbCharacterControllerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterControllerModifier

// @f4 0x141de0a20  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:229
namespace ns_getVtablehkbCharacterControllerModifier {
// src: PC_PDB_2019 0x141de0a20
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbCharacterControllerModifier
{
public:
    hkbCharacterControllerModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbCharacterControllerModifier()
{
    hkbCharacterControllerModifier u(hkFinishLoadedObjectFlag(0));
    return u.m_pFirst;
}
}   // namespace ns_getVtablehkbCharacterControllerModifier

// @f4 0x141de0a50  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:362
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbCharacterControllerModifierControlData() {
}

// @f4 0x141de0a60  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:368
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbCharacterControllerModifierControlData() {
}

// @f4 0x141de0a70  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.h:57
// src: PC_PDB_2019 0x141de0a70
struct hkbCharacterControllerModifierControlData_ctor
{
    hkbCharacterControllerModifierControlData_ctor();
};

hkbCharacterControllerModifierControlData_ctor::hkbCharacterControllerModifierControlData_ctor()
{
}

// @f4 0x141de0a80  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.h:67
// src: PC_PDB_2019 0x141de0a80  static void* hkbCharacterControllerModifier::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifier_operator_new_hkbCharacterControllerModifierReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141de0a90  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifier.h:17
// src: PC_PDB_2019 0x141de0a90  static void* hkbCharacterControllerModifierControlData::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifierControlData_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142afa200  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:160
extern uint64_t hkbCharacterControllerModifierInitialVelocityCoordinatesEnum;
extern uint64_t hkbCharacterControllerModifier_Members_2_m_enum;
extern uint64_t hkbCharacterControllerModifierMotionModeEnum;
extern uint64_t hkbCharacterControllerModifier_Members_3_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbCharacterControllerModifier_Members() {
    hkbCharacterControllerModifier_Members_2_m_enum = hkbCharacterControllerModifierInitialVelocityCoordinatesEnum;
    hkbCharacterControllerModifier_Members_3_m_enum = hkbCharacterControllerModifierMotionModeEnum;
}

// @f4 0x142afa220  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:209
extern unsigned char hkbCharacterControllerModifierEnums[];
extern unsigned char hkbCharacterControllerModifier_Default[];
extern unsigned char hkbCharacterControllerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbCharacterControllerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterControllerModifierClass()
{
    hkClass_ctor(hkbCharacterControllerModifierClass, "hkbCharacterControllerModifier", hkbModifierClass, 176, 0, 0, hkbCharacterControllerModifierEnums, 2, hkbCharacterControllerModifier_Members, 10, hkbCharacterControllerModifier_Default, 0, 0, 1);
}

// @f4 0x142afa2a0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:352
extern unsigned char hkbCharacterControllerModifierControlData_Default[];
extern unsigned char hkbCharacterControllerModifierControlDataClass_Members[];
extern unsigned char hkbCharacterControllerModifierControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbCharacterControllerModifierControlDataClass()
{
    hkClass_ctor(hkbCharacterControllerModifierControlDataClass, "hkbCharacterControllerModifierControlData", 0, 16, 0, 0, 0, 0, hkbCharacterControllerModifierControlDataClass_Members, 4, hkbCharacterControllerModifierControlData_Default, 0, 0, 0);
}

// @f4 0x142afa310  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierReflection.cpp:251
extern hkTypeInfo hkbCharacterControllerModifierTypeInfo;
const void* getVtablehkbCharacterControllerModifier();
void finishLoadedObjecthkbCharacterControllerModifier(void* object, int finishing);
void cleanupLoadedObjecthkbCharacterControllerModifier(void* object);

// src: string ("hkbCharacterControllerModifier" type info registration)
void InitTypeInfo_hkbCharacterControllerModifier()
{
    const void* vtable = getVtablehkbCharacterControllerModifier();
    hkbCharacterControllerModifierTypeInfo.typeName = "hkbCharacterControllerModifier";
    hkbCharacterControllerModifierTypeInfo.scopedName = "!hkbCharacterControllerModifier";
    hkbCharacterControllerModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbCharacterControllerModifier;
    hkbCharacterControllerModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbCharacterControllerModifier;
    hkbCharacterControllerModifierTypeInfo.vtable = vtable;
    hkbCharacterControllerModifierTypeInfo.size = 0xb0;
}
