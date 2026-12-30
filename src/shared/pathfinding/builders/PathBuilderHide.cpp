// Functions of shared/pathfinding/builders/PathBuilderHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/PolymorphicObject.h"
#include "types/PathingRequestHide.h"

// @f4 0x1407a4cd0  bspathfinding/BSPathfind.h:553
class PathBuilderHide
{
public:
    class PathBuilderHidePath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestHide, PathBuilderHide::PathBuilderHidePath>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1407a4e00
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestHide {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestHide

// @f4 0x142a66d50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderHide {
extern float DEG_1_PathBuilderHide;
extern float DEG_15_PathBuilderHide;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderHide()
{
    DEG_15_PathBuilderHide = DEG_1_PathBuilderHide * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderHide

// @f4 0x142a66d70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathBuilderHide {
extern float DEG_TO_RAD_PathBuilderHide;
extern float DEG_1_PathBuilderHide;

void init_DEG_1_PathBuilderHide()
{
    DEG_1_PathBuilderHide = DEG_TO_RAD_PathBuilderHide;
}
}   // namespace ns_init_DEG_1_PathBuilderHide

// @f4 0x142a66d90  shared/pathfinding/builders/PathBuilderHide.cpp:37
namespace ns_init_PathBuilderHide_autoRegisterPathBuilderHidePath {
extern char PathBuilderHide_autoRegisterPathBuilderHidePath;
int PathingRequestHide_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestHide(void* apThis, int aiValue);
void atexit_PathBuilderHide_autoRegisterPathBuilderHidePath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderHide_autoRegisterPathBuilderHidePath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestHide(&PathBuilderHide_autoRegisterPathBuilderHidePath, PathingRequestHide_GetClassType());
	atexit_atonexit(atexit_PathBuilderHide_autoRegisterPathBuilderHidePath);
}
}   // namespace ns_init_PathBuilderHide_autoRegisterPathBuilderHidePath

// @f4 0x142a66dc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderHide {
extern float DEG_15_PathBuilderHide;
extern float fMaxAngleToConsiderForwardC_PathBuilderHide;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderHide()
{
    fMaxAngleToConsiderForwardC_PathBuilderHide = DEG_15_PathBuilderHide;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderHide

// @f4 0x142a66de0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderHide {
extern float DEG_1_PathBuilderHide;
extern float fSmallAngleS_PathBuilderHide;

void init_Movement_Constants_fSmallAngleS_PathBuilderHide()
{
    fSmallAngleS_PathBuilderHide = DEG_1_PathBuilderHide;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderHide

// @f4 0x142a66e00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderHide {
extern float DEG_1_PathBuilderHide;
extern float fSmallAngleSpeedS_PathBuilderHide;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderHide()
{
    fSmallAngleSpeedS_PathBuilderHide = DEG_1_PathBuilderHide;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderHide

// @f4 0x142bbe7e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderHide_autoRegisterPathBuilderHidePath;

void atexit_PathBuilderHide_autoRegisterPathBuilderHidePath()
{
    PathBuilderHide_autoRegisterPathBuilderHidePath = &IPathBuilderFactoryBase_vftable;
}
