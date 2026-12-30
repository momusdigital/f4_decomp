// Functions of Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5df0  Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection.cpp:69
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbReferencePoseGenerator(void* apThis)
{
	if (apThis)
		hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5e10  Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection.cpp:75
namespace ns_cleanupLoadedObjecthkbReferencePoseGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbReferencePoseGenerator;

struct hkbReferencePoseGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbReferencePoseGenerator(hkbReferencePoseGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbReferencePoseGenerator

// @f4 0x141de5e20  Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection.cpp:79
namespace ns_getVtablehkbReferencePoseGenerator {
// src: PC_PDB_2019 0x141de5e20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencePoseGenerator
{
public:
	hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbReferencePoseGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencePoseGenerator u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbReferencePoseGenerator

// @f4 0x142afe6b0  Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection.cpp:59
extern unsigned char hkbReferencePoseGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbReferencePoseGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbReferencePoseGeneratorClass()
{
    hkClass_ctor(hkbReferencePoseGeneratorClass, "hkbReferencePoseGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbReferencePoseGenerator_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afe720  Havok/behavior/behavior/classes/reflections/hkbReferencePoseGeneratorReflection.cpp:101
extern const void* hkbReferencePoseGeneratorTypeInfo;
extern const void* hkbReferencePoseGeneratorTypeInfo_m_scopedName;
extern void (*hkbReferencePoseGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbReferencePoseGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbReferencePoseGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbReferencePoseGeneratorTypeInfo_m_size;
extern char str_hkbReferencePoseGenerator[];
extern char str_hkbReferencePoseGenerator_2[];
void* getVtablehkbReferencePoseGenerator();
void finishLoadedObjecthkbReferencePoseGenerator();
void cleanupLoadedObjecthkbReferencePoseGenerator();

void init_hkbReferencePoseGeneratorTypeInfo()
{
	void* pResult = getVtablehkbReferencePoseGenerator();
	hkbReferencePoseGeneratorTypeInfo = str_hkbReferencePoseGenerator;
	hkbReferencePoseGeneratorTypeInfo_m_scopedName = str_hkbReferencePoseGenerator_2;
	hkbReferencePoseGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbReferencePoseGenerator;
	hkbReferencePoseGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbReferencePoseGenerator;
	hkbReferencePoseGeneratorTypeInfo_m_vtable = pResult;
	hkbReferencePoseGeneratorTypeInfo_m_size = 0x90;
}
