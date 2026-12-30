// Functions of Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def410  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:104
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo() {
}

// @f4 0x141def420  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:185
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair() {
}

// @f4 0x141def430  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:275
void hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbRadialSelectorGenerator(void* object)
{
    if (object != 0)
        hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141def450  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:281
namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator {
struct hkbRadialSelectorGenerator;

struct hkbRadialSelectorGenerator
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRadialSelectorGenerator(hkbRadialSelectorGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator

// @f4 0x141def460  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:285
namespace ns_getVtablehkbRadialSelectorGenerator {
// src: REASONED 0x141def460
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRadialSelectorGenerator
{
public:
	hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbRadialSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRadialSelectorGenerator u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbRadialSelectorGenerator

// @f4 0x142b05100  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:265
extern unsigned char hkbRadialSelectorGenerator_Default[];
extern unsigned char hkbRadialSelectorGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbRadialSelectorGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorClass, "hkbRadialSelectorGenerator", hkbGeneratorClass, 184, 0, 0, 0, 0, hkbRadialSelectorGenerator_Members, 8, hkbRadialSelectorGenerator_Default, 0, 0, 0);
}

// @f4 0x142b05170  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:94
extern unsigned char hkbRadialSelectorGenerator_GeneratorInfoClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfo_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorInfoClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorInfoClass, "hkbRadialSelectorGeneratorGeneratorInfo", 0, 16, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorInfoClass_Members, 3, hkbRadialSelectorGeneratorGeneratorInfo_Default, 0, 0, 0);
}

// @f4 0x142b051e0  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:175
extern unsigned char hkbRadialSelectorGenerator_GeneratorPairClass_Members[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPair_Default[];
extern unsigned char hkbRadialSelectorGeneratorGeneratorPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRadialSelectorGeneratorGeneratorPairClass()
{
    hkClass_ctor(hkbRadialSelectorGeneratorGeneratorPairClass, "hkbRadialSelectorGeneratorGeneratorPair", 0, 40, 0, 0, 0, 0, hkbRadialSelectorGenerator_GeneratorPairClass_Members, 3, hkbRadialSelectorGeneratorGeneratorPair_Default, 0, 0, 0);
}

// @f4 0x142b05250  Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection.cpp:307
extern const void* hkbRadialSelectorGeneratorTypeInfo;
extern const void* hkbRadialSelectorGeneratorTypeInfo_m_scopedName;
extern void (*hkbRadialSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbRadialSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbRadialSelectorGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbRadialSelectorGeneratorTypeInfo_m_size;
extern char str_hkbRadialSelectorGenerator[];
extern char str_hkbRadialSelectorGenerator_2[];
void* getVtablehkbRadialSelectorGenerator();
void finishLoadedObjecthkbRadialSelectorGenerator();
void cleanupLoadedObjecthkbRadialSelectorGenerator();

void init_hkbRadialSelectorGeneratorTypeInfo()
{
	void* pResult = getVtablehkbRadialSelectorGenerator();
	hkbRadialSelectorGeneratorTypeInfo = str_hkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_scopedName = str_hkbRadialSelectorGenerator_2;
	hkbRadialSelectorGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRadialSelectorGenerator;
	hkbRadialSelectorGeneratorTypeInfo_m_vtable = pResult;
	hkbRadialSelectorGeneratorTypeInfo_m_size = 0xb8;
}
