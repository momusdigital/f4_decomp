// Functions of Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df11e0  Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection.cpp:152
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSEventEveryNEventsModifier(void* apThis)
{
	if (apThis)
		BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1200  Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection.cpp:158
namespace ns_cleanupLoadedObjectBSEventEveryNEventsModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSEventEveryNEventsModifier;

struct BSEventEveryNEventsModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSEventEveryNEventsModifier(BSEventEveryNEventsModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSEventEveryNEventsModifier

// @f4 0x141df1210  Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection.cpp:162
namespace ns_getVtableBSEventEveryNEventsModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSEventEveryNEventsModifier()
{
    Result u;
    BSEventEveryNEventsModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSEventEveryNEventsModifier

// @f4 0x142b06e90  Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection.cpp:142
extern unsigned char BSEventEveryNEventsModifier_Members[];
extern unsigned char BSEventEveryNEventsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSEventEveryNEventsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSEventEveryNEventsModifierClass()
{
    hkClass_ctor(BSEventEveryNEventsModifierClass, "BSEventEveryNEventsModifier", hkbModifierClass, 136, 0, 0, 0, 0, BSEventEveryNEventsModifier_Members, 7, BSEventEveryNEventsModifier_Default, 0, 0, 1);
}

// @f4 0x142b06f00  Havok/behavior/custom/classes/reflections/BSEventEveryNEventsModifierReflection.cpp:184
extern const void* BSEventEveryNEventsModifierTypeInfo;
extern const void* BSEventEveryNEventsModifierTypeInfo_m_scopedName;
extern void (*BSEventEveryNEventsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSEventEveryNEventsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSEventEveryNEventsModifierTypeInfo_m_vtable;
extern unsigned __int64 BSEventEveryNEventsModifierTypeInfo_m_size;
extern char str_BSEventEveryNEventsModifier[];
extern char str_BSEventEveryNEventsModifier_2[];
void* getVtableBSEventEveryNEventsModifier();
void finishLoadedObjectBSEventEveryNEventsModifier();
void cleanupLoadedObjectBSEventEveryNEventsModifier();

void init_BSEventEveryNEventsModifierTypeInfo()
{
	void* pResult = getVtableBSEventEveryNEventsModifier();
	BSEventEveryNEventsModifierTypeInfo = str_BSEventEveryNEventsModifier;
	BSEventEveryNEventsModifierTypeInfo_m_scopedName = str_BSEventEveryNEventsModifier_2;
	BSEventEveryNEventsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSEventEveryNEventsModifier;
	BSEventEveryNEventsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSEventEveryNEventsModifier;
	BSEventEveryNEventsModifierTypeInfo_m_vtable = pResult;
	BSEventEveryNEventsModifierTypeInfo_m_size = 0x88;
}
