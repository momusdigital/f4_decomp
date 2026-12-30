// Functions of Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1a00  Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection.cpp:111
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSModifyOnceModifier(void* apThis)
{
	if (apThis)
		BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1a20  Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection.cpp:117
namespace ns_cleanupLoadedObjectBSModifyOnceModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSModifyOnceModifier;

struct BSModifyOnceModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSModifyOnceModifier(BSModifyOnceModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSModifyOnceModifier

// @f4 0x141df1a30  Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection.cpp:121
namespace ns_getVtableBSModifyOnceModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSModifyOnceModifier()
{
    Result u;
    BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSModifyOnceModifier

// @f4 0x142b07c40  Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection.cpp:101
// init_BSModifyOnceModifierClass: static initialiser for the reflection class record of "BSModifyOnceModifier".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char BSModifyOnceModifierClass_Members[];
extern unsigned char BSModifyOnceModifier_Default[];
extern hkClassRecord hkbModifierClass;
extern hkClassRecord BSModifyOnceModifierClass;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_BSModifyOnceModifierClass()
{
    hkClass_ctor(&BSModifyOnceModifierClass, "BSModifyOnceModifier", &hkbModifierClass, 0x80, 0, 0, 0, 0, BSModifyOnceModifierClass_Members, 2, BSModifyOnceModifier_Default, 0, 0, 1);
}

// @f4 0x142b07cb0  Havok/behavior/custom/classes/reflections/BSModifyOnceModifierReflection.cpp:143
extern const void* BSModifyOnceModifierTypeInfo;
extern const void* BSModifyOnceModifierTypeInfo_m_scopedName;
extern void (*BSModifyOnceModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSModifyOnceModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSModifyOnceModifierTypeInfo_m_vtable;
extern unsigned __int64 BSModifyOnceModifierTypeInfo_m_size;
extern char str_BSModifyOnceModifier[];
extern char str_BSModifyOnceModifier_2[];
void* getVtableBSModifyOnceModifier();
void finishLoadedObjectBSModifyOnceModifier();
void cleanupLoadedObjectBSModifyOnceModifier();

void init_BSModifyOnceModifierTypeInfo()
{
	void* pResult = getVtableBSModifyOnceModifier();
	BSModifyOnceModifierTypeInfo = str_BSModifyOnceModifier;
	BSModifyOnceModifierTypeInfo_m_scopedName = str_BSModifyOnceModifier_2;
	BSModifyOnceModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSModifyOnceModifier;
	BSModifyOnceModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSModifyOnceModifier;
	BSModifyOnceModifierTypeInfo_m_vtable = pResult;
	BSModifyOnceModifierTypeInfo_m_size = 0x80;
}
