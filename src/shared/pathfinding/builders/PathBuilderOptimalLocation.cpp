// Functions of shared/pathfinding/builders/PathBuilderOptimalLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/IPathBuilderFactoryBase.h"

// @f4 0x1407a6390  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestOptimalLocation {
class PathingRequestOptimalLocation;
class PathBuilderOptimalLocation
{
public:
    class PathBuilderOptimalLocationPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>)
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

template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation, PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestOptimalLocation

// @f4 0x1407a64c0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestOptimalLocation {
// Deleting destructor of the auto-registering path builder factory for optimal-location pathing requests: resets the
// object to the base factory and frees it when asked to.

class PathingRequestOptimalLocation;  // src: RTTI

class PathBuilderOptimalLocation  // src: RTTI
{
public:
	class PathBuilderOptimalLocationPath;
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase  // src: RTTI
{
public:
	AutoRegisterPathBuilderFactory() {}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AutoRegisterPathBuilderFactory<PathingRequestOptimalLocation,
                                       PathBuilderOptimalLocation::PathBuilderOptimalLocationPath>::
	AutoRegisterPathBuilderFactory();
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestOptimalLocation

// @f4 0x142a66ef0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderOptimalLocation {
extern float DEG_1_PathBuilderOptimalLocation;
extern float DEG_15_PathBuilderOptimalLocation;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderOptimalLocation()
{
    DEG_15_PathBuilderOptimalLocation = DEG_1_PathBuilderOptimalLocation * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderOptimalLocation

// @f4 0x142a66f10  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathBuilderOptimalLocation;
extern float DEG_1_PathBuilderOptimalLocation;

void init_DEG_1_PathBuilderOptimalLocation()
{
    DEG_1_PathBuilderOptimalLocation = DEG_TO_RAD_PathBuilderOptimalLocation;
}

// @f4 0x142a66f30  shared/pathfinding/builders/PathBuilderOptimalLocation.cpp:36
namespace ns_init_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath {
extern char PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;
int PathingRequestOptimalLocation_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestOptimalLocation(void* apThis, int aiValue);
void atexit_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestOptimalLocation(&PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath, PathingRequestOptimalLocation_GetClassType());
	atexit_atonexit(atexit_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath);
}
}   // namespace ns_init_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath

// @f4 0x142a66f60  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathBuilderOptimalLocation;
extern float fMaxAngleToConsiderForwardC_PathBuilderOptimalLocation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderOptimalLocation()
{
    fMaxAngleToConsiderForwardC_PathBuilderOptimalLocation = DEG_15_PathBuilderOptimalLocation;
}

// @f4 0x142a66f80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderOptimalLocation {
extern float DEG_1_PathBuilderOptimalLocation;
extern float fSmallAngleS_PathBuilderOptimalLocation;

void init_Movement_Constants_fSmallAngleS_PathBuilderOptimalLocation()
{
    fSmallAngleS_PathBuilderOptimalLocation = DEG_1_PathBuilderOptimalLocation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderOptimalLocation

// @f4 0x142a66fa0  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathBuilderOptimalLocation;
extern float fSmallAngleSpeedS_PathBuilderOptimalLocation;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderOptimalLocation()
{
    fSmallAngleSpeedS_PathBuilderOptimalLocation = DEG_1_PathBuilderOptimalLocation;
}

// @f4 0x142bbe800
namespace ns_atexit_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;

void atexit_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath()
{
    PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath
