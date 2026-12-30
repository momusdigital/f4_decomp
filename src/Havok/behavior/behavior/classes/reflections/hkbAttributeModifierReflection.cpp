// Functions of Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ddfcf0  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:95
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAttributeModifierAssignment() {
}

// @f4 0x141ddfd00  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:143
void hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbAttributeModifier(void* object)
{
    if (object != 0)
        hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141ddfd20  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:149
namespace ns_cleanupLoadedObjecthkbAttributeModifier {
struct hkbAttributeModifier;

struct hkbAttributeModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttributeModifier(hkbAttributeModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAttributeModifier

// @f4 0x141ddfd30  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:153
namespace ns_getVtablehkbAttributeModifier {

// A behavior graph attribute modifier: the first member is its table pointer.
class hkbAttributeModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141ddfd30
void* getVtablehkbAttributeModifier()
{
    hkbAttributeModifier u((hkFinishLoadedObjectFlag()));
    return u.m_first;
}
}   // namespace ns_getVtablehkbAttributeModifier

// @f4 0x142af9ab0  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:85
extern unsigned char hkbAttributeModifierAssignment_Default[];
extern unsigned char hkbAttributeModifier_AssignmentClass_Members[];
extern unsigned char hkbAttributeModifierAssignmentClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbAttributeModifierAssignmentClass()
{
    hkClass_ctor(hkbAttributeModifierAssignmentClass, "hkbAttributeModifierAssignment", 0, 8, 0, 0, 0, 0, hkbAttributeModifier_AssignmentClass_Members, 2, hkbAttributeModifierAssignment_Default, 0, 0, 0);
}

// @f4 0x142af9b20  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:133
extern unsigned char hkbAttributeModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAttributeModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAttributeModifierClass()
{
    hkClass_ctor(hkbAttributeModifierClass, "hkbAttributeModifier", hkbModifierClass, 104, 0, 0, 0, 0, hkbAttributeModifierClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142af9b90  Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection.cpp:175
extern const char* hkbAttributeModifierTypeInfo;
extern const char* hkbAttributeModifierTypeInfo_m_scopedName;
extern void* hkbAttributeModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAttributeModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAttributeModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAttributeModifierTypeInfo_m_size;
void* getVtablehkbAttributeModifier();
void finishLoadedObjecthkbAttributeModifier(void* apObject);
void cleanupLoadedObjecthkbAttributeModifier(void* apObject);

void init_hkbAttributeModifierTypeInfo()
{
	void* pType = getVtablehkbAttributeModifier();
	hkbAttributeModifierTypeInfo = "hkbAttributeModifier";
	hkbAttributeModifierTypeInfo_m_scopedName = "!hkbAttributeModifier";
	hkbAttributeModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAttributeModifier;
	hkbAttributeModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAttributeModifier;
	hkbAttributeModifierTypeInfo_m_vtable = pType;
	hkbAttributeModifierTypeInfo_m_size = 0x68;
}
