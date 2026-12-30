// Functions of Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1870  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:512
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLookAtModifier(void* apThis)
{
	if (apThis)
		BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1890  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:518
namespace ns_cleanupLoadedObjectBSLookAtModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSLookAtModifier;

struct BSLookAtModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLookAtModifier(BSLookAtModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLookAtModifier

// @f4 0x141df18a0  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:522
namespace ns_getVtableBSLookAtModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x328];
};

void BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLookAtModifier()
{
    Result u;
    BSLookAtModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSLookAtModifier

// @f4 0x142b07990  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:502
extern unsigned char BSLookAtModifierEnums[];
extern unsigned char BSLookAtModifier_Default[];
extern unsigned char BSLookAtModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSLookAtModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSLookAtModifierClass()
{
    hkClass_ctor(BSLookAtModifierClass, "BSLookAtModifier", hkbModifierClass, 816, 0, 0, BSLookAtModifierEnums, 2, BSLookAtModifierClass_Members, 38, BSLookAtModifier_Default, 0, 0, 5);
}

// @f4 0x142b07a10  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:419
extern uint64_t BSLookAtModifierTARGETEnum;
extern uint64_t BSLookAtModifierClass_Members_2_m_enum;
extern uint64_t BSLookAtModifierCHARACTER_TYPEEnum;
extern uint64_t BSLookAtModifierClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_BSLookAtModifierClass_Members() {
    BSLookAtModifierClass_Members_2_m_enum = BSLookAtModifierTARGETEnum;
    BSLookAtModifierClass_Members_5_m_enum = BSLookAtModifierCHARACTER_TYPEEnum;
}

// @f4 0x142b07a30  Havok/behavior/custom/classes/reflections/BSLookAtModifierReflection.cpp:544
extern const char* BSLookAtModifierTypeInfo;
extern const char* BSLookAtModifierTypeInfo_m_scopedName;
extern void* BSLookAtModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSLookAtModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLookAtModifierTypeInfo_m_size;
void* getVtableBSLookAtModifier();
void finishLoadedObjectBSLookAtModifier(void* apObject);
void cleanupLoadedObjectBSLookAtModifier(void* apObject);

void init_BSLookAtModifierTypeInfo()
{
	void* pType = getVtableBSLookAtModifier();
	BSLookAtModifierTypeInfo = "BSLookAtModifier";
	BSLookAtModifierTypeInfo_m_scopedName = "!BSLookAtModifier";
	BSLookAtModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLookAtModifier;
	BSLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLookAtModifier;
	BSLookAtModifierTypeInfo_m_vtable = pType;
	BSLookAtModifierTypeInfo_m_size = 0x330;
}
