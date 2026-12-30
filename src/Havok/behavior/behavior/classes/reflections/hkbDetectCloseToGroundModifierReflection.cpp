// Functions of Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de19f0  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection.cpp:178
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDetectCloseToGroundModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbDetectCloseToGroundModifier(void* apThis)
{
	if (apThis)
		hkbDetectCloseToGroundModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de1a10  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection.cpp:184
namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbDetectCloseToGroundModifier;

struct hkbDetectCloseToGroundModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifier(hkbDetectCloseToGroundModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifier

// @f4 0x141de1a20  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection.cpp:188
// src: REASONED 0x141de1a20

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbDetectCloseToGroundModifier
{
public:
    hkbDetectCloseToGroundModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbDetectCloseToGroundModifierName()
{
    hkbDetectCloseToGroundModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}

// @f4 0x142afb320  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection.cpp:168
extern unsigned char hkbDetectCloseToGroundModifier_Members[];
extern unsigned char hkbDetectCloseToGroundModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbDetectCloseToGroundModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbDetectCloseToGroundModifierClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierClass, "hkbDetectCloseToGroundModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbDetectCloseToGroundModifier_Members, 7, hkbDetectCloseToGroundModifier_Default, 0, 0, 2);
}

// @f4 0x142afb390  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierReflection.cpp:210
extern const void* hkbDetectCloseToGroundModifierTypeInfo;
extern const void* hkbDetectCloseToGroundModifierTypeInfo_m_scopedName;
extern void (*hkbDetectCloseToGroundModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbDetectCloseToGroundModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbDetectCloseToGroundModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbDetectCloseToGroundModifierTypeInfo_m_size;
extern char str_hkbDetectCloseToGroundModifier[];
extern char str_hkbDetectCloseToGroundModifier_2[];
void* getVtablehkbDetectCloseToGroundModifier();
void finishLoadedObjecthkbDetectCloseToGroundModifier();
void cleanupLoadedObjecthkbDetectCloseToGroundModifier();

void init_hkbDetectCloseToGroundModifierTypeInfo()
{
	void* pResult = getVtablehkbDetectCloseToGroundModifier();
	hkbDetectCloseToGroundModifierTypeInfo = str_hkbDetectCloseToGroundModifier;
	hkbDetectCloseToGroundModifierTypeInfo_m_scopedName = str_hkbDetectCloseToGroundModifier_2;
	hkbDetectCloseToGroundModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDetectCloseToGroundModifier;
	hkbDetectCloseToGroundModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDetectCloseToGroundModifier;
	hkbDetectCloseToGroundModifierTypeInfo_m_vtable = pResult;
	hkbDetectCloseToGroundModifierTypeInfo_m_size = 0x80;
}
