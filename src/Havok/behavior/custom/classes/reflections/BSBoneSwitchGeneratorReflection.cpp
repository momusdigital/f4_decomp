// Functions of Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0aa0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection.cpp:90
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSBoneSwitchGenerator(void* apThis)
{
	if (apThis)
		BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df0ac0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection.cpp:96
namespace ns_cleanupLoadedObjectBSBoneSwitchGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSBoneSwitchGenerator;

struct BSBoneSwitchGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSBoneSwitchGenerator(BSBoneSwitchGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSBoneSwitchGenerator

// @f4 0x141df0ad0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection.cpp:100
namespace ns_getVtableBSBoneSwitchGenerator {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xa8];
};

void BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBoneSwitchGenerator()
{
    Result u;
    BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSBoneSwitchGenerator

// @f4 0x142b063c0  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection.cpp:80
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BSBoneSwitchGeneratorClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSBoneSwitchGeneratorClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_BSBoneSwitchGeneratorClass()
{
    hkClass_ctor(BSBoneSwitchGeneratorClass, "BSBoneSwitchGenerator", hkbGeneratorClass, 0xb0,
                  0, 0, 0, 0, BSBoneSwitchGeneratorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b06430  Havok/behavior/custom/classes/reflections/BSBoneSwitchGeneratorReflection.cpp:122
extern const void* BSBoneSwitchGeneratorTypeInfo;
extern const void* BSBoneSwitchGeneratorTypeInfo_m_scopedName;
extern void (*BSBoneSwitchGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSBoneSwitchGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSBoneSwitchGeneratorTypeInfo_m_vtable;
extern unsigned __int64 BSBoneSwitchGeneratorTypeInfo_m_size;
extern char str_BSBoneSwitchGenerator[];
extern char str_BSBoneSwitchGenerator_2[];
void* getVtableBSBoneSwitchGenerator();
void finishLoadedObjectBSBoneSwitchGenerator();
void cleanupLoadedObjectBSBoneSwitchGenerator();

void init_BSBoneSwitchGeneratorTypeInfo()
{
	void* pResult = getVtableBSBoneSwitchGenerator();
	BSBoneSwitchGeneratorTypeInfo = str_BSBoneSwitchGenerator;
	BSBoneSwitchGeneratorTypeInfo_m_scopedName = str_BSBoneSwitchGenerator_2;
	BSBoneSwitchGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSBoneSwitchGenerator;
	BSBoneSwitchGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSBoneSwitchGenerator;
	BSBoneSwitchGeneratorTypeInfo_m_vtable = pResult;
	BSBoneSwitchGeneratorTypeInfo_m_size = 0xb0;
}
