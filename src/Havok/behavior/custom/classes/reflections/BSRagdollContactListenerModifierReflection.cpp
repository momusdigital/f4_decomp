// Functions of Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1fa0  Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection.cpp:96
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRagdollContactListenerModifier(void* apThis)
{
	if (apThis)
		BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df1fc0  Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection.cpp:102
namespace ns_cleanupLoadedObjectBSRagdollContactListenerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSRagdollContactListenerModifier;

struct BSRagdollContactListenerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRagdollContactListenerModifier(BSRagdollContactListenerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRagdollContactListenerModifier

// @f4 0x141df1fd0  Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection.cpp:106
namespace ns_getVtableBSRagdollContactListenerModifier {
// src: PC_PDB_2019 0x141df1fd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRagdollContactListenerModifier
{
public:
	BSRagdollContactListenerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRagdollContactListenerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRagdollContactListenerModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtableBSRagdollContactListenerModifier

// @f4 0x142b08200  Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection.cpp:86
extern unsigned char BSRagdollContactListenerModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRagdollContactListenerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_BSRagdollContactListenerModifierClass()
{
    hkClass_ctor(BSRagdollContactListenerModifierClass, "BSRagdollContactListenerModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSRagdollContactListenerModifierClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b08270  Havok/behavior/custom/classes/reflections/BSRagdollContactListenerModifierReflection.cpp:128
extern const void* BSRagdollContactListenerModifierTypeInfo;
extern const void* BSRagdollContactListenerModifierTypeInfo_m_scopedName;
extern void (*BSRagdollContactListenerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSRagdollContactListenerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSRagdollContactListenerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSRagdollContactListenerModifierTypeInfo_m_size;
extern char str_BSRagdollContactListenerModifier[];
extern char str_BSRagdollContactListenerModifier_2[];
void* getVtableBSRagdollContactListenerModifier();
void finishLoadedObjectBSRagdollContactListenerModifier();
void cleanupLoadedObjectBSRagdollContactListenerModifier();

void init_BSRagdollContactListenerModifierTypeInfo()
{
	void* pResult = getVtableBSRagdollContactListenerModifier();
	BSRagdollContactListenerModifierTypeInfo = str_BSRagdollContactListenerModifier;
	BSRagdollContactListenerModifierTypeInfo_m_scopedName = str_BSRagdollContactListenerModifier_2;
	BSRagdollContactListenerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSRagdollContactListenerModifier;
	BSRagdollContactListenerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSRagdollContactListenerModifier;
	BSRagdollContactListenerModifierTypeInfo_m_vtable = pResult;
	BSRagdollContactListenerModifierTypeInfo_m_size = 0x78;
}
