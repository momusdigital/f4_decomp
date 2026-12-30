// Functions of Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de1b90  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:226
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbDockingGenerator(void* apThis)
{
	if (apThis)
		hkbDockingGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de1bb0  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:232
namespace ns_cleanupLoadedObjecthkbDockingGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbDockingGenerator;

struct hkbDockingGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDockingGenerator(hkbDockingGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDockingGenerator

// @f4 0x141de1bc0  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:236
namespace ns_getVtablehkbDockingGenerator {
// src: PC_PDB_2019 0x141de1bc0


class hkbDockingGenerator
{
public:
    hkbDockingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbDockingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbDockingGenerator u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbDockingGenerator

// @f4 0x142afb4c0  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:167
extern uint64_t hkbDockingGeneratorBlendTypeEnum;
extern uint64_t hkbDockingGenerator_Members_3_m_enum;
extern uint64_t hkbDockingGeneratorDockingFlagBitsEnum;
extern uint64_t hkbDockingGenerator_Members_4_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbDockingGenerator_Members() {
    hkbDockingGenerator_Members_3_m_enum = hkbDockingGeneratorBlendTypeEnum;
    hkbDockingGenerator_Members_4_m_enum = hkbDockingGeneratorDockingFlagBitsEnum;
}

// @f4 0x142afb4e0  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:216
extern unsigned char hkbDockingGeneratorEnums[];
extern const char hkbDockingGenerator_Default[];
extern unsigned char hkbDockingGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbDockingGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbDockingGeneratorClass()
{
    hkClass_ctor(hkbDockingGeneratorClass, "hkbDockingGenerator", hkbGeneratorClass, 224, 0, 0, hkbDockingGeneratorEnums, 2, hkbDockingGenerator_Members, 12, hkbDockingGenerator_Default, 0, 0, 1);
}

// @f4 0x142afb560  Havok/behavior/behavior/classes/reflections/hkbDockingGeneratorReflection.cpp:258
extern const void* hkbDockingGeneratorTypeInfo;
extern const void* hkbDockingGeneratorTypeInfo_m_scopedName;
extern void (*hkbDockingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbDockingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbDockingGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbDockingGeneratorTypeInfo_m_size;
extern char str_hkbDockingGenerator[];
extern char str_hkbDockingGenerator_2[];
void* getVtablehkbDockingGenerator();
void finishLoadedObjecthkbDockingGenerator();
void cleanupLoadedObjecthkbDockingGenerator();

void init_hkbDockingGeneratorTypeInfo()
{
	void* pResult = getVtablehkbDockingGenerator();
	hkbDockingGeneratorTypeInfo = str_hkbDockingGenerator;
	hkbDockingGeneratorTypeInfo_m_scopedName = str_hkbDockingGenerator_2;
	hkbDockingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDockingGenerator;
	hkbDockingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDockingGenerator;
	hkbDockingGeneratorTypeInfo_m_vtable = pResult;
	hkbDockingGeneratorTypeInfo_m_size = 0xe0;
}
