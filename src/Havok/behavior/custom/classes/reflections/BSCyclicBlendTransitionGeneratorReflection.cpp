// Functions of Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0f60  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:216
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSCyclicBlendTransitionGenerator(void* apThis)
{
	if (apThis)
		BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df0f80  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:222
namespace ns_cleanupLoadedObjectBSCyclicBlendTransitionGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSCyclicBlendTransitionGenerator;

struct BSCyclicBlendTransitionGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSCyclicBlendTransitionGenerator(BSCyclicBlendTransitionGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSCyclicBlendTransitionGenerator

// @f4 0x141df0f90  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:226
namespace ns_getVtableBSCyclicBlendTransitionGenerator {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x118];
};

void BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSCyclicBlendTransitionGenerator()
{
    Result u;
    BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSCyclicBlendTransitionGenerator

// @f4 0x142b069c0  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:163
extern void* hkbBlendCurveUtilsBlendCurveEnum;
extern void* BSCyclicBlendTransitionGenerator_Members_7_m_enum;

void* init_BSCyclicBlendTransitionGenerator_Members()
{
    BSCyclicBlendTransitionGenerator_Members_7_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
    return hkbBlendCurveUtilsBlendCurveEnum;
}

// @f4 0x142b069d0  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:206
extern unsigned char BSCyclicBlendTransitionGeneratorEnums[];
extern unsigned char BSCyclicBlendTransitionGenerator_Default[];
extern unsigned char BSCyclicBlendTransitionGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSCyclicBlendTransitionGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSCyclicBlendTransitionGeneratorClass()
{
    hkClass_ctor(BSCyclicBlendTransitionGeneratorClass, "BSCyclicBlendTransitionGenerator", hkbGeneratorClass, 288, 0, 0, BSCyclicBlendTransitionGeneratorEnums, 1, BSCyclicBlendTransitionGenerator_Members, 12, BSCyclicBlendTransitionGenerator_Default, 0, 0, 1);
}

// @f4 0x142b06a50  Havok/behavior/custom/classes/reflections/BSCyclicBlendTransitionGeneratorReflection.cpp:248
extern const void* BSCyclicBlendTransitionGeneratorTypeInfo;
extern const void* BSCyclicBlendTransitionGeneratorTypeInfo_m_scopedName;
extern void (*BSCyclicBlendTransitionGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSCyclicBlendTransitionGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSCyclicBlendTransitionGeneratorTypeInfo_m_vtable;
extern unsigned __int64 BSCyclicBlendTransitionGeneratorTypeInfo_m_size;
extern char str_BSCyclicBlendTransitionGenerator[];
extern char str_BSCyclicBlendTransitionGenerator_2[];
void* getVtableBSCyclicBlendTransitionGenerator();
void finishLoadedObjectBSCyclicBlendTransitionGenerator();
void cleanupLoadedObjectBSCyclicBlendTransitionGenerator();

void init_BSCyclicBlendTransitionGeneratorTypeInfo()
{
	void* pResult = getVtableBSCyclicBlendTransitionGenerator();
	BSCyclicBlendTransitionGeneratorTypeInfo = str_BSCyclicBlendTransitionGenerator;
	BSCyclicBlendTransitionGeneratorTypeInfo_m_scopedName = str_BSCyclicBlendTransitionGenerator_2;
	BSCyclicBlendTransitionGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSCyclicBlendTransitionGenerator;
	BSCyclicBlendTransitionGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSCyclicBlendTransitionGenerator;
	BSCyclicBlendTransitionGeneratorTypeInfo_m_vtable = pResult;
	BSCyclicBlendTransitionGeneratorTypeInfo_m_size = 0x120;
}
