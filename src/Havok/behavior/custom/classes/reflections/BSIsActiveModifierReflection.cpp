// Functions of Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df16b0  Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection.cpp:225
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSIsActiveModifier(void* apThis)
{
	if (apThis)
		BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df16d0  Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection.cpp:231
namespace ns_cleanupLoadedObjectBSIsActiveModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSIsActiveModifier;

struct BSIsActiveModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSIsActiveModifier(BSIsActiveModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSIsActiveModifier

// @f4 0x141df16e0  Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection.cpp:235
namespace ns_getVtableBSIsActiveModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSIsActiveModifier()
{
    Result u;
    BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSIsActiveModifier

// @f4 0x142b07650  Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection.cpp:215
extern unsigned char BSIsActiveModifierClass_Members[];
extern unsigned char BSIsActiveModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSIsActiveModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSIsActiveModifierClass()
{
    hkClass_ctor(BSIsActiveModifierClass, "BSIsActiveModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSIsActiveModifierClass_Members, 10, BSIsActiveModifier_Default, 0, 0, 1);
}

// @f4 0x142b076c0  Havok/behavior/custom/classes/reflections/BSIsActiveModifierReflection.cpp:257
extern const void* BSIsActiveModifierTypeInfo;
extern const void* BSIsActiveModifierTypeInfo_m_scopedName;
extern void (*BSIsActiveModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSIsActiveModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSIsActiveModifierTypeInfo_m_vtable;
extern unsigned __int64 BSIsActiveModifierTypeInfo_m_size;
extern char str_BSIsActiveModifier[];
extern char str_BSIsActiveModifier_2[];
void* getVtableBSIsActiveModifier();
void finishLoadedObjectBSIsActiveModifier();
void cleanupLoadedObjectBSIsActiveModifier();

void init_BSIsActiveModifierTypeInfo()
{
	void* pResult = getVtableBSIsActiveModifier();
	BSIsActiveModifierTypeInfo = str_BSIsActiveModifier;
	BSIsActiveModifierTypeInfo_m_scopedName = str_BSIsActiveModifier_2;
	BSIsActiveModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSIsActiveModifier;
	BSIsActiveModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSIsActiveModifier;
	BSIsActiveModifierTypeInfo_m_vtable = pResult;
	BSIsActiveModifierTypeInfo_m_size = 0x68;
}
