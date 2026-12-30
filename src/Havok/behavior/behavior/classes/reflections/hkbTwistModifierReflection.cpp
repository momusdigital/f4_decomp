// Functions of Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de89c0  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:217
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbTwistModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbTwistModifier(void* apThis)
{
	if (apThis)
		hkbTwistModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de89e0  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:223
namespace ns_cleanupLoadedObjecthkbTwistModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbTwistModifier;

struct hkbTwistModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTwistModifier(hkbTwistModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTwistModifier

// @f4 0x141de89f0  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:227
namespace ns_getVtablehkbTwistModifier {
// src: REASONED - constructs an hkbTwistModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.


class hkbTwistModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void *getVtablehkbTwistModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbTwistModifier u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbTwistModifier

// @f4 0x142b00590  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:161
extern uint64_t hkbTwistModifierSetAngleMethodEnum;
extern uint64_t hkbTwistModifier_Members_4_m_enum;
extern uint64_t hkbTwistModifierRotationAxisCoordinatesEnum;
extern uint64_t hkbTwistModifier_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbTwistModifier_Members() {
    hkbTwistModifier_Members_4_m_enum = hkbTwistModifierSetAngleMethodEnum;
    hkbTwistModifier_Members_5_m_enum = hkbTwistModifierRotationAxisCoordinatesEnum;
}

// @f4 0x142b005b0  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:207
extern const char hkbTwistModifier_Default[];
extern unsigned char hkbTwistModifierEnums[];
extern unsigned char hkbTwistModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTwistModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbTwistModifierClass()
{
    hkClass_ctor(hkbTwistModifierClass, "hkbTwistModifier", hkbModifierClass, 160, 0, 0, hkbTwistModifierEnums, 2, hkbTwistModifier_Members, 9, hkbTwistModifier_Default, 0, 0, 1);
}

// @f4 0x142b00630  Havok/behavior/behavior/classes/reflections/hkbTwistModifierReflection.cpp:249
extern const void* hkbTwistModifierTypeInfo;
extern const void* hkbTwistModifierTypeInfo_m_scopedName;
extern void (*hkbTwistModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbTwistModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbTwistModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbTwistModifierTypeInfo_m_size;
extern char str_hkbTwistModifier[];
extern char str_hkbTwistModifier_2[];
void* getVtablehkbTwistModifier();
void finishLoadedObjecthkbTwistModifier();
void cleanupLoadedObjecthkbTwistModifier();

void init_hkbTwistModifierTypeInfo()
{
	void* pResult = getVtablehkbTwistModifier();
	hkbTwistModifierTypeInfo = str_hkbTwistModifier;
	hkbTwistModifierTypeInfo_m_scopedName = str_hkbTwistModifier_2;
	hkbTwistModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbTwistModifier;
	hkbTwistModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTwistModifier;
	hkbTwistModifierTypeInfo_m_vtable = pResult;
	hkbTwistModifierTypeInfo_m_size = 0xa0;
}
