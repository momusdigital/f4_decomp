// Functions of Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141dedc40  Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection.cpp:69
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbAnimatedSkeletonGenerator(void* apThis)
{
	if (apThis)
		hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141dedc60  Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection.cpp:75
namespace ns_cleanupLoadedObjecthkbAnimatedSkeletonGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbAnimatedSkeletonGenerator;

struct hkbAnimatedSkeletonGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAnimatedSkeletonGenerator(hkbAnimatedSkeletonGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAnimatedSkeletonGenerator

// @f4 0x141dedc70  Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection.cpp:79
namespace ns_getVtablehkbAnimatedSkeletonGenerator {

struct hkbAnimatedSkeletonGenerator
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
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;

    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141dedc70
void* getVtablehkbAnimatedSkeletonGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAnimatedSkeletonGenerator u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbAnimatedSkeletonGenerator

// @f4 0x142b03ba0  Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection.cpp:59
extern unsigned char hkbAnimatedSkeletonGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbAnimatedSkeletonGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAnimatedSkeletonGeneratorClass()
{
    hkClass_ctor(hkbAnimatedSkeletonGeneratorClass, "hkbAnimatedSkeletonGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbAnimatedSkeletonGenerator_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b03c10  Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection.cpp:101
extern const void* hkbAnimatedSkeletonGeneratorTypeInfo;
extern const void* hkbAnimatedSkeletonGeneratorTypeInfo_m_scopedName;
extern void (*hkbAnimatedSkeletonGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbAnimatedSkeletonGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbAnimatedSkeletonGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbAnimatedSkeletonGeneratorTypeInfo_m_size;
extern char str_hkbAnimatedSkeletonGenerator[];
extern char str_hkbAnimatedSkeletonGenerator_2[];
void* getVtablehkbAnimatedSkeletonGenerator();
void finishLoadedObjecthkbAnimatedSkeletonGenerator();
void cleanupLoadedObjecthkbAnimatedSkeletonGenerator();

void init_hkbAnimatedSkeletonGeneratorTypeInfo()
{
	void* pResult = getVtablehkbAnimatedSkeletonGenerator();
	hkbAnimatedSkeletonGeneratorTypeInfo = str_hkbAnimatedSkeletonGenerator;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_scopedName = str_hkbAnimatedSkeletonGenerator_2;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAnimatedSkeletonGenerator;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAnimatedSkeletonGenerator;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_vtable = pResult;
	hkbAnimatedSkeletonGeneratorTypeInfo_m_size = 0x90;
}
