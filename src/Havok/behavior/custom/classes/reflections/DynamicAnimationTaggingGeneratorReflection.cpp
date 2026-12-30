// Functions of Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df30d0  Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection.cpp:99
// Same code as 0x1414d8440 (matched). Original name unknown.

void DynamicAnimationTaggingGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectDynamicAnimationTaggingGenerator(void* apThis)
{
	if (apThis)
		DynamicAnimationTaggingGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df30f0  Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection.cpp:105
namespace ns_cleanupLoadedObjectDynamicAnimationTaggingGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct DynamicAnimationTaggingGenerator;

struct DynamicAnimationTaggingGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjectDynamicAnimationTaggingGenerator(DynamicAnimationTaggingGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectDynamicAnimationTaggingGenerator

// @f4 0x141df3100  Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection.cpp:109
namespace ns_getVtableDynamicAnimationTaggingGenerator {
// src: PC_PDB_2019 0x141df3100


class DynamicAnimationTaggingGenerator
{
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xa0];
};

void* getVtableDynamicAnimationTaggingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    DynamicAnimationTaggingGenerator u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtableDynamicAnimationTaggingGenerator

// @f4 0x142b093a0  Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection.cpp:89
extern char DynamicAnimationTaggingGeneratorClass[];
extern char str_DynamicAnimationTaggingGenerator[];
extern char hkbGeneratorClass[];
extern char DynamicAnimationTaggingGeneratorClass_Members[];
extern char DynamicAnimationTaggingGenerator_Default[];
void hkClass_ctor(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, void*, unsigned __int64, unsigned int, unsigned int);

void init_DynamicAnimationTaggingGeneratorClass()
{
	hkClass_ctor(DynamicAnimationTaggingGeneratorClass, str_DynamicAnimationTaggingGenerator, hkbGeneratorClass, 0xa0, 0, 0, 0, 0, DynamicAnimationTaggingGeneratorClass_Members, 1, DynamicAnimationTaggingGenerator_Default, 0, 0, 1);
}

// @f4 0x142b09410  Havok/behavior/custom/classes/reflections/DynamicAnimationTaggingGeneratorReflection.cpp:131
extern const void* DynamicAnimationTaggingGeneratorTypeInfo;
extern const void* DynamicAnimationTaggingGeneratorTypeInfo_m_scopedName;
extern void (*DynamicAnimationTaggingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*DynamicAnimationTaggingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* DynamicAnimationTaggingGeneratorTypeInfo_m_vtable;
extern unsigned __int64 DynamicAnimationTaggingGeneratorTypeInfo_m_size;
extern char str_DynamicAnimationTaggingGenerator[];
extern char str_DynamicAnimationTaggingGenerator_2[];
void* getVtableDynamicAnimationTaggingGenerator();
void finishLoadedObjectDynamicAnimationTaggingGenerator();
void cleanupLoadedObjectDynamicAnimationTaggingGenerator();

void init_DynamicAnimationTaggingGeneratorTypeInfo()
{
	void* pResult = getVtableDynamicAnimationTaggingGenerator();
	DynamicAnimationTaggingGeneratorTypeInfo = str_DynamicAnimationTaggingGenerator;
	DynamicAnimationTaggingGeneratorTypeInfo_m_scopedName = str_DynamicAnimationTaggingGenerator_2;
	DynamicAnimationTaggingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectDynamicAnimationTaggingGenerator;
	DynamicAnimationTaggingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectDynamicAnimationTaggingGenerator;
	DynamicAnimationTaggingGeneratorTypeInfo_m_vtable = pResult;
	DynamicAnimationTaggingGeneratorTypeInfo_m_size = 0xa0;
}
