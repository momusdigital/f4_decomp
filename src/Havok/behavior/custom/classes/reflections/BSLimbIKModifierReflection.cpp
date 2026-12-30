// Functions of Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1790  Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection.cpp:178
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSLimbIKModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSLimbIKModifier(void* apThis)
{
	if (apThis)
		BSLimbIKModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df17b0  Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection.cpp:184
namespace ns_cleanupLoadedObjectBSLimbIKModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSLimbIKModifier;

struct BSLimbIKModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSLimbIKModifier(BSLimbIKModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSLimbIKModifier

// @f4 0x141df17c0  Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection.cpp:188
namespace ns_getVtableBSLimbIKModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x78];
};

void BSLimbIKModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSLimbIKModifier()
{
    Result u;
    BSLimbIKModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSLimbIKModifier

// @f4 0x142b077f0  Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection.cpp:168
extern unsigned char BSLimbIKModifier_Members[];
extern const char BSLimbIKModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSLimbIKModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_BSLimbIKModifierClass()
{
    hkClass_ctor(BSLimbIKModifierClass, "BSLimbIKModifier", hkbModifierClass, 128, 0, 0, 0, 0, BSLimbIKModifier_Members, 9, BSLimbIKModifier_Default, 0, 0, 0);
}

// @f4 0x142b07860  Havok/behavior/custom/classes/reflections/BSLimbIKModifierReflection.cpp:210
extern const void* BSLimbIKModifierTypeInfo;
extern const void* BSLimbIKModifierTypeInfo_m_scopedName;
extern void (*BSLimbIKModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSLimbIKModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSLimbIKModifierTypeInfo_m_vtable;
extern unsigned __int64 BSLimbIKModifierTypeInfo_m_size;
extern char str_BSLimbIKModifier[];
extern char str_BSLimbIKModifier_2[];
void* getVtableBSLimbIKModifier();
void finishLoadedObjectBSLimbIKModifier();
void cleanupLoadedObjectBSLimbIKModifier();

void init_BSLimbIKModifierTypeInfo()
{
	void* pResult = getVtableBSLimbIKModifier();
	BSLimbIKModifierTypeInfo = str_BSLimbIKModifier;
	BSLimbIKModifierTypeInfo_m_scopedName = str_BSLimbIKModifier_2;
	BSLimbIKModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSLimbIKModifier;
	BSLimbIKModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSLimbIKModifier;
	BSLimbIKModifierTypeInfo_m_vtable = pResult;
	BSLimbIKModifierTypeInfo_m_size = 0x80;
}
