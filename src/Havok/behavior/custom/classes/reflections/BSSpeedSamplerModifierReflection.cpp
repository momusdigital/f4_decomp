// Functions of Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2a20  Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection.cpp:142
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSSpeedSamplerModifier(void* apThis)
{
	if (apThis)
		BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df2a40  Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection.cpp:148
namespace ns_cleanupLoadedObjectBSSpeedSamplerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSSpeedSamplerModifier;

struct BSSpeedSamplerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSSpeedSamplerModifier(BSSpeedSamplerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSSpeedSamplerModifier

// @f4 0x141df2a50  Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection.cpp:152
namespace ns_getVtableBSSpeedSamplerModifier {
// src: REASONED 0x141df2a50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSSpeedSamplerModifier
{
public:
	BSSpeedSamplerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtableBSSpeedSamplerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSSpeedSamplerModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtableBSSpeedSamplerModifier

// @f4 0x142b08c60  Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection.cpp:132
extern unsigned char BSSpeedSamplerModifierClass_Members[];
extern unsigned char BSSpeedSamplerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSSpeedSamplerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSSpeedSamplerModifierClass()
{
    hkClass_ctor(BSSpeedSamplerModifierClass, "BSSpeedSamplerModifier", hkbModifierClass, 104, 0, 0, 0, 0, BSSpeedSamplerModifierClass_Members, 4, BSSpeedSamplerModifier_Default, 0, 0, 1);
}

// @f4 0x142b08cd0  Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection.cpp:174
extern const void* BSSpeedSamplerModifierTypeInfo;
extern const void* BSSpeedSamplerModifierTypeInfo_m_scopedName;
extern void (*BSSpeedSamplerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSSpeedSamplerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSSpeedSamplerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSSpeedSamplerModifierTypeInfo_m_size;
extern char str_BSSpeedSamplerModifier[];
extern char str_BSSpeedSamplerModifier_2[];
void* getVtableBSSpeedSamplerModifier();
void finishLoadedObjectBSSpeedSamplerModifier();
void cleanupLoadedObjectBSSpeedSamplerModifier();

void init_BSSpeedSamplerModifierTypeInfo()
{
	void* pResult = getVtableBSSpeedSamplerModifier();
	BSSpeedSamplerModifierTypeInfo = str_BSSpeedSamplerModifier;
	BSSpeedSamplerModifierTypeInfo_m_scopedName = str_BSSpeedSamplerModifier_2;
	BSSpeedSamplerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSSpeedSamplerModifier;
	BSSpeedSamplerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSSpeedSamplerModifier;
	BSSpeedSamplerModifierTypeInfo_m_vtable = pResult;
	BSSpeedSamplerModifierTypeInfo_m_size = 0x68;
}
