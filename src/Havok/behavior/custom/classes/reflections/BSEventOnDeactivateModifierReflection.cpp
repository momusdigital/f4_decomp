// Functions of Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1250  Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection.cpp:80
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSEventOnDeactivateModifier(void* apThis)
{
	if (apThis)
		BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1270  Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection.cpp:86
namespace ns_cleanupLoadedObjectBSEventOnDeactivateModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSEventOnDeactivateModifier;

struct BSEventOnDeactivateModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventOnDeactivateModifier(BSEventOnDeactivateModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSEventOnDeactivateModifier

// @f4 0x141df1280  Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection.cpp:90
namespace ns_getVtableBSEventOnDeactivateModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventOnDeactivateModifier()
{
    Result u;
    BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSEventOnDeactivateModifier

// @f4 0x142b06f60  Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection.cpp:70
extern unsigned char BSEventOnDeactivateModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventOnDeactivateModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSEventOnDeactivateModifierClass()
{
    hkClass_ctor(BSEventOnDeactivateModifierClass, "BSEventOnDeactivateModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSEventOnDeactivateModifierClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142b06fd0  Havok/behavior/custom/classes/reflections/BSEventOnDeactivateModifierReflection.cpp:112
extern const void* BSEventOnDeactivateModifierTypeInfo;
extern const void* BSEventOnDeactivateModifierTypeInfo_m_scopedName;
extern void (*BSEventOnDeactivateModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSEventOnDeactivateModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSEventOnDeactivateModifierTypeInfo_m_vtable;
extern unsigned __int64 BSEventOnDeactivateModifierTypeInfo_m_size;
extern char str_BSEventOnDeactivateModifier[];
extern char str_BSEventOnDeactivateModifier_2[];
void* getVtableBSEventOnDeactivateModifier();
void finishLoadedObjectBSEventOnDeactivateModifier();
void cleanupLoadedObjectBSEventOnDeactivateModifier();

void init_BSEventOnDeactivateModifierTypeInfo()
{
	void* pResult = getVtableBSEventOnDeactivateModifier();
	BSEventOnDeactivateModifierTypeInfo = str_BSEventOnDeactivateModifier;
	BSEventOnDeactivateModifierTypeInfo_m_scopedName = str_BSEventOnDeactivateModifier_2;
	BSEventOnDeactivateModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSEventOnDeactivateModifier;
	BSEventOnDeactivateModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSEventOnDeactivateModifier;
	BSEventOnDeactivateModifierTypeInfo_m_vtable = pResult;
	BSEventOnDeactivateModifierTypeInfo_m_size = 0x68;
}
