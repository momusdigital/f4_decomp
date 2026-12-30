// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4140  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:80
namespace ns_finishLoadedObjecthkbGeneratorTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbGeneratorTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbGeneratorTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbGeneratorTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbGeneratorTransitionEffectInternalState

// @f4 0x141de4160  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:86
namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGeneratorTransitionEffectInternalState;

struct hkbGeneratorTransitionEffectInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState(hkbGeneratorTransitionEffectInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState

// @f4 0x141de4170  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:90
extern unsigned char hkbGeneratorTransitionEffectInternalState_vftable[];

void* getVtablehkbGeneratorTransitionEffectInternalState()
{
    return hkbGeneratorTransitionEffectInternalState_vftable;
}

// @f4 0x141de4180  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectInternalState.h:29
namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbGeneratorTransitionEffectInternalState;

struct hkbGeneratorTransitionEffectInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbGeneratorTransitionEffectInternalState_vftable[];

hkbGeneratorTransitionEffectInternalState* hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag(hkbGeneratorTransitionEffectInternalState* apArg1)
{
    apArg1->m0 = hkbGeneratorTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGeneratorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4190  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectInternalState.h:24
class hkbGeneratorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGeneratorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142afc900  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:70
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGeneratorTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectInternalStateClass, "hkbGeneratorTransitionEffectInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbGeneratorTransitionEffectInternalStateClass_Members, 10, 0, 0, 0, 1);
}

// @f4 0x142afc970  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:48
extern void* hkbTransitionEffectSelfTransitionModeEnum;
extern void* hkbGeneratorTransitionEffectStageEnum;
extern void* hkbGeneratorTransitionEffectToGeneratorStateEnum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_4_m_enum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_6_m_enum;
extern void* hkbGeneratorTransitionEffectInternalStateClass_Members_9_m_enum;

void* init_hkbGeneratorTransitionEffectInternalStateClass_Members()
{
    hkbGeneratorTransitionEffectInternalStateClass_Members_4_m_enum = hkbGeneratorTransitionEffectToGeneratorStateEnum;
    hkbGeneratorTransitionEffectInternalStateClass_Members_6_m_enum = hkbTransitionEffectSelfTransitionModeEnum;
    hkbGeneratorTransitionEffectInternalStateClass_Members_9_m_enum = hkbGeneratorTransitionEffectStageEnum;
    return hkbGeneratorTransitionEffectStageEnum;
}

// @f4 0x142afc9a0  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectInternalStateReflection.cpp:112
namespace ns_init_hkbGeneratorTransitionEffectInternalStateTypeInfo {
extern uint64_t hkbGeneratorTransitionEffectInternalStateTypeInfo_m_size;
extern const char* hkbGeneratorTransitionEffectInternalStateTypeInfo;
extern void* hkbGeneratorTransitionEffectInternalStateTypeInfo_m_vtable;
extern const char* hkbGeneratorTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void (*hkbGeneratorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGeneratorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbGeneratorTransitionEffectInternalState();
void finishLoadedObjecthkbGeneratorTransitionEffectInternalState();
void cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState();

// Fills a global class descriptor record.
void init_hkbGeneratorTransitionEffectInternalStateTypeInfo()
{
    void* parent = getVtablehkbGeneratorTransitionEffectInternalState();
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_size = 0x28;
    hkbGeneratorTransitionEffectInternalStateTypeInfo = "hkbGeneratorTransitionEffectInternalState";
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbGeneratorTransitionEffectInternalState";
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGeneratorTransitionEffectInternalState;
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGeneratorTransitionEffectInternalState;
    hkbGeneratorTransitionEffectInternalStateTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbGeneratorTransitionEffectInternalStateTypeInfo
