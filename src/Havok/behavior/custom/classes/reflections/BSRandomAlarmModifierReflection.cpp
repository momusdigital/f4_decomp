// Functions of Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2130  Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection.cpp:146
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRandomAlarmModifier(void* apThis)
{
	if (apThis)
		BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df2150  Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection.cpp:152
namespace ns_cleanupLoadedObjectBSRandomAlarmModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSRandomAlarmModifier;

struct BSRandomAlarmModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRandomAlarmModifier(BSRandomAlarmModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRandomAlarmModifier

// @f4 0x141df2160  Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection.cpp:156
namespace ns_getVtableBSRandomAlarmModifier {
// src: REASONED 0x141df2160
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRandomAlarmModifier
{
public:
	BSRandomAlarmModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRandomAlarmModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRandomAlarmModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtableBSRandomAlarmModifier

// @f4 0x142b08400  Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection.cpp:136
extern unsigned char BSRandomAlarmModifier_Members[];
extern unsigned char BSRandomAlarmModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSRandomAlarmModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSRandomAlarmModifierClass()
{
    hkClass_ctor(BSRandomAlarmModifierClass, "BSRandomAlarmModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSRandomAlarmModifier_Members, 5, BSRandomAlarmModifier_Default, 0, 0, 0);
}

// @f4 0x142b08470  Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection.cpp:178
extern const void* BSRandomAlarmModifierTypeInfo;
extern const void* BSRandomAlarmModifierTypeInfo_m_scopedName;
extern void (*BSRandomAlarmModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSRandomAlarmModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSRandomAlarmModifierTypeInfo_m_vtable;
extern unsigned __int64 BSRandomAlarmModifierTypeInfo_m_size;
extern char str_BSRandomAlarmModifier[];
extern char str_BSRandomAlarmModifier_2[];
void* getVtableBSRandomAlarmModifier();
void finishLoadedObjectBSRandomAlarmModifier();
void cleanupLoadedObjectBSRandomAlarmModifier();

void init_BSRandomAlarmModifierTypeInfo()
{
	void* pResult = getVtableBSRandomAlarmModifier();
	BSRandomAlarmModifierTypeInfo = str_BSRandomAlarmModifier;
	BSRandomAlarmModifierTypeInfo_m_scopedName = str_BSRandomAlarmModifier_2;
	BSRandomAlarmModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSRandomAlarmModifier;
	BSRandomAlarmModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSRandomAlarmModifier;
	BSRandomAlarmModifierTypeInfo_m_vtable = pResult;
	BSRandomAlarmModifierTypeInfo_m_size = 0x78;
}
