// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5740  Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection.cpp:70
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbModifierGenerator(void* apThis)
{
	if (apThis)
		hkbModifierGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5760  Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection.cpp:76
namespace ns_cleanupLoadedObjecthkbModifierGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbModifierGenerator;

struct hkbModifierGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierGenerator(hkbModifierGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifierGenerator

// @f4 0x141de5770  Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection.cpp:80
namespace ns_getVtablehkbModifierGenerator {
// src: PC_PDB_2019 0x141de5770
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbModifierGenerator
{
public:
	hkbModifierGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x98];
};

void* getVtablehkbModifierGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbModifierGenerator u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbModifierGenerator

// @f4 0x142afde10  Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection.cpp:60
extern unsigned char hkbModifierGeneratorClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbModifierGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierGeneratorClass()
{
    hkClass_ctor(hkbModifierGeneratorClass, "hkbModifierGenerator", hkbGeneratorClass, 152, 0, 0, 0, 0, hkbModifierGeneratorClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afde80  Havok/behavior/behavior/classes/reflections/hkbModifierGeneratorReflection.cpp:102
extern const void* hkbModifierGeneratorTypeInfo;
extern const void* hkbModifierGeneratorTypeInfo_m_scopedName;
extern void (*hkbModifierGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbModifierGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbModifierGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierGeneratorTypeInfo_m_size;
extern char str_hkbModifierGenerator[];
extern char str_hkbModifierGenerator_2[];
void* getVtablehkbModifierGenerator();
void finishLoadedObjecthkbModifierGenerator();
void cleanupLoadedObjecthkbModifierGenerator();

void init_hkbModifierGeneratorTypeInfo()
{
	void* pResult = getVtablehkbModifierGenerator();
	hkbModifierGeneratorTypeInfo = str_hkbModifierGenerator;
	hkbModifierGeneratorTypeInfo_m_scopedName = str_hkbModifierGenerator_2;
	hkbModifierGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifierGenerator;
	hkbModifierGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifierGenerator;
	hkbModifierGeneratorTypeInfo_m_vtable = pResult;
	hkbModifierGeneratorTypeInfo_m_size = 0x98;
}
