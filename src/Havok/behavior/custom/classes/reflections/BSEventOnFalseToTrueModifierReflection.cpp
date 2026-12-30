// Functions of Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1330  Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection.cpp:199
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSEventOnFalseToTrueModifier(void* apThis)
{
	if (apThis)
		BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1350  Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection.cpp:205
namespace ns_cleanupLoadedObjectBSEventOnFalseToTrueModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSEventOnFalseToTrueModifier;

struct BSEventOnFalseToTrueModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventOnFalseToTrueModifier(BSEventOnFalseToTrueModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSEventOnFalseToTrueModifier

// @f4 0x141df1360  Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection.cpp:209
namespace ns_getVtableBSEventOnFalseToTrueModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventOnFalseToTrueModifier()
{
    Result u;
    BSEventOnFalseToTrueModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSEventOnFalseToTrueModifier

// @f4 0x142b07100  Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection.cpp:189
extern unsigned char BSEventOnFalseToTrueModifier_Members[];
extern unsigned char BSEventOnFalseToTrueModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventOnFalseToTrueModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSEventOnFalseToTrueModifierClass()
{
    hkClass_ctor(BSEventOnFalseToTrueModifierClass, "BSEventOnFalseToTrueModifier", hkbModifierClass, 168, 0, 0, 0, 0, BSEventOnFalseToTrueModifier_Members, 12, BSEventOnFalseToTrueModifier_Default, 0, 0, 1);
}

// @f4 0x142b07170  Havok/behavior/custom/classes/reflections/BSEventOnFalseToTrueModifierReflection.cpp:231
extern const void* BSEventOnFalseToTrueModifierTypeInfo;
extern const void* BSEventOnFalseToTrueModifierTypeInfo_m_scopedName;
extern void (*BSEventOnFalseToTrueModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSEventOnFalseToTrueModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSEventOnFalseToTrueModifierTypeInfo_m_vtable;
extern unsigned __int64 BSEventOnFalseToTrueModifierTypeInfo_m_size;
extern char str_BSEventOnFalseToTrueModifier[];
extern char str_BSEventOnFalseToTrueModifier_2[];
void* getVtableBSEventOnFalseToTrueModifier();
void finishLoadedObjectBSEventOnFalseToTrueModifier();
void cleanupLoadedObjectBSEventOnFalseToTrueModifier();

void init_BSEventOnFalseToTrueModifierTypeInfo()
{
	void* pResult = getVtableBSEventOnFalseToTrueModifier();
	BSEventOnFalseToTrueModifierTypeInfo = str_BSEventOnFalseToTrueModifier;
	BSEventOnFalseToTrueModifierTypeInfo_m_scopedName = str_BSEventOnFalseToTrueModifier_2;
	BSEventOnFalseToTrueModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSEventOnFalseToTrueModifier;
	BSEventOnFalseToTrueModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSEventOnFalseToTrueModifier;
	BSEventOnFalseToTrueModifierTypeInfo_m_vtable = pResult;
	BSEventOnFalseToTrueModifierTypeInfo_m_size = 0xa8;
}
