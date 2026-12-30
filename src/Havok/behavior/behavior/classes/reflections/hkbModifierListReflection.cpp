// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierListReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de57b0  Havok/behavior/behavior/classes/reflections/hkbModifierListReflection.cpp:79
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierList_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbModifierList(void* apThis)
{
	if (apThis)
		hkbModifierList_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de57d0  Havok/behavior/behavior/classes/reflections/hkbModifierListReflection.cpp:85
namespace ns_cleanupLoadedObjecthkbModifierList {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbModifierList;

struct hkbModifierList
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierList(hkbModifierList* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifierList

// @f4 0x141de57e0  Havok/behavior/behavior/classes/reflections/hkbModifierListReflection.cpp:89
namespace ns_getVtablehkbModifierList {

struct hkbModifierList
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;

    hkbModifierList(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de57e0
void* getVtablehkbModifierList()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbModifierList u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbModifierList

// @f4 0x142afdee0  Havok/behavior/behavior/classes/reflections/hkbModifierListReflection.cpp:69
extern unsigned char hkbModifierListClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierListClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierListClass()
{
    hkClass_ctor(hkbModifierListClass, "hkbModifierList", hkbModifierClass, 104, 0, 0, 0, 0, hkbModifierListClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afdf50  Havok/behavior/behavior/classes/reflections/hkbModifierListReflection.cpp:111
extern const void* hkbModifierListTypeInfo;
extern const void* hkbModifierListTypeInfo_m_scopedName;
extern void (*hkbModifierListTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbModifierListTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbModifierListTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierListTypeInfo_m_size;
extern char str_hkbModifierList[];
extern char str_hkbModifierList_2[];
void* getVtablehkbModifierList();
void finishLoadedObjecthkbModifierList();
void cleanupLoadedObjecthkbModifierList();

void init_hkbModifierListTypeInfo()
{
	void* pResult = getVtablehkbModifierList();
	hkbModifierListTypeInfo = str_hkbModifierList;
	hkbModifierListTypeInfo_m_scopedName = str_hkbModifierList_2;
	hkbModifierListTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifierList;
	hkbModifierListTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifierList;
	hkbModifierListTypeInfo_m_vtable = pResult;
	hkbModifierListTypeInfo_m_size = 0x68;
}
