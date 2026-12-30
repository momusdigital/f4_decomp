// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1370  Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection.cpp:129
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeRotationFromAxisAngleModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbComputeRotationFromAxisAngleModifier(void* apThis)
{
	if (apThis)
		hkbComputeRotationFromAxisAngleModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de1390  Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection.cpp:135
namespace ns_cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbComputeRotationFromAxisAngleModifier;

struct hkbComputeRotationFromAxisAngleModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier(hkbComputeRotationFromAxisAngleModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier

// @f4 0x141de13a0  Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection.cpp:139
namespace ns_getVtablehkbComputeRotationFromAxisAngleModifier {
// src: PC_PDB_2019 0x141de13a0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
	hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbComputeRotationFromAxisAngleModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbComputeRotationFromAxisAngleModifier u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbComputeRotationFromAxisAngleModifier

// @f4 0x142afaca0  Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection.cpp:119
extern unsigned char hkbComputeRotationFromAxisAngleModifierClass_Members[];
extern unsigned char hkbComputeRotationFromAxisAngleModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeRotationFromAxisAngleModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeRotationFromAxisAngleModifierClass()
{
    hkClass_ctor(hkbComputeRotationFromAxisAngleModifierClass, "hkbComputeRotationFromAxisAngleModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbComputeRotationFromAxisAngleModifierClass_Members, 3, hkbComputeRotationFromAxisAngleModifier_Default, 0, 0, 0);
}

// @f4 0x142afad10  Havok/behavior/behavior/classes/reflections/hkbComputeRotationFromAxisAngleModifierReflection.cpp:161
extern const void* hkbComputeRotationFromAxisAngleModifierTypeInfo;
extern const void* hkbComputeRotationFromAxisAngleModifierTypeInfo_m_scopedName;
extern void (*hkbComputeRotationFromAxisAngleModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbComputeRotationFromAxisAngleModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbComputeRotationFromAxisAngleModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeRotationFromAxisAngleModifierTypeInfo_m_size;
extern char str_hkbComputeRotationFromAxisAngleModifier[];
extern char str_hkbComputeRotationFromAxisAngleModifier_2[];
void* getVtablehkbComputeRotationFromAxisAngleModifier();
void finishLoadedObjecthkbComputeRotationFromAxisAngleModifier();
void cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier();

void init_hkbComputeRotationFromAxisAngleModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeRotationFromAxisAngleModifier();
	hkbComputeRotationFromAxisAngleModifierTypeInfo = str_hkbComputeRotationFromAxisAngleModifier;
	hkbComputeRotationFromAxisAngleModifierTypeInfo_m_scopedName = str_hkbComputeRotationFromAxisAngleModifier_2;
	hkbComputeRotationFromAxisAngleModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeRotationFromAxisAngleModifier;
	hkbComputeRotationFromAxisAngleModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeRotationFromAxisAngleModifier;
	hkbComputeRotationFromAxisAngleModifierTypeInfo_m_vtable = pResult;
	hkbComputeRotationFromAxisAngleModifierTypeInfo_m_size = 0x90;
}
