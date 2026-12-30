// Functions of Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5c10  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:124
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbParametricMotionGenerator(void* apThis)
{
	if (apThis)
		hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5c30  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:130
namespace ns_cleanupLoadedObjecthkbParametricMotionGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbParametricMotionGenerator;

struct hkbParametricMotionGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParametricMotionGenerator(hkbParametricMotionGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbParametricMotionGenerator

// @f4 0x141de5c40  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:134
namespace ns_getVtablehkbParametricMotionGenerator {
void hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkbParametricMotionGenerator()
{
    uint8_t u[0xF0];
    hkbParametricMotionGenerator_ctor_hkFinishLoadedObjectFlag(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbParametricMotionGenerator

// @f4 0x142afe2f0  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:71
extern uint64_t hkbParametricMotionGeneratorMotionSpaceTypeEnum;
extern uint64_t hkbParametricMotionGenerator_Members_0_m_enum;

void init_hkbParametricMotionGenerator_Members()
{
    hkbParametricMotionGenerator_Members_0_m_enum = hkbParametricMotionGeneratorMotionSpaceTypeEnum;
}

// @f4 0x142afe300  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:114
extern unsigned char hkbParametricMotionGenerator_Default[];
extern unsigned char hkbParametricMotionGeneratorEnums[];
extern unsigned char hkbParametricMotionGenerator_Members[];
extern unsigned char hkbProceduralBlenderGeneratorClass[];
extern unsigned char hkbParametricMotionGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbParametricMotionGeneratorClass()
{
    hkClass_ctor(hkbParametricMotionGeneratorClass, "hkbParametricMotionGenerator", hkbProceduralBlenderGeneratorClass, 240, 0, 0, hkbParametricMotionGeneratorEnums, 1, hkbParametricMotionGenerator_Members, 7, hkbParametricMotionGenerator_Default, 0, 0, 2);
}

// @f4 0x142afe380  Havok/behavior/behavior/classes/reflections/hkbParametricMotionGeneratorReflection.cpp:156
namespace ns_init_hkbParametricMotionGeneratorTypeInfo {
extern const void* hkbParametricMotionGeneratorTypeInfo;
extern const void* hkbParametricMotionGeneratorTypeInfo_m_scopedName;
extern void (*hkbParametricMotionGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbParametricMotionGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbParametricMotionGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbParametricMotionGeneratorTypeInfo_m_size;
extern char str_hkbParametricMotionGenerator[];
extern char str_hkbParametricMotionGenerator_2[];
void* getVtablehkbParametricMotionGenerator();
void finishLoadedObjecthkbParametricMotionGenerator();
void cleanupLoadedObjecthkbParametricMotionGenerator();

void init_hkbParametricMotionGeneratorTypeInfo()
{
	void* pResult = getVtablehkbParametricMotionGenerator();
	hkbParametricMotionGeneratorTypeInfo = str_hkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_scopedName = str_hkbParametricMotionGenerator_2;
	hkbParametricMotionGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbParametricMotionGenerator;
	hkbParametricMotionGeneratorTypeInfo_m_vtable = pResult;
	hkbParametricMotionGeneratorTypeInfo_m_size = 0xf0;
}
}   // namespace ns_init_hkbParametricMotionGeneratorTypeInfo
