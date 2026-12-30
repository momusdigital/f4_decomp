// Functions of Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6da0  Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection.cpp:155
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbScriptGenerator(void* apThis)
{
	if (apThis)
		hkbScriptGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de6dc0  Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection.cpp:161
namespace ns_cleanupLoadedObjecthkbScriptGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbScriptGenerator;

struct hkbScriptGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbScriptGenerator(hkbScriptGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbScriptGenerator

// @f4 0x141de6dd0  Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection.cpp:165
namespace ns_getVtablehkbScriptGenerator {
// src: REASONED 0x141de6dd0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbScriptGenerator
{
public:
	hkbScriptGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbScriptGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbScriptGenerator u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbScriptGenerator

// @f4 0x142afefd0  Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection.cpp:145
extern unsigned char hkbScriptGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbScriptGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbScriptGeneratorClass()
{
    hkClass_ctor(hkbScriptGeneratorClass, "hkbScriptGenerator", hkbGeneratorClass, 208, 0, 0, 0, 0, hkbScriptGenerator_Members, 12, 0, 0, 0, 0);
}

// @f4 0x142aff040  Havok/behavior/behavior/classes/reflections/hkbScriptGeneratorReflection.cpp:187
extern const void* hkbScriptGeneratorTypeInfo;
extern const void* hkbScriptGeneratorTypeInfo_m_scopedName;
extern void (*hkbScriptGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbScriptGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbScriptGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbScriptGeneratorTypeInfo_m_size;
extern char str_hkbScriptGenerator[];
extern char str_hkbScriptGenerator_2[];
void* getVtablehkbScriptGenerator();
void finishLoadedObjecthkbScriptGenerator();
void cleanupLoadedObjecthkbScriptGenerator();

void init_hkbScriptGeneratorTypeInfo()
{
	void* pResult = getVtablehkbScriptGenerator();
	hkbScriptGeneratorTypeInfo = str_hkbScriptGenerator;
	hkbScriptGeneratorTypeInfo_m_scopedName = str_hkbScriptGenerator_2;
	hkbScriptGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbScriptGenerator;
	hkbScriptGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbScriptGenerator;
	hkbScriptGeneratorTypeInfo_m_vtable = pResult;
	hkbScriptGeneratorTypeInfo_m_size = 0xd0;
}
