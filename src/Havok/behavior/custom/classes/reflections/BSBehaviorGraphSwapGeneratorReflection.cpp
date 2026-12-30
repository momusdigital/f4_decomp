// Functions of Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df09b0  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:92
namespace ns_BSBehaviorGraphSwapGenerator_staticClass {
extern char BSBehaviorGraphSwapGeneratorClass;

class BGSProcedureRangeExecState
{
public:
    const void* BSBehaviorGraphSwapGenerator_staticClass() const;
};

const void* BGSProcedureRangeExecState::BSBehaviorGraphSwapGenerator_staticClass() const
{
    return &BSBehaviorGraphSwapGeneratorClass;
}
}   // namespace ns_BSBehaviorGraphSwapGenerator_staticClass

// @f4 0x141df09c0  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:99
// src: reasoned — in-place construction wrapper for the behaviour-graph swap
// generator: it only builds the object when a destination block was supplied,
// otherwise it does nothing. BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag is the constructor that fills the
// block in place and hands it back.
void *BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(void *object, int mode);

void finishLoadedObjectBSBehaviorGraphSwapGenerator(void *object, int mode)
{
    if (object != nullptr)
        BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(object, mode);
}

// @f4 0x141df09e0  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:105
namespace ns_cleanupLoadedObjectBSBehaviorGraphSwapGenerator {
struct BSBehaviorGraphSwapGenerator
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSBehaviorGraphSwapGenerator();
};

// Calls virtual function 0 with 0.
void BSBehaviorGraphSwapGenerator::cleanupLoadedObjectBSBehaviorGraphSwapGenerator()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjectBSBehaviorGraphSwapGenerator

// @f4 0x141df09f0  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:109
namespace ns_getVtableBSBehaviorGraphSwapGenerator {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSBehaviorGraphSwapGenerator()
{
    Result u;
    BSBehaviorGraphSwapGenerator_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtableBSBehaviorGraphSwapGenerator

// @f4 0x142b06220  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:89
struct HavokClass;

extern HavokClass BSBehaviorGraphSwapGeneratorClass;
extern HavokClass hkbGeneratorClass;
extern uint8_t BSBehaviorGraphSwapGeneratorClass_Members;
extern uint8_t BSBehaviorGraphSwapGenerator_Default;

void hkClass_ctor(HavokClass* klass, const char* name, const HavokClass* parent, uint32_t size,
                   const void* interfaces, uint32_t interfaceCount, const void* enums, uint32_t enumCount,
                   const void* members, uint32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// Sets up the reflection class of BSBehaviorGraphSwapGenerator.
void init_BSBehaviorGraphSwapGeneratorClass()
{
    hkClass_ctor(&BSBehaviorGraphSwapGeneratorClass, "BSBehaviorGraphSwapGenerator", &hkbGeneratorClass, 0xa0, nullptr, 0, nullptr, 0,
                  &BSBehaviorGraphSwapGeneratorClass_Members, 1, &BSBehaviorGraphSwapGenerator_Default, nullptr, 0, 1);
}

// @f4 0x142b06290  Havok/behavior/custom/classes/reflections/BSBehaviorGraphSwapGeneratorReflection.cpp:131
extern const void* BSBehaviorGraphSwapGeneratorTypeInfo;
extern const void* BSBehaviorGraphSwapGeneratorTypeInfo_m_scopedName;
extern void (*BSBehaviorGraphSwapGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSBehaviorGraphSwapGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSBehaviorGraphSwapGeneratorTypeInfo_m_vtable;
extern unsigned __int64 BSBehaviorGraphSwapGeneratorTypeInfo_m_size;
extern char str_BSBehaviorGraphSwapGenerator[];
extern char str_BSBehaviorGraphSwapGenerator_2[];
void* getVtableBSBehaviorGraphSwapGenerator();
void finishLoadedObjectBSBehaviorGraphSwapGenerator();
void cleanupLoadedObjectBSBehaviorGraphSwapGenerator();

void init_BSBehaviorGraphSwapGeneratorTypeInfo()
{
	void* pResult = getVtableBSBehaviorGraphSwapGenerator();
	BSBehaviorGraphSwapGeneratorTypeInfo = str_BSBehaviorGraphSwapGenerator;
	BSBehaviorGraphSwapGeneratorTypeInfo_m_scopedName = str_BSBehaviorGraphSwapGenerator_2;
	BSBehaviorGraphSwapGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSBehaviorGraphSwapGenerator;
	BSBehaviorGraphSwapGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSBehaviorGraphSwapGenerator;
	BSBehaviorGraphSwapGeneratorTypeInfo_m_vtable = pResult;
	BSBehaviorGraphSwapGeneratorTypeInfo_m_size = 0xa0;
}
