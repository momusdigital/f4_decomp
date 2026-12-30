// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/MovementMessage.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/BGSSaveGameBuffer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestMultiGoal.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestStandard.h"
#include "enums/BSCRC32.h"

// @f4 0x14121eb20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatCoveredPath_ctor(char*);
void CombatPathRequestHover_ctor(char*);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x98, 0, false));
    if (result3 != 0) {
        CombatCoveredPath_ctor(result3);
        CombatPathRequestHover_ctor((result3 + 0x78));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121eb90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121ec70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint8_t CombatPathT_vftable_55[];
extern uint8_t CombatPathT_vftable_56[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatCoveredPath_ctor((uint64_t)(destination1));
    destination1[0x19] = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_55;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_56;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121ed00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121ed50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121eda0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121edf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121ee40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121ee90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121eee0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class CombatCoveredPath;
class CombatPathRequestWeightedMultiGoal;
struct GoalArrayStorage;
struct GoalArrayCount;

void CombatCoveredPath_ctor(CombatCoveredPath* path) throw();
void CombatPathRequestWeightedMultiGoal_ctor(CombatPathRequestWeightedMultiGoal* request) throw();
void BSTArrayHeapAllocator_ctor(GoalArrayStorage* storage) throw();
void BSTArrayBase_ctor(GoalArrayCount* count) throw();

class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() throw() { CombatCoveredPath_ctor(this); }
    virtual ~CombatCoveredPath();

private:
    uint32_t references;
    uint8_t coveredPathState[0x6c];
};

class CombatPathingRequest;
class CombatPathRequestWeightedMultiGoal
{
public:
    CombatPathRequestWeightedMultiGoal() throw() { CombatPathRequestWeightedMultiGoal_ctor(this); }

private:
    CombatPathingRequest* goalSource;
    void* filter;
    void* searchContext;
    void* result;
};

struct GoalArrayStorage
{
    void* entries;
    uint32_t capacity;

    GoalArrayStorage() throw() { BSTArrayHeapAllocator_ctor(this); }
};

struct GoalArrayCount
{
    uint32_t count;

    GoalArrayCount() throw() { BSTArrayBase_ctor(this); }
};

class CombatPathDestinationLocations
{
    GoalArrayStorage storage;
    GoalArrayCount length;
};

template <class Request, class Destination>
struct CombatPathComponents
{
    Request request;
    Destination destination;
};


typedef CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
                    CombatPathDestinationLocations> WeightedCoveredPath;

WeightedCoveredPath* BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WeightedCoveredPath), 0, false);
    return memory ? new (memory) WeightedCoveredPath : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121ef70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint8_t CombatPathT_vftable_64[];
extern uint8_t CombatPathT_vftable_65[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor(uint64_t);
void CombatPathRequestWeightedMultiGoal_ctor(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xe8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatCoveredPath_ctor((uint64_t)(destination1));
    CombatPathRequestWeightedMultiGoal_ctor((uint64_t)(destination1 + 0x19));
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_64;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_65;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f000  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;





void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_17(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_17(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor

// @f4 0x14121f050  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicy {
    CombatPathingRequest* pRequest;
public:
    CombatPathingGoalPolicy() : pRequest(0) {}
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
    NiPoint3 Location;
    float fMinDistance;
public:
    CombatPathingGoalPolicyRetreat() : Location(NiPoint3_ZERO), fMinDistance(0) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

class CombatPathDestinationNone {};

typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> RetreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14121f050
CombatObjectBase* BSTDerivedCreator<RetreatPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RetreatPath), 0, false);
    return new (storage) RetreatPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x14121f140  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121f190  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;





void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x68, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121f1e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121f230  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


class CombatPathRequestFlyingAttack;



void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121f280  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestHover(void* memory);  // CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestHover(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121f2d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestLanding(void* memory);  // CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestLanding(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121f320  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void* memory);  // CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121f370  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {

// A 0x98-byte object built in place by CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs.
struct CombatObjectBase
{
    uint8_t contents[0x98];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateObject(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates and constructs a managed object; returns null when the allocation fails.
CombatObjectBase* BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    void* memory = AllocateObject(sizeof(CombatObjectBase));
    return memory ? CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f3c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;





void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestOrbit(void* memory);  // CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestOrbit(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121f410  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern long NiRefObject_ms_uiObjects;

// The engine heap, set up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: modding community (NiPoint3)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

// Four bounds that start at the lowest float.
struct CombatPathBounds {
    CombatPathBounds()
        : minX(-3.402823466e+38f), minY(-3.402823466e+38f), maxX(-3.402823466e+38f), maxY(-3.402823466e+38f)
    {
    }

    float minX;
    float minY;
    float maxX;
    float maxY;
};

extern NiPoint3 NiPoint3_ZERO;
extern float CombatPath_DEFAULT_RADIUS;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* block);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

// A counted reference to an engine object.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object)
    {
        if (object) {
            _InterlockedIncrement((long*)&object->refCount);
        }
    }

    T* object;
};

// A time that starts unset.
struct CombatPathTimer {
    CombatPathTimer() : seconds(CombatPath_DEFAULT_RADIUS) {}

    float seconds;
};

// The first block of a combat path; only its first word is set up front.
struct CombatPathHeader {
    CombatPathHeader() : count(0) {}

    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject {
public:
    CombatPath()
        : spPathController_m_pObject(0), Flags_Flags(0), unk40(0), unk48(NiPoint3_ZERO)
    {
    }
    virtual ~CombatPath();

    CombatPathHeader unk10;
    CombatPathBounds unk20;
    uint64_t spPathController_m_pObject;
    uint32_t Flags_Flags;
    uint64_t unk40;
    NiPoint3 unk48;
    NiPointer<NiRefObject> unk58;
    CombatPathTimer unk60;
};


// src: RTTI (CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>)
template <class Base, class Request, class Destination>
class CombatPathT : public Base {
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> RotateCombatPath;

RotateCombatPath* BSTDerivedCreator_Create_CombatPathRequestRotatePath()
{
    return new RotateCombatPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121f4f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121f540  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard,
// CombatPathDestinationLocation>, CombatObjectBase>::Create
// Virtual slot 1 of the creator the pack names from the executable's type
// information.  src: RTTI
//
// The created object is taken out of the memory manager's own block and built in
// place: the reference-counted root, then the path, then the specialised derived
// class.  A failed allocation yields nothing.

// Named by the creator's type: CombatObjectBase is the base it deals in, and the two
// arguments specialise the path.  Only the names are evidence here.

extern long NiRefObject_ms_uiObjects;  // live reference-counted objects

// Reference-counted root; every construction counts itself.
class NiRefObject
{
public:
    __forceinline NiRefObject()
    {
        referenceCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

    uint32_t referenceCount;  // 0x08
};

// What the path's floats start at: data globals, so each one is read from memory
// rather than written as a literal of its own.
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

// The path's first words, built as an object of its own so its initialisation
// happens once the path answers as itself.  Only its first word is written while
// the object is built; the rest of the space is left as it was found.
class CombatPathHead
{
public:
    __forceinline CombatPathHead()
    {
        field10 = 0;
    }

    uint32_t field10;     // 0x00
    uint32_t gap04[3];    // 0x04  left alone while the object is built
};

// The path's four pattern words.  Nothing here says what the pattern means, only
// that these four are written first and all to the same value.
class AITimer
{
public:
    __forceinline AITimer()
    {
        field20[0] = 0xff7fffff;
        field20[1] = 0xff7fffff;
        field20[2] = 0xff7fffff;
        field20[3] = 0xff7fffff;
    }

    uint32_t field20[4];  // 0x00
};

// The path's cleared words, written after the pattern ones.
class CombatPathCleared
{
public:
    __forceinline CombatPathCleared()
    {
        field30 = 0;
        field38 = 0;
        field40 = 0;
    }

    uint64_t field30;     // 0x00
    uint32_t field38;     // 0x08
    uint64_t field40;     // 0x10  padded out to the floats
};

// The path's float fields and the space between them, read from the defaults the
// path starts with.  The last of them comes from elsewhere, so it is not part of
// the same set of reads.
class CombatPathFloats
{
public:
    __forceinline CombatPathFloats()
    {
        value48 = NiPoint3_ZERO;
        value4c = NiPoint3_ZERO_y;
        value50 = NiPoint3_ZERO_z;
        field58 = 0;
        value60 = CombatPath_DEFAULT_RADIUS;
    }

    float value48;        // 0x00
    float value4c;        // 0x04
    float value50;        // 0x08
    uint32_t gap0c;       // 0x0c
    uint64_t field58;     // 0x10
    float value60;        // 0x18
};

// The path being built: the reference-counted root, then the path's own fields in
// the groups the game initialises them in.
class CombatPath : public NiRefObject
{
public:
    __forceinline CombatPath()
        : NiRefObject()
    {
    }

    virtual ~CombatPath();

    CombatPathHead head;        // 0x10
    AITimer pattern;  // 0x20
    CombatPathCleared cleared;  // 0x30
    CombatPathFloats floats;    // 0x48
};

// The object this creator makes: a path specialised by a request and a destination.
template <class Path, class Request, class Destination>
class CombatPathT : public Path
{
public:
    __forceinline CombatPathT()
        : Path()
    {
    }

    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>
    SpecialisedPath;

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern uint32_t MemoryManager_Instance_uiinitFence;       // its readiness state

// Brings the memory manager up, once, and marks that state ready.
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual ~BSTDerivedCreator();

    // The object is handed out as itself: nothing here converts it to the base the
    // creator names, so the pointer the block came back as is the pointer returned.
    virtual Derived* Create();
};

template <>
SpecialisedPath* BSTDerivedCreator<SpecialisedPath, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(SpecialisedPath), 0, false);

    SpecialisedPath* created;
    if (memory != 0) {
        created = new (memory) SpecialisedPath;
    } else {
        created = 0;
    }

    return created;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121f620  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121f670  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequestStandard;
template<class Request> class CombatPathRequest {
    NiPointer<Request> spRequest;
};
class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {};

extern float CombatPath_DEFAULT_RADIUS;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
class TESForm;
class BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
public:
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
};
class CombatPathDestinationLocation {
    BGSWorldLocation Location;
    float fRadius;
public:
    CombatPathDestinationLocation() : fRadius(CombatPath_DEFAULT_RADIUS) {}
};
typedef CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> StraightPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14121f670
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<StraightPath, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14121f750  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x14121f7a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;



void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f7f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPathingGoalPolicyFollow;



template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121f840  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed





template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x14121f890  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatApproachTargetPathController {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    CombatPathController* path;
};

// Moves a combat actor toward its target.  src: RTTI (vtable name); layout src: reasoned
class CombatApproachTargetPathController : public CombatPathController {
public:
    CombatApproachTargetPathController()
    {
    }
    ~CombatApproachTargetPathController();

    Counter state;
    uint8_t unknown1c[0x10];
    AITimer distance;
    Counter count;
};

// Allocates and constructs a new CombatApproachTargetPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(CombatApproachTargetPathController)
    return memory ? new (memory) CombatApproachTargetPathController : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatApproachTargetPathController

// @f4 0x14121f920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatFollowTargetPathController {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;


extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() : v10(0) {}
    void* v10;
    virtual ~CombatObjectBase() throw();
};

struct Follow
{
    Follow() throw() : v18(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f), v28(0), v30(0) {}
    uint32_t v18;
    uint32_t pad1c;
    float minA;
    float minB;
    void* v28;
    uint32_t v30;
};

// src: RTTI (vtable ??_7CombatFollowTargetPathController@@6B@)
class CombatFollowTargetPathController : public CombatObjectBase
{
public:
    CombatFollowTargetPathController() {}
    virtual ~CombatFollowTargetPathController() throw();

    Follow f;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    return memory ? new (memory) CombatFollowTargetPathController() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatFollowTargetPathController

// @f4 0x14121f9b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};


// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Smooths the path of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatPathingTweener : public CombatObjectBase {
public:
    CombatPathingTweener()
    {
    }
    ~CombatPathingTweener();

    Counter state;
    uint8_t unknown14[0x1c];
};

// Allocates and constructs a new CombatPathingTweener.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatPathingTweener)
    return memory ? new (memory) CombatPathingTweener : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create

// @f4 0x14121fa20  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFollow {

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFollow

// @f4 0x14121fa30  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x250, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x258, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow

// @f4 0x1412202b0  game/ai/combat/CombatPath.h:294
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* CombatPathingRequestMultiGoal_ctor(void*);

struct CombatPathingRequest
{
    virtual void Release(int);
    long uiRefCount;
};

struct Object
{
    CombatPathingRequest* m0;
};

void* CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(Object* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1a0, 0, 0);
    CombatPathingRequest* req = (CombatPathingRequest*)mem;
    if (mem != 0)
    {
        req = (CombatPathingRequest*)CombatPathingRequestMultiGoal_ctor(mem);
    }
    CombatPathingRequest* old = apArg1->m0;
    if (req != old)
    {
        if (req != 0)
        {
            _InterlockedIncrement(&req->uiRefCount);
        }
        apArg1->m0 = req;
        if (old != 0)
        {
            if (_InterlockedDecrement(&old->uiRefCount) == 0)
            {
                old->Release(1);
            }
            return apArg1->m0;
        }
        return req;
    }
    return old;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest

// @f4 0x141220340  game/ai/combat/CombatPath.h:294
namespace ns_CombatPathRequest_CombatPathingRequestStandard_CreateRequest {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* CombatPathingRequestStandard_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, unsigned int, bool) throw();
void CombatPathingRequest_ctor(void*) throw();

static inline void* AllocMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct CombatPathingRequest {
    virtual ~CombatPathingRequest() {}
    long refCount;
};

struct CombatPathingRequestStandard : CombatPathingRequest {
};

struct SmartPtr {
    CombatPathingRequest* ptr;

    SmartPtr& operator=(CombatPathingRequest* rhs)
    {
        CombatPathingRequest* old = ptr;
        if (rhs != old)
        {
            if (rhs)
            {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct CombatPathRequest {
    SmartPtr spRequest;

    CombatPathingRequestStandard* CombatPathRequest_CombatPathingRequestStandard_CreateRequest();
};

CombatPathingRequestStandard* CombatPathRequest::CombatPathRequest_CombatPathingRequestStandard_CreateRequest()
{
    CombatPathingRequestStandard* req = (CombatPathingRequestStandard*)AllocMemory(0x168);
    if (req)
    {
        CombatPathingRequest_ctor(req);
        ((void**)req)[0] = CombatPathingRequestStandard_vftable;
    }
    else
    {
        req = nullptr;
    }
    spRequest = req;
    return (CombatPathingRequestStandard*)spRequest.ptr;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_CreateRequest

// @f4 0x141220400  game/ai/combat/CombatPath.h:317
namespace ns_CombatPathRequestAdapter_PathingRequestFly_CreateRequest {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Reference-counted object; the last reference deletes it.
struct NiRefObject
{
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    long refCount;  // 0x08
};

struct InnerObject;
struct CombatPathingRequestAdapter : NiRefObject
{
};

InnerObject* PathingRequestFly_ctor(void* memory);
CombatPathingRequestAdapter* CombatPathingRequestAdapter_ctor(void* memory, InnerObject* inner);

// Creates an inner object on the game heap.
inline InnerObject* CreateInner()
{
    void* memory = GameHeapAlloc(0x160);
    return memory ? PathingRequestFly_ctor(memory) : 0;
}

// Smart pointer to an outer object.
struct OuterObjectPtr
{
    CombatPathingRequestAdapter* object;

    OuterObjectPtr& operator=(CombatPathingRequestAdapter* other)
    {
        CombatPathingRequestAdapter* old = object;
        if (other != old)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    CombatPathingRequestAdapter* CombatPathRequestAdapter_PathingRequestFly_CreateRequest();
};

// Creates a new outer object around a new inner object, stores it here and returns it.
CombatPathingRequestAdapter* OuterObjectPtr::CombatPathRequestAdapter_PathingRequestFly_CreateRequest()
{
    void* memory = GameHeapAlloc(0x170);
    *this = memory ? CombatPathingRequestAdapter_ctor(memory, CreateInner()) : 0;
    return object;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_CreateRequest

// @f4 0x1412204f0  game/ai/combat/CombatPath.h:317
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest {
struct Object;
struct CombatPathingRequest;

struct Object
{
    CombatPathingRequest* m0;
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PathingRequestFlyAction_ctor(void*);
void* CombatPathingRequestAdapter_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void* alloc_fly_action()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* request = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x198, 0, 0);
    if (request != 0)
    {
        return PathingRequestFlyAction_ctor(request);
    }
    return request;
}

void* CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(Object* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* adapter = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x170, 0, 0);
    void* result;
    if (adapter != 0)
    {
        result = CombatPathingRequestAdapter_ctor(adapter, alloc_fly_action());
    }
    else
    {
        result = adapter;
    }
    CombatPathingRequest* oldPtr = apArg1->m0;
    if (result != oldPtr)
    {
        if (result != 0)
        {
            _InterlockedIncrement((long*)&((CombatPathingRequest*)result)->uiRefCount);
        }
        apArg1->m0 = (CombatPathingRequest*)result;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement((long*)&oldPtr->uiRefCount) == 0)
            {
                oldPtr->vf0(1);
            }
            return apArg1->m0;
        }
        return result;
    }
    return oldPtr;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest

// @f4 0x1412205e0  game/ai/combat/CombatPath.h:317
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class CombatPathingRequestAdapter
{
public:
    virtual ~CombatPathingRequestAdapter();

    volatile long refCount;     // 0x08
};

struct Inner;

Inner* PathingRequestFlyHover_ctor(void* memory) throw();
CombatPathingRequestAdapter* CombatPathingRequestAdapter_ctor(void* memory, Inner* inner) throw();

inline Inner* NewInner()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* innerMemory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x188, 0, false);
    return innerMemory ? PathingRequestFlyHover_ctor(innerMemory) : 0;
}

CombatPathingRequestAdapter* CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(CombatPathingRequestAdapter** slot)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x170, 0, false);
    CombatPathingRequestAdapter* object = memory ? CombatPathingRequestAdapter_ctor(memory, NewInner()) : 0;
    CombatPathingRequestAdapter* old = *slot;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *slot;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest

// @f4 0x1412207c0  game/ai/combat/CombatPath.h:317
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

static inline void* LocalAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class Payload;

class CombatPathingRequestAdapter
{
public:
    virtual void* Delete(uint32_t flags);   // 0x00
    volatile long refCount;                 // 0x08
};

Payload* PathingRequestFlyOrbit_ctor(void* memory) throw();
CombatPathingRequestAdapter* CombatPathingRequestAdapter_ctor(void* memory, Payload* payload) throw();

static inline CombatPathingRequestAdapter* Create(void* memory)
{
    void* payloadMemory = LocalAllocate(0x168);
    Payload* payload = payloadMemory ? PathingRequestFlyOrbit_ctor(payloadMemory) : 0;
    return CombatPathingRequestAdapter_ctor(memory, payload);
}

CombatPathingRequestAdapter* CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(CombatPathingRequestAdapter** slot)
{
    void* memory = LocalAllocate(0x170);
    CombatPathingRequestAdapter* node = memory ? Create(memory) : 0;
    CombatPathingRequestAdapter* old = *slot;
    if (node != old)
    {
        if (node)
            _InterlockedIncrement(&node->refCount);
        *slot = node;
        if (!old)
            return node;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
        return *slot;
    }
    return old;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest

// @f4 0x1412208b0  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct CombatPathingRequest {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t uiRefCount;
};

extern "C" CombatPathingRequest* __fastcall CombatPathingRequestGeneric_ctor_CombatPathUtilities(void* mem, void* a, void* b);

struct Ptr {
    CombatPathingRequest* p;
    void operator=(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->uiRefCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct Obj {
    Ptr ptr;
    uint8_t pad8[0x68];
    uint8_t end40[8];

    // src: reasoned name
    CombatPathingRequest* __fastcall InitPtr();
};

CombatPathingRequest* __fastcall Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    CombatPathingRequest* res = mem ? CombatPathingRequestGeneric_ctor_CombatPathUtilities(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow

// @f4 0x141220940  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m8; // +0x8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(&apArg1->m8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141220950  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141220960  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141220970  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141220980  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141220990  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x1412209a0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x1412209b0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1412209c0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412209d0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x1412209e0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x1412209f0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141220a00  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141220a10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141220a20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141220a30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities

// @f4 0x141220a40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_2(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_2

// @f4 0x141220a50  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(&apArg1->me0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141220a60  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141220a70  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141220a80  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141220a90  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141220aa0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141220ab0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141220ac0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141220ad0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141220ae0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141220af0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141220b00  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141220b10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141220b20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141220b30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141220b40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141220b50  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141220b60  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(&apArg1->mc0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141220b70  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141220b80  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141220b90  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141220ba0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141220bb0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141220bc0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141220bd0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x141220be0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141220bf0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141220c00  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestRotatePath {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestRotatePath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141220c10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141220c20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141220c30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141220c40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStraightPath {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStraightPath(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141220c50  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141220c60  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141220c70  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFollow(&apArg1->m88);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141220c80  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141220c90  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141220ca0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141220cb0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141220cc0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141220cd0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141220ce0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141220cf0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141220d00  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141220d10  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141220d20  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141220d30  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141220d40  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141220d50  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141220d60  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141220d70  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141220d80  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathMovementMessageEvent(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x141220da0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220dc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220de0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e00  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e20  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e40  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ea0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ec0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ee0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f00  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f20  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f40  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fa0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fe0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221000  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221020  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221040  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221060  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221080  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221100  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221120  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221140  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221160  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221180  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221200  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221220  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221240  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221260  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221280  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221300  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221320  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221340  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221360  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221380  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221400  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221420  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221440  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221460  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221480  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221500  bssystem/bstcreatefactory.h:111
struct CleanupContext;
struct ManagedObject
{
    virtual void Delete(uint32_t flags);
};

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(CleanupContext*, ManagedObject* object)
{
    if (object)
    {
        object->Delete(1);
    }
}

// @f4 0x141221520  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221540  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221560  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221580  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221600  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221620  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221640  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221660  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221680  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412216a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatApproachTargetPathController(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221700  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatFollowTargetPathController(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221720  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221740  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple3_NiPoint3()
{
}

// @f4 0x141221750  game/ai/combat/CombatPathBuilder.inl:378
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}

// @f4 0x141221780  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x1412217b0  game/ai/combat/combatpathingrequestgeneric.inl:50
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFollow(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}

// @f4 0x1412217c0  bscore/BSTArray.inl:481
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x38;
}

// @f4 0x1412217d0  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFollow {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1412217d0

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char str_CombatPathBuilderStandard[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiFirstClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiLastClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiNoneClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFollow

// @f4 0x1412218b0  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t*, const char*, uint32_t, uint32_t);
uint32_t CombatObjectBase_GenerateClassType(const char*);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow()
{
    uint32_t out1;
    uint32_t out2;
    uint32_t value1 = CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow;
    if ((value1 & 1) == 0) {
        uint32_t value3 = value1 | 1;
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow = value3;
        uint32_t value4 = CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
        uint32_t m9;
        if ((value4 & 1) == 0) {
            uint32_t value6 = value4 | 1;
            out1 = 0;
            CombatPathingGoalPolicyFollow_GetClassType_local_static_guard = value6;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&out1, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
            uint32_t value8 = out1;
            CombatPathingGoalPolicyFollow_GetClassType_uiclassType = value8;
            m9 = value8;
        } else {
            uint32_t value5 = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
            m9 = value5;
        }
        uint32_t value11 = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
        uint32_t m17;
        if ((value11 & 1) == 0) {
            uint32_t value13 = value11 | 1;
            out2 = 0;
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard = value13;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&out2, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            uint32_t value15 = out2;
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = value15;
            m17 = value15;
        } else {
            uint32_t value12 = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
            m17 = value12;
        }
        uint32_t result18 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric");
        uint32_t value19 = result18 ^ m17;
        uint32_t value20 = value19 ^ m9;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow = value20;
        return value20;
    }
    uint32_t value2 = CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow;
    return value2;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow

// @f4 0x141221990  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern uint32_t CombatPathT_local_static_guard_24;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow()
{
    if ((CombatPathT_local_static_guard_24 & 1) == 0) {
        CombatPathT_local_static_guard_24 |= 1;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t base = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141221a20  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141221ad0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141221b80  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141221c30  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack |= 1;
        if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
        }
        uint32_t value = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141221ce0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover |= 1;
        if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestHover_GetClassType_local_static_guard |= 1;
            CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
        }
        uint32_t value = CombatPathRequestHover_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141221d90  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding |= 1;
        if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
            CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
        }
        uint32_t value = CombatPathRequestLanding_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141221e40  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141221ef0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141221fa0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit |= 1;
        if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
            CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        }
        uint32_t value = CombatPathRequestOrbit_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141222050  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath |= 1;
        if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
            CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        }
        uint32_t value = CombatPathRequestRotatePath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141222100  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern const char str_CombatPathDestinationActor[];  // "CombatPathDestinationActor"
extern const char str_CombatPathRequestStandard[];  // "CombatPathRequestStandard"
extern unsigned CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern unsigned CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;

extern unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
extern unsigned int CombatSharedPathT_CombatCoveredPath_GetClassType();  // CombatSharedPathT<CombatCoveredPath>::GetClassType

// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestStandard,CombatPathDestinationActor>::GetClassType  // src: PDB 1.10.155
unsigned int CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor & 1u) == 0)
    {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor |= 1u;
        unsigned int classType;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1u;
            classType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
            CombatPathRequestStandard_GetClassType_uiclassType = classType;
        }
        else
        {
            classType = CombatPathRequestStandard_GetClassType_uiclassType;
        }
        unsigned int v1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1u;
            v1 = CombatObjectBase_GenerateClassType(str_CombatPathDestinationActor);
            CombatPathDestinationActor_GetClassType_uiclassType = v1;
        }
        else
        {
            v1 = CombatPathDestinationActor_GetClassType_uiclassType;
        }
        unsigned int result = classType ^ v1 ^ CombatSharedPathT_CombatCoveredPath_GetClassType();
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor = result;
        return result;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412221b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141222260  game/ai/combat/CombatPath.h:260
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
}

// @f4 0x141222310  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath |= 1;
        if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
            CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        }
        uint32_t value = CombatPathRequestStraightPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412223c0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPathUtilities {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal;
extern uint32_t CombatPathT_local_static_guard_22;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities()
{
    if ((CombatPathT_local_static_guard_22 & 1) == 0) {
        CombatPathT_local_static_guard_22 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities

// @f4 0x141222470  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_2 {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
extern uint32_t CombatPathT_local_static_guard_23;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_2()
{
    if ((CombatPathT_local_static_guard_23 & 1) == 0) {
        CombatPathT_local_static_guard_23 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_2

// @f4 0x141222520  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {

extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow |= 1;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t base = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x1412225b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141222660  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141222710  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412227c0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack |= 1;
        if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
        }
        uint32_t value = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141222870  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestHover;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestHover;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestHover & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestHover |= 1;
        if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestHover_GetClassType_local_static_guard |= 1;
            CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
        }
        uint32_t value = CombatPathRequestHover_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestHover = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestHover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141222920  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestLanding;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestLanding & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestLanding |= 1;
        if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
            CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
        }
        uint32_t value = CombatPathRequestLanding_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x1412229d0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141222a80  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141222b30  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestOrbit & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestOrbit |= 1;
        if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
            CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        }
        uint32_t value = CombatPathRequestOrbit_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141222be0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath |= 1;
        if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
            CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        }
        uint32_t value = CombatPathRequestRotatePath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141222c90  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatSharedPathT_CombatPath_GetClassType();

inline uint32_t GetTypeId(uint32_t& guard, uint32_t& cachedId, const char* name)
{
    if (!(guard & 1))
    {
        guard |= 1;
        cachedId = CombatObjectBase_GenerateClassType(name);
    }
    return cachedId;
}

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    if (!(CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor & 1))
    {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor |= 1;
        const uint32_t requestId = GetTypeId(CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType, "CombatPathRequestStandard");
        const uint32_t destinationId = GetTypeId(CombatPathDestinationActor_GetClassType_local_static_guard, CombatPathDestinationActor_GetClassType_uiclassType, "CombatPathDestinationActor");
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor = CombatSharedPathT_CombatPath_GetClassType() ^ destinationId ^ requestId;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141222d40  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141222df0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141222ea0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath |= 1;
        if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
            CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        }
        uint32_t value = CombatPathRequestStraightPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x141222f50  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141223000  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {

extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x1412230b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {

extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t value2 = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141223160  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141223240  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141223320  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141223400  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlyingAttack;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlyingAttack & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestFlyingAttack |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x1412234e0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestHover_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestHover_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x1412235c0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestLanding;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetTypeId(uint32_t& typeId, uint32_t& initialization, const char* typeName)
{
    if (!(initialization & 1))
    {
        initialization |= 1;
        return typeId = CombatObjectBase_GenerateClassType(typeName);
    }
    return typeId;
}

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation()
{
    if (!(CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestLanding & 1))
    {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestLanding |= 1;
        const uint32_t coveredPath = GetTypeId(CombatCoveredPath_GetClassType_uiclassType, CombatCoveredPath_GetClassType_local_static_guard, "CombatCoveredPath");
        const uint32_t landing = GetTypeId(CombatPathRequestLanding_GetClassType_uiclassType, CombatPathRequestLanding_GetClassType_local_static_guard, "CombatPathRequestLanding");
        const uint32_t destination = GetTypeId(CombatPathDestinationLocation_GetClassType_uiclassType, CombatPathDestinationLocation_GetClassType_local_static_guard, "CombatPathDestinationLocation");
        return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation = destination ^ landing ^ coveredPath;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x1412236a0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;

// Type id of the covered path object, looked up by name once.
inline uint32_t GetCoveredPathTypeID()
{
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

// Type id of the multi-goal path request, looked up by name once.
inline uint32_t GetMultiGoalRequestTypeID()
{
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

// Type id of the destination-locations path part, looked up by name once.
inline uint32_t GetDestinationLocationsTypeID()
{
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Combined type id of the covered multi-goal path, computed once from its parts.
uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations()
{
    if (!(CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations & 1)) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations = GetCoveredPathTypeID() ^ GetMultiGoalRequestTypeID() ^ GetDestinationLocationsTypeID();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141223780  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141223860  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestOrbit_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestOrbit_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestOrbit;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestOrbit & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestOrbit |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x141223940  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestRotatePath;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestRotatePath & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestRotatePath |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x141223a20  game/ai/combat/CombatPath.h:260
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
}

// @f4 0x141223b00  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141223be0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141223cc0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStraightPath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStraightPath;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStraightPath;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStraightPath & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStraightPath |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStraightPath = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStraightPath;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141223da0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141223e80  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141223f60  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow(void);

extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    if (!(CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow & 1)) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow |= 1;

        uint32_t first;
        if (!(CombatPath_GetClassType_local_static_guard & 1)) {
            CombatPath_GetClassType_local_static_guard |= 1;
            first = CombatObjectBase_GenerateClassType("CombatPath");
            CombatPath_GetClassType_uiclassType = first;
        } else {
            first = CombatPath_GetClassType_uiclassType;
        }

        uint32_t second;
        if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            second = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
            CombatPathDestinationFollowActor_GetClassType_uiclassType = second;
        } else {
            second = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        }

        uint32_t combined = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow() ^ second ^ first;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow = combined;
        return combined;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141224010  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

// Returns the combined type id of the combat path request, computed once from the three component type ids.
uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor()
{
    if (!(CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor & 1)) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor |= 1;
        uint32_t first;
        if (!(CombatPath_GetClassType_local_static_guard & 1)) {
            CombatPath_GetClassType_local_static_guard |= 1;
            first = CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        } else {
            first = CombatPath_GetClassType_uiclassType;
        }
        uint32_t second;
        if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            second = CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        } else {
            second = CombatPathRequestFlight_GetClassType_uiclassType;
        }
        if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor = CombatPathDestinationActor_GetClassType_uiclassType ^ second ^ first;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412240f0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x1412241d0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412242b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141224390  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;

inline uint32_t GetCombatPathTypeID()
{
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline uint32_t GetCombatPathRequestHoverNameID()
{
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: STRING "CombatPathRequestHover" (type id combined from the base path type, the request and the destination)
uint32_t CombatPathRequestHoverDestinationNone_GetTypeID()
{
    if (!(CombatPathT_local_static_guard_CombatPath_CombatPathRequestHover_CombatPathDestinationNone & 1)) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestHover_CombatPathDestinationNone |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone =
            GetCombatPathTypeID() ^ GetCombatPathRequestHoverNameID() ^ GetCombatPathDestinationNoneNameID();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141224470  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestLanding_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestLanding_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141224550  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141224630  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141224710  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestOrbit_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestOrbit_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412247f0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x1412248d0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412249b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x141224a90  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141224b70  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStraightPath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestStraightPath;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestStraightPath & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestStraightPath |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141224c50  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141224d30  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
extern unsigned int CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs |= 1;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141224e10  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyFollow[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyFollow);
    }
    return CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFollow |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFollow;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow

// @f4 0x141224f20  game/ai/combat/CombatPath.h:641
namespace ns_CombatPathDestinationFollowActor_GetClassType {
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard, CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern const char str_CombatPathDestinationFollowActor[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationFollowActor; caches the registered type ID.
uint32_t CombatPathDestinationFollowActor_GetClassType() {
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationFollowActor);
    }
    return CombatPathDestinationFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationFollowActor_GetClassType

// @f4 0x141224f60  game/ai/combat/CombatPath.h:554
namespace ns_CombatPathDestinationLocations_GetClassType {
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard, CombatPathDestinationLocations_GetClassType_uiclassType;
extern const char str_CombatPathDestinationLocations[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationLocations; caches the registered type ID.
uint32_t CombatPathDestinationLocations_GetClassType() {
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationLocations_GetClassType

// @f4 0x141224fa0  game/ai/combat/CombatPath.h:577
namespace ns_CombatPathDestinationRef_GetClassType {
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard, CombatPathDestinationRef_GetClassType_uiclassType;
extern const char str_CombatPathDestinationRef[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRef; caches the registered type ID.
uint32_t CombatPathDestinationRef_GetClassType() {
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRef_GetClassType

// @f4 0x141224fe0  game/ai/combat/CombatPath.h:598
namespace ns_CombatPathDestinationRefs_GetClassType {
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard, CombatPathDestinationRefs_GetClassType_uiclassType;
extern const char str_CombatPathDestinationRefs[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRefs; caches the registered type ID.
uint32_t CombatPathDestinationRefs_GetClassType() {
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRefs_GetClassType

// @f4 0x141225020  game/ai/combat/CombatPath.h:391
namespace ns_CombatPathRequestFlight_GetClassType {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathRequestFlight_GetClassType() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlight);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlight_GetClassType

// @f4 0x141225060  game/ai/combat/CombatPath.h:460
namespace ns_CombatPathRequestFlyingAttack_GetClassType {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char str_CombatPathRequestFlyingAttack[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathRequestFlyingAttack_GetClassType() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestFlyingAttack);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlyingAttack_GetClassType

// @f4 0x1412250a0  game/ai/combat/CombatPath.h:442
namespace ns_CombatPathRequestHover_GetClassType {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char str_CombatPathRequestHover[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathRequestHover_GetClassType() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestHover);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestHover_GetClassType

// @f4 0x1412250e0  game/ai/combat/CombatPath.h:422
namespace ns_CombatPathRequestLanding_GetClassType {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char str_CombatPathRequestLanding[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathRequestLanding_GetClassType() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestLanding);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestLanding_GetClassType

// @f4 0x141225120  game/ai/combat/CombatPath.h:340
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestMultiGoal_GetClassType() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestMultiGoal);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

// @f4 0x141225160  game/ai/combat/CombatPath.h:404
namespace ns_CombatPathRequestOrbit_GetClassType {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char str_CombatPathRequestOrbit[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathRequestOrbit_GetClassType() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestOrbit);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestOrbit_GetClassType

// @f4 0x1412251a0  game/ai/combat/CombatPath.h:332
namespace ns_CombatPathRequestStandard_GetClassType {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char str_CombatPathRequestStandard[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathRequestStandard_GetClassType() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStandard);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStandard_GetClassType

// @f4 0x1412251e0  game/ai/combat/CombatPath.h:370
namespace ns_CombatPathRequestStraightPath_GetClassType {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char str_CombatPathRequestStraightPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathRequestStraightPath_GetClassType() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestStraightPath);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStraightPath_GetClassType

// @f4 0x141225220  game/ai/combat/CombatPath.h:353
namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char str_CombatPathRequestWeightedMultiGoal[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestWeightedMultiGoal_GetClassType() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathRequestWeightedMultiGoal);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType

// @f4 0x141225260  game/ai/combat/CombatPathUtilities.h:223
namespace ns_CombatPathingGoalPolicyFollow_GetClassType {
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFollow", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFollow()
{
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_GetClassType

// @f4 0x1412252b0  game/ai/combat/CombatPathUtilities.h:255
namespace ns_CombatPathingTweener_GetClassType {
extern uint32_t CombatPathingTweener_GetClassType_local_static_guard, CombatPathingTweener_GetClassType_uiclassType;
extern const char str_CombatPathingTweener[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t CombatPathingTweener_GetClassType() {
    if (!(CombatPathingTweener_GetClassType_local_static_guard & 1)) {
        CombatPathingTweener_GetClassType_local_static_guard |= 1;
        return CombatPathingTweener_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathingTweener);
    }
    return CombatPathingTweener_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingTweener_GetClassType

// @f4 0x141225320  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
// src: reasoned name - lazily resolved goal-policy type ID for a combat navmesh search.
// The search object embeds its follow goal policy at offset 0x1d0.
struct CombatNavmeshSearch
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pBuilder;
    uint64_t spRequest_pPtr;
    uint64_t NodeArray_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t LinkArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t WaypointArray_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t pAlternateGoalNode;
    uint64_t unk1C8;
    void* followGoalPolicy; // +0x1d0
};

// Cached hash of "CombatPathingGoalPolicyFollow" and the one-time initialization flag.
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;

// String hash: stores the hash of name into out and returns the number of characters consumed.
extern uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const char* name, int caseMode, uint32_t seed);

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(CombatNavmeshSearch* self, uint32_t policyId)
{
    uint32_t flags = CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
    uint32_t hash;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard = flags;
        uint32_t value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = value;
        hash = value;
    }
    else
    {
        hash = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }

    if (hash == policyId && self != nullptr)
        return &self->followGoalPolicy;
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x1412253a0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyFollow[];
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyFollow, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x141225ff0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141226000  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226010  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141226020  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141226030  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack

// @f4 0x141226040  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover

// @f4 0x141226050  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding

// @f4 0x141226060  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141226070  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
// src: PC_PDB_2019 0x141226070
class CombatPathDestinationRefs;

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

// src: PC_PDB_2019 0x141226070
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath,
                         CombatPathDestinationLocation>::GetObjectType() const
{
    return CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                       CombatPathDestinationRefs>::GetClassType();
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141226080  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit

// @f4 0x141226090  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x1412260a0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412260b0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412260c0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412260d0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x1412260e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities {
void CombatPathT_GetClassType_CombatPathUtilities();

void CombatPathT_GetObjectType_CombatPathUtilities(void)
{
    CombatPathT_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities

// @f4 0x1412260f0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_2 {
void CombatPathT_GetClassType_CombatPathUtilities_2();

void CombatPathT_GetObjectType_CombatPathUtilities_2(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_2

// @f4 0x141226100  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141226110  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226120  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141226130  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141226140  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack

// @f4 0x141226150  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestHover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestHover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestHover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestHover

// @f4 0x141226160  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestLanding {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestLanding(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestLanding();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestLanding

// @f4 0x141226170  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141226180  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    return;
}

// @f4 0x141226190  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x1412261a0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x1412261b0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412261c0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412261d0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412261e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath

// @f4 0x1412261f0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141226200  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141226210  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141226220  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226230  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141226240  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141226250  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141226260  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x141226270  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x141226280  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal

// @f4 0x141226290  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412262a0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412262b0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestRotatePath {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestRotatePath(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x1412262c0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412262d0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412262e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x1412262f0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStraightPath {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStraightPath(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStraightPath();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141226300  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x141226310  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141226320  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x141226330  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226340  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141226350  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141226360  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x141226370  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestHover_CombatPathDestinationNone();
    return;
}

// @f4 0x141226380  game/ai/combat/CombatPath.h:259
void CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
    return;
}

// @f4 0x141226390  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x1412263a0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x1412263b0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x1412263c0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x1412263d0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412263e0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x1412263f0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141226400  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x141226410  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x141226420  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x141226430  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities {
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern "C" const char str_CombatPathDestinationFollowActor[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathDestinationFollowActor);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathUtilities

// @f4 0x1412264a0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPathRequestFlight_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226510  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight(void* self, int auiType)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x141226580  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern "C" uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" const char str_CombatPathDestinationRef[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPathRequestFlight_CombatPathDestinationRef(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412265f0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 224;
    }
    return nullptr;
}

// @f4 0x141226660  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPathRequestHover_CombatPathDestinationNone(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 240;
    }
    return nullptr;
}

// @f4 0x1412266d0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}

// @f4 0x141226740  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocations[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathUtilities(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 216;
    }
    return nullptr;
}

// @f4 0x1412267b0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern "C" const char str_CombatPathDestinationRefs[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x141226820  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 224;
    }
    return nullptr;
}

// @f4 0x141226890  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(void* self, int auiType)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath

// @f4 0x141226900  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141226970  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities(void* self, int auiType)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathUtilities

// @f4 0x1412269e0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
extern "C" uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" const char str_CombatPathDestinationRef[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPathRequestStandard_CombatPathDestinationRef(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x141226a50  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(void* self, int auiType)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x141226ac0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocations[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 240;
    }
    return nullptr;
}

// @f4 0x141226b30  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_2 {
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern "C" const char str_CombatPathDestinationRefs[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities_2(char* self, uint32_t auiType) {
    uint32_t v;
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (v == auiType && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_2

// @f4 0x141226ba0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationFollowActor[];
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationFollowActor);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x141226c10  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x141226c80  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}

// @f4 0x141226cf0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {

struct CombatPath {
    std::aligned_storage<0x98, 8>::type pathState;
    CombatPathDestinationRef destination;
};

extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

CombatPathDestinationRef* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(CombatPath* path, uint32_t auiType)
{
    const uint32_t initialized = CombatPathDestinationRef_GetClassType_local_static_guard;
    uint32_t destinationType;
    if (!(initialized & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard = initialized | 1;
        destinationType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        CombatPathDestinationRef_GetClassType_uiclassType = destinationType;
    } else {
        destinationType = CombatPathDestinationRef_GetClassType_uiclassType;
    }

    if (destinationType == auiType && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x141226d60  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 168;
    }
    return nullptr;
}

// @f4 0x141226dd0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestHover(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}

// @f4 0x141226e40  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestLanding(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}

// @f4 0x141226eb0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;  // guard bit of the type id
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;  // type id of CombatPathDestinationLocations

// Path destination made of a list of locations.  src: RTTI
class CombatPathDestinationLocations
{
public:
    // Type id, computed on first use.
    static uint32_t TypeID()
    {
        if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        return CombatPathDestinationLocations_GetClassType_uiclassType;
    }

    void* DestinationArray_pBuffer;
};

// The path parts in front of the destination (0xa0 bytes).
class CombatPathBase
{
public:
    virtual ~CombatPathBase();
    uint8_t unk08[0x98];
};

// Combat path whose destination part sits at 0xa0.
class CombatPathToLocations : public CombatPathBase, public CombatPathDestinationLocations
{
public:
    virtual void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(uint32_t typeID);
};

// Returns the destination part when asked for its type, otherwise null.
void* CombatPathToLocations::CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal(uint32_t auiType)
{
    if (CombatPathDestinationLocations::TypeID() == auiType)
        return static_cast<CombatPathDestinationLocations*>(this);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x141226f20  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRefs[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x141226f90  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestOrbit {
// CombatPathT virtual function slot 8: returns the path's CombatPathDestinationLocation part when asked for that
// type id (looked up by name once), else null.  The path class is a stand-in for the CombatPathT specialisation.
// src: RTTI (owner and type name)

uint32_t CombatObjectBase_GenerateClassType(const char* a_typeName);  // type id for a name

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;  // guard of the cached type id
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;  // cached type id


class CombatPathCore
{
public:
	virtual void Unk00();

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
};

class CombatPathLocation : public CombatPathCore, public CombatPathDestinationLocation
{
public:
	void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(uint32_t a_typeID);
};

void* CombatPathLocation::CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(uint32_t auiType)
{
	uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
	uint32_t typeID;
	if (!(guard & 1)) {
		CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
		typeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
		CombatPathDestinationLocation_GetClassType_uiclassType = typeID;
	} else {
		typeID = CombatPathDestinationLocation_GetClassType_uiclassType;
	}
	if (typeID == auiType)
		return static_cast<CombatPathDestinationLocation*>(this);
	return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestOrbit

// @f4 0x141227000  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath {
struct CombatPathDestinationLocation;

struct RotatingCombatPath
{
    CombatPathDestinationLocation* Destination()
    {
        const size_t destinationOffset = 0xa0;
        return reinterpret_cast<CombatPathDestinationLocation*>(reinterpret_cast<char*>(this) + destinationOffset);
    }
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t DestinationLocationType()
{
    uint32_t type;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        type = CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    else
    {
        type = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return type;
}

CombatPathDestinationLocation* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(RotatingCombatPath* path, uint32_t auiType)
{
    if (DestinationLocationType() == auiType && path)
        return path->Destination();
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath

// @f4 0x141227070  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x1412270e0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}

// @f4 0x141227150  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRef[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x1412271c0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}

// @f4 0x141227230  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocations[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathUtilities(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}

// @f4 0x1412272a0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRefs[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x141227310  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationFollowActor[];
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationFollowActor);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141227380  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x1412273f0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight(Location* object, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight

// @f4 0x141227460  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef {
extern const char str_CombatPathDestinationRef[];  // "CombatPathDestinationRef"
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;  // cached class type of the destination
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;  // local static guard of the class type

// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
unsigned int CombatObjectBase_GenerateClassType(const char* apName);


// CombatPathT<CombatCoveredPath,CombatPathRequestFlight,CombatPathDestinationRef>  // src: PDB 1.10.155
struct CombatPathT_FlightRef
{
    unsigned char coveredPathState[0x78];  // CombatCoveredPath base state
    CombatPathDestinationRef destination;  // embedded destination subobject
};

// Returns the destination subobject when auiType is the destination's class type, else null.
CombatPathDestinationRef* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(CombatPathT_FlightRef* apPath, unsigned int auiType)
{
    unsigned int classType;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        classType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = classType;
    }
    else
    {
        classType = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (classType == auiType && apPath != nullptr)
        return &apPath->destination;
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x1412274d0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestFlyingAttack(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 136;
    }
    return nullptr;
}

// @f4 0x141227540  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}

// @f4 0x1412275b0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestLanding(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}

// @f4 0x141227620  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocations[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocations);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}

// @f4 0x141227690  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRefs[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRefs);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141227700  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestOrbit(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 136;
    }
    return nullptr;
}

// @f4 0x141227770  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestRotatePath(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}

// @f4 0x1412277e0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void* self, int auiType)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x141227850  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}

// @f4 0x1412278c0  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationRef[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationRef);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}

// @f4 0x141227930  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationLocation[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestStraightPath(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}

// @f4 0x1412279a0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
// ?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations,
// virtual function slot 8.  Resolves the destination-locations subobject by its cached type id.
// src: RTTI (vtable/class key in the executable)

extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;  // one-time initialization flag
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;  // cached type id of "CombatPathDestinationLocations"

uint32_t CombatObjectBase_GenerateClassType(const char* name);

// The covered combat path and its destination block.  src: RTTI
struct CombatPathT {
    void* vftable;                  // +0x00
    uint64_t unk08;                 // +0x08
    uint64_t unk10;                 // +0x10
    uint64_t unk18;                 // +0x18
    uint64_t unk20;                 // +0x20
    uint64_t unk28;                 // +0x28
    uint64_t unk30;                 // +0x30
    uint64_t unk38;                 // +0x38
    uint64_t unk40;                 // +0x40
    uint64_t unk48;                 // +0x48
    uint64_t unk50;                 // +0x50
    uint64_t unk58;                 // +0x58
    uint64_t unk60;                 // +0x60
    uint64_t unk68;                 // +0x68
    uint64_t unk70;                 // +0x70
    void* destinationVftable;       // +0x78
    float unk80;                    // +0x80
    float unk84;                    // +0x84
    float unk88;                    // +0x88
    float unk8C;                    // +0x8C
    void* unk90;                    // +0x90
    void* destination;              // +0x98
};

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(CombatPathT* self, uint32_t auiType)
{
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    if (CombatPathDestinationLocations_GetClassType_uiclassType == auiType && self)
        return &self->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations
