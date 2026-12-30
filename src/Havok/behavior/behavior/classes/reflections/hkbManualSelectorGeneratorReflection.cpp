// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de52f0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection.cpp:154
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbManualSelectorGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbManualSelectorGenerator(void* apThis)
{
	if (apThis)
		hkbManualSelectorGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5310  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection.cpp:160
namespace ns_cleanupLoadedObjecthkbManualSelectorGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbManualSelectorGenerator;

struct hkbManualSelectorGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGenerator(hkbManualSelectorGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorGenerator

// @f4 0x141de5320  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection.cpp:164
namespace ns_getVtablehkbManualSelectorGenerator {
// src: REASONED 0x141de5320
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbManualSelectorGenerator
{
public:
	hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbManualSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbManualSelectorGenerator u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbManualSelectorGenerator

// @f4 0x142afd9f0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection.cpp:144
extern unsigned char hkbManualSelectorGenerator_Members[];
extern unsigned char hkbManualSelectorGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbManualSelectorGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbManualSelectorGeneratorClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorClass, "hkbManualSelectorGenerator", hkbGeneratorClass, 208, 0, 0, 0, 0, hkbManualSelectorGenerator_Members, 8, hkbManualSelectorGenerator_Default, 0, 0, 3);
}

// @f4 0x142afda60  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorReflection.cpp:186
extern const void* hkbManualSelectorGeneratorTypeInfo;
extern const void* hkbManualSelectorGeneratorTypeInfo_m_scopedName;
extern void (*hkbManualSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbManualSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbManualSelectorGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbManualSelectorGeneratorTypeInfo_m_size;
extern char str_hkbManualSelectorGenerator[];
extern char str_hkbManualSelectorGenerator_2[];
void* getVtablehkbManualSelectorGenerator();
void finishLoadedObjecthkbManualSelectorGenerator();
void cleanupLoadedObjecthkbManualSelectorGenerator();

void init_hkbManualSelectorGeneratorTypeInfo()
{
	void* pResult = getVtablehkbManualSelectorGenerator();
	hkbManualSelectorGeneratorTypeInfo = str_hkbManualSelectorGenerator;
	hkbManualSelectorGeneratorTypeInfo_m_scopedName = str_hkbManualSelectorGenerator_2;
	hkbManualSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbManualSelectorGenerator;
	hkbManualSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbManualSelectorGenerator;
	hkbManualSelectorGeneratorTypeInfo_m_vtable = pResult;
	hkbManualSelectorGeneratorTypeInfo_m_size = 0xd0;
}
