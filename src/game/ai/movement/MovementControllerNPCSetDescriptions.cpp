// Functions of game/ai/movement/MovementControllerNPCSetDescriptions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/FixedString.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// @f4 0x140f30bb0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:63
namespace ns_LoadedSetForHighActorDescription_ctor {
class BSFixedString;
void BSTArrayBase_ctor(BSTArrayBase* count);

template<size_t Capacity>
struct MovementNameArray {
    uint32_t capacity;
    union {
        void* heap;
        uintptr_t local[Capacity];
    } storage;
    BSTArrayBase count;

    MovementNameArray() : capacity(0x80000000u)
    {
        BSTArrayBase_ctor(&count);
    }
};

struct MovementNameLists {
    MovementNameArray<8> arbiters;
    MovementNameArray<32> agents;
};

class MovementNameRegistry;
extern MovementNameRegistry* BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription;

struct MovementRegistrySingleton {
    MovementRegistrySingleton();
};

class MovementNameRegistry : public MovementNameLists, public MovementRegistrySingleton {
public:
    MovementNameRegistry();
};

inline MovementRegistrySingleton::MovementRegistrySingleton()
{
    BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorDescription = static_cast<MovementNameRegistry*>(this);
}

uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(MovementNameArray<8>* names, const BSFixedString& name);
uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(MovementNameArray<32>* names, const BSFixedString& name);
const BSFixedString& MovementPathManagerArbiter_QClassArbiterType();  // Path Manager Arbiter
const BSFixedString& MovementPlannerArbiter_QClassArbiterType();  // Planner Arbiter
const BSFixedString& MovementHandlerArbiter_QClassArbiterType();  // Handler Arbiter
const BSFixedString& MovementTweenerArbiter_QClassArbiterType();  // Tweener Arbiter
const BSFixedString& MovementPostUpdateArbiter_QClassArbiterType();  // Post Update Arbiter

const BSFixedString& MovementHandlerAgentSprintActionTrigger_QClassAgentType();  // Sprint Action Trigger
const BSFixedString& MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType();  // Player Controls Actions Trigger
const BSFixedString& MovementHandlerAgentAnglePassThrough_QClassAgentType();  // Angle Pass Through
const BSFixedString& MovementHandlerAgentSpeedPassThrough_QClassAgentType();  // Speed Pass Through
const BSFixedString& MovementHandlerAgentStrafing_QClassAgentType();  // Strafing Controller
const BSFixedString& MovementAgentPathFollowerStandard_QClassAgentType();  // Path Follower
const BSFixedString& MovementAgentActorState_QClassAgentType();  // Actor State
const BSFixedString& MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();  // Graph Driven Animation Driven Handler Agent
const BSFixedString& MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();  // Loaded Area Monitor
const BSFixedString& MovementHandlerAgentPlayerControls_QClassAgentType();  // Player Controls
const BSFixedString& MovementPlannerAgentNavmeshBounds_QClassAgentType();  // NavMesh Bounds
const BSFixedString& MovementPathManagerAgentStaticAvoider_QClassAgentType();  // Static Avoider
const BSFixedString& MovementAgentActorAvoider_QClassAgentType();  // Actor Avoider
const BSFixedString& MovementPathManagerAgentAvoidBox_QClassAgentType();  // Avoid Box
const BSFixedString& MovementTweenerAgentFixedDelta_QClassAgentType();  // Fixed Delta
const BSFixedString& MovementTweenerAgentNodeFollower_QClassAgentType();  // Node Follower
const BSFixedString& MovementHandlerAgentDirectControl_QClassAgentType();  // Direct Control
const BSFixedString& MovementPlannerAgentDirectControl_QClassAgentType();  // Planner Direct Control
const BSFixedString& MovementStateTweener_QClassAgentType();  // Untweened Movement State
const BSFixedString& MovementStateFollowPath_QClassAgentType();  // Path Following Movement State
const BSFixedString& MovementHandlerAgentStairsHelper_QClassAgentType();  // Stairs Helper
const BSFixedString& MovementPlannerAgentWarp_QClassAgentType();  // FailSafe Warp
const BSFixedString& MovementTweenerAgentTargetPosAndVel_QClassAgentType();  // Target Pos and Vel
const BSFixedString& MovementHandlerAgentAnimationDriven_QClassAgentType();  // Animation Driven Handler Agent
const BSFixedString& MovementHandlerAgentStorePlannerOutput_QClassAgentType();  // Store Planner Output
const BSFixedString& MovementHandlerAgentStandard_QClassAgentType();  // Standard Handler Agent

// src: each accessor interns a movement component name, starting with "Path Manager Arbiter".
MovementNameRegistry::MovementNameRegistry()
{
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(&arbiters, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(&arbiters, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(&arbiters, MovementHandlerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(&arbiters, MovementTweenerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(&arbiters, MovementPostUpdateArbiter_QClassArbiterType());

    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentAnglePassThrough_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentSpeedPassThrough_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentStrafing_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementAgentPathFollowerStandard_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementAgentActorState_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentPlayerControls_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPlannerAgentNavmeshBounds_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPathManagerAgentStaticAvoider_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementAgentActorAvoider_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPathManagerAgentAvoidBox_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementTweenerAgentFixedDelta_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementTweenerAgentNodeFollower_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentDirectControl_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPlannerAgentDirectControl_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementStateTweener_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementStateFollowPath_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentStairsHelper_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementPlannerAgentWarp_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementTweenerAgentTargetPosAndVel_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentAnimationDriven_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&agents, MovementHandlerAgentStandard_QClassAgentType());
}
}   // namespace ns_LoadedSetForHighActorDescription_ctor

// @f4 0x140f30e30  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:102
namespace ns_LoadedSetForHighActorWithFlightDescription_ctor {
// Sets up the handler registry (two handler lists), makes it the global instance and registers every handler.

struct Handler;

void BSTArrayBase_ctor(void* list);

// The first handler list: a flag word and a list.
struct HandlerListA
{
    uint32_t flags;   // 00
    uint32_t unk04;   // 04
    void* unk08;      // 08
    void* unk10;      // 10
    void* unk18;      // 18
    void* unk20;      // 20
    void* unk28;      // 28
    void* unk30;      // 30
    void* unk38;      // 38
    void* unk40;      // 40
    void* list;       // 48
};

// The second handler list: a flag word, a table and a list.
struct HandlerListB
{
    uint32_t flags;      // 00
    uint32_t unk04;      // 04
    void* table[32];     // 08
    void* list;          // 108
};

struct LoadedSetForHighActorWithFlightDescription;

extern LoadedSetForHighActorWithFlightDescription* BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription;

// The base that makes a registry reachable as the global instance.
template <class T>
struct Singleton
{
};

struct LoadedSetForHighActorWithFlightDescription : HandlerListA, HandlerListB, Singleton<LoadedSetForHighActorWithFlightDescription>
{
};

void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(HandlerListA* list, Handler* handler);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(HandlerListB* list, Handler* handler);
Handler* MovementHandlerAgentAnimationDriven_QClassAgentType();
Handler* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
Handler* MovementHandlerAgentPlayerControls_QClassAgentType();
Handler* MovementHandlerAgentDirectControl_QClassAgentType();
Handler* MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType();
Handler* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
Handler* MovementHandlerAgentStairsHelper_QClassAgentType();
Handler* MovementPlannerAgentDirectControl_QClassAgentType();
Handler* MovementPlannerAgentWarp_QClassAgentType();
Handler* MovementTweenerAgentNodeFollower_QClassAgentType();
Handler* MovementHandlerArbiter_QClassArbiterType();
Handler* MovementTweenerArbiter_QClassArbiterType();
Handler* MovementTweenerAgentFixedDelta_QClassAgentType();
Handler* MovementPathManagerArbiter_QClassArbiterType();
Handler* MovementAgentActorState_QClassAgentType();
Handler* MovementAgentPathFollowerStandard_QClassAgentType();
Handler* MovementPathManagerAgentStaticAvoider_QClassAgentType();
Handler* MovementPostUpdateArbiter_QClassArbiterType();
Handler* MovementPlannerArbiter_QClassArbiterType();
Handler* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
Handler* MovementAgentPathFollowerFlight_QClassAgentType();
Handler* MovementAgentActorAvoider_QClassAgentType();
Handler* MovementHandlerAgentAngleGain_QClassAgentType();
Handler* MovementHandlerAgentSpeedPassThrough_QClassAgentType();
Handler* MovementHandlerAgentAnglePassThrough_QClassAgentType();
Handler* MovementHandlerAgentDirectionPassThrough_QClassAgentType();
Handler* MovementHandlerAgentStrafing_QClassAgentType();
Handler* MovementPlannerAgentNavmeshBounds_QClassAgentType();
Handler* MovementPathManagerAgentAvoidBox_QClassAgentType();
Handler* MovementStateTweener_QClassAgentType();
Handler* MovementStateFollowPath_QClassAgentType();
Handler* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
Handler* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
Handler* MovementHandlerAgentStandard_QClassAgentType();

LoadedSetForHighActorWithFlightDescription* LoadedSetForHighActorWithFlightDescription_ctor(LoadedSetForHighActorWithFlightDescription* registry)
{
    registry->HandlerListA::flags = 0x80000000;
    BSTArrayBase_ctor(&registry->HandlerListA::list);
    registry->HandlerListB::flags = 0x80000000;
    BSTArrayBase_ctor(&registry->HandlerListB::list);
    Singleton<LoadedSetForHighActorWithFlightDescription>& singleton = *registry;
    BSTSingletonExplicit_pInstanceS_LoadedSetForHighActorWithFlightDescription = static_cast<LoadedSetForHighActorWithFlightDescription*>(&singleton);

    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(registry, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(registry, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(registry, MovementHandlerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(registry, MovementTweenerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(registry, MovementPostUpdateArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentDirectionPassThrough_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentAnglePassThrough_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentSpeedPassThrough_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentStrafing_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementAgentPathFollowerStandard_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementAgentActorState_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementAgentPathFollowerFlight_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentAngleGain_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentPlayerControls_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPlannerAgentNavmeshBounds_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPathManagerAgentStaticAvoider_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementAgentActorAvoider_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPathManagerAgentAvoidBox_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementTweenerAgentFixedDelta_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementTweenerAgentNodeFollower_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentDirectControl_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPlannerAgentDirectControl_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementStateTweener_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementStateFollowPath_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentStairsHelper_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementPlannerAgentWarp_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentAnimationDriven_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(registry, MovementHandlerAgentStandard_QClassAgentType());
    return registry;
}
}   // namespace ns_LoadedSetForHighActorWithFlightDescription_ctor

// @f4 0x140f310e0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:145
namespace ns_LoadedSetForLowActorDescription_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerVirtual_QClassAgentType();
extern "C" void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(void* self, void* arg);
extern "C" void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(void* self, void* arg);
extern "C" void* BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription;

struct Cls {
    uint32_t unk00;
    uint8_t unk04[0x44];
    uint32_t unk48;
    uint8_t unk4c[0x4];
    uint32_t unk50;
    uint8_t unk54[0x104];
    uint8_t unk158[0x8];
    uint8_t unk160[0x8];
};

extern "C" void* LoadedSetForLowActorDescription_ctor(Cls* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->unk48);
    self->unk50 = 0x80000000U;
    BSTArrayBase_ctor(self->unk158);
    uint8_t* rax = self->unk160;
    if (rax != nullptr) {
        BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription = rax - 0x160;
    } else {
        BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorDescription = nullptr;
    }
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(self, MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(self, MovementPlannerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&self->unk50, MovementAgentPathFollowerVirtual_QClassAgentType());
    return self;
}
}   // namespace ns_LoadedSetForLowActorDescription_ctor

// @f4 0x140f31180  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:157
namespace ns_LoadedSetForLowActorWithFlightDescription_ctor {
// A part of a table that sets itself up out of line.  src: reasoned
struct TableTail;
void BSTArrayBase_ctor(TableTail* tail);

struct TableTail {
    TableTail() { BSTArrayBase_ctor(this); }

    void* data;
};

// A small table with an inline header.  src: reasoned
struct SmallTable {
    SmallTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x44];
    TableTail tail;
};

// A larger table with an inline header.  src: reasoned
struct LargeTable {
    LargeTable() : head(0x80000000) {}

    uint32_t head;
    uint8_t storage[0x104];
    TableTail tail;
};

struct Registry;
extern Registry* BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription;

// Records the one live registry when it is built.  src: reasoned
template <class T>
struct Singleton {
    Singleton() { BSTSingletonExplicit_pInstanceS_LoadedSetForLowActorWithFlightDescription = static_cast<T*>(this); }
};

void* MovementPathManagerArbiter_QClassArbiterType();
void* MovementPlannerArbiter_QClassArbiterType();
void* MovementAgentPathFollowerVirtual_QClassAgentType();
void* MovementAgentPathFollowerFlight_QClassAgentType();
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(LargeTable* table, void* entry);

// Owns two tables of entries and registers the built-in ones.  src: reasoned
struct RegistryBase {
    SmallTable first;
    LargeTable second;
};

struct Registry : RegistryBase, Singleton<Registry> {
    Registry();

    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(void* entry);
};

Registry::Registry()
{
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(MovementPathManagerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Add(MovementPlannerArbiter_QClassArbiterType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&second, MovementAgentPathFollowerVirtual_QClassAgentType());
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(&second, MovementAgentPathFollowerFlight_QClassAgentType());
}
}   // namespace ns_LoadedSetForLowActorWithFlightDescription_ctor

// @f4 0x140f31230  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:172
namespace ns_ActiveSetForMotionDrivenActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct ActiveSetForMotionDrivenActorDescription;
extern ActiveSetForMotionDrivenActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct ActiveSetForMotionDrivenActorDescription : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentStairsHelper_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementPathManagerAgentStaticAvoider_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPlannerAgentNavmeshBounds_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(ActiveSetForMotionDrivenActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(ActiveSetForMotionDrivenActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(ActiveSetForMotionDrivenActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(ActiveSetForMotionDrivenActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
ActiveSetForMotionDrivenActorDescription* ActiveSetForMotionDrivenActorDescription_ctor(ActiveSetForMotionDrivenActorDescription* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenActorDescription = static_cast<ActiveSetForMotionDrivenActorDescription*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStairsHelper_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    actorStateInitWriter.WriteCount(0);
    actorStateInitWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(0);
    BufferWriter(registry->fourthValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->flagValue, true);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentPathFollowerStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentNavmeshBounds_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentStaticAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStairsHelper_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForMotionDrivenActorDescription_ctor

// @f4 0x140f31c30  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:237
namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription = static_cast<Registry*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, false);
    actorStateInitWriter.WriteCount(1);
    actorStateInitWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor

// @f4 0x140f32110  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:271
namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementTweenerAgentTargetPosAndVel_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription = static_cast<Registry*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, true);
    actorStateInitWriter.WriteCount(1);
    actorStateInitWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementTweenerAgentTargetPosAndVel_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor

// @f4 0x140f325f0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:305
namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerAgentFixedDelta_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription = static_cast<Registry*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    actorStateInitWriter.WriteCount(1);
    actorStateInitWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, countData);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementTweenerAgentFixedDelta_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor

// @f4 0x140f33300  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:400
namespace ns_ActiveSetForPlannerDirectControlActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<32> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentStairsHelper_QClassAgentType();
const BSFixedString* MovementPlannerAgentDirectControl_QClassAgentType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* ActiveSetForPlannerDirectControlActorDescription_ctor(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForPlannerDirectControlActorDescription = static_cast<Registry*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStairsHelper_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->secondValue, true);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentDirectControl_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStairsHelper_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForPlannerDirectControlActorDescription_ctor

// @f4 0x140f33d90  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:473
namespace ns_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription;
extern ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementStateFollowPath_QClassAgentType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription* ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription = static_cast<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    actorStateInitWriter.WriteCount(1);
    actorStateInitWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(1);
    BufferWriter(registry->fourthValue, 8).WriteCount(1);
    void* flagData = StoreFlag(registry->flagValue, false);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentPathFollowerStandard_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateFollowPath_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor

// @f4 0x140f343c0  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:513
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor {
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSFixedString_dtor(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void BSTSmallArrayHeapAllocatorCore_Deallocate(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable, BSTArrayBase_IAllocatorFunctor_vftable;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable), storage(target) {}
    void Finish() { methods = &BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { BSTArrayBase_ctor(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) BSFixedString_ctor_2(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { BSFixedString_dtor(item++); } while (--remaining);
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods BSPathingStreamSimpleBufferWrite_vftable, BSPathingStreamWrite_vftable;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&BSPathingStreamSimpleBufferWrite_vftable),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription;
extern ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription* BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription : RegistryArrays, RegistryDefaults {};
extern const BSFixedString MovementManager_CurrentMovementStateInterfaceName;
extern const char EmptyInitBuffer[];
const BSFixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType();
const BSFixedString* MovementAgentPathFollowerStandard_QClassAgentType();
const BSFixedString* MovementHandlerAgentSprintActionTrigger_QClassAgentType();
const BSFixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType();
const BSFixedString* MovementHandlerAgentStandard_QClassAgentType();
const BSFixedString* MovementPathManagerArbiter_QClassArbiterType();
const BSFixedString* MovementStateFollowPath_QClassAgentType();
const BSFixedString* MovementPlannerArbiter_QClassArbiterType();
const BSFixedString* MovementHandlerArbiter_QClassArbiterType();
const BSFixedString* MovementTweenerArbiter_QClassArbiterType();
const BSFixedString* MovementPostUpdateArbiter_QClassArbiterType();
const BSFixedString* MovementAgentActorState_QClassAgentType();
const BSFixedString* MovementAgentActorAvoider_QClassAgentType();
const BSFixedString* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType();
const BSFixedString* MovementPathManagerAgentAvoidBox_QClassAgentType();
const BSFixedString* MovementStateTweener_QClassAgentType();
const BSFixedString* MovementPlannerAgentWarp_QClassAgentType();
void MovementControllerActiveSetDescription_AddAgent_4(ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddAgent_8(ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_4(ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void MovementControllerActiveSetDescription_AddArbiter_256(ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription* ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription* registry)
{
    registry->propertyCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    BSTArrayBase_ctor(&registry->bindings);
    RegistryDefaults* defaults = registry;
    BSTSingletonExplicit_pInstanceS_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription = static_cast<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription*>(defaults);

    NameArray handlerAgentOrder;
    handlerAgentOrder.Append(MovementHandlerAgentStorePlannerOutput_QClassAgentType());
    handlerAgentOrder.Append(MovementAgentPathFollowerStandard_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentSprintActionTrigger_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType());
    handlerAgentOrder.Append(MovementHandlerAgentStandard_QClassAgentType());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = handlerAgentOrder.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(handlerAgentOrder.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter actorStateInitWriter(registry->secondValue, 8);
    actorStateInitWriter.WriteCount(1);
    actorStateInitWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(1);
    BufferWriter(registry->fourthValue, 8).WriteCount(1);
    void* flagData = StoreFlag(registry->flagValue, false);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPlannerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_256(registry, MovementHandlerArbiter_QClassArbiterType(), MovementStateFollowPath_QClassAgentType(), defaults->names);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementTweenerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(registry, MovementPostUpdateArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentSprintActionTrigger_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->fourthValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentPathFollowerStandard_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->thirdValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorState_QClassAgentType(), MovementStateFollowPath_QClassAgentType(), registry->secondValue);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementAgentActorAvoider_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, registry->firstValue);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPathManagerAgentAvoidBox_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateFollowPath_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementStateTweener_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementPlannerAgentWarp_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(registry, MovementHandlerAgentStorePlannerOutput_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_8(registry, MovementHandlerAgentStandard_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, flagData);
    actorStateInitWriter.methods = &BSPathingStreamWrite_vftable;
    handlerAgentOrder.Clear();
    return registry;
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor

// @f4 0x140f35770  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:642
namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerVirtual_QClassAgentType();
extern "C" void MovementControllerActiveSetDescription_AddArbiter_4(void* self, void* a, void* b, void* c);
extern "C" void MovementControllerActiveSetDescription_AddAgent_4(void* self, void* a, void* b, void* c);
extern "C" void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription;
extern "C" void* EmptyInitBuffer;
extern "C" void* MovementManager_CurrentMovementStateInterfaceName;

struct ActiveSetForMotionDrivenLandLowActorDescription {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t Arbiters_iSize;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" ActiveSetForMotionDrivenLandLowActorDescription* ActiveSetForMotionDrivenLandLowActorDescription_ctor(ActiveSetForMotionDrivenLandLowActorDescription* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription = p - 0x520;
    } else {
        BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenLandLowActorDescription = nullptr;
    }
    MovementControllerActiveSetDescription_AddArbiter_4(self, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(self, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(self, MovementAgentPathFollowerVirtual_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    return self;
}
}   // namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_ctor

// @f4 0x140f35830  game/ai/movement/MovementControllerNPCSetDescriptions.cpp:652
namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void* MovementPathManagerArbiter_QClassArbiterType();
extern "C" void* MovementPlannerArbiter_QClassArbiterType();
extern "C" void* MovementAgentPathFollowerFlight_QClassAgentType();
extern "C" void MovementControllerActiveSetDescription_AddArbiter_4(void* self, void* a, void* b, void* c);
extern "C" void MovementControllerActiveSetDescription_AddAgent_4(void* self, void* a, void* b, void* c);
extern "C" void* BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription;
extern "C" void* EmptyInitBuffer;
extern "C" void* MovementManager_CurrentMovementStateInterfaceName;

struct ActiveSetForMotionDrivenFlightLowActorDescription {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t Arbiters_iSize;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" ActiveSetForMotionDrivenFlightLowActorDescription* ActiveSetForMotionDrivenFlightLowActorDescription_ctor(ActiveSetForMotionDrivenFlightLowActorDescription* self)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription = p - 0x520;
    } else {
        BSTSingletonExplicit_pInstanceS_ActiveSetForMotionDrivenFlightLowActorDescription = nullptr;
    }
    MovementControllerActiveSetDescription_AddArbiter_4(self, MovementPathManagerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddArbiter_4(self, MovementPlannerArbiter_QClassArbiterType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    MovementControllerActiveSetDescription_AddAgent_4(self, MovementAgentPathFollowerFlight_QClassAgentType(), &MovementManager_CurrentMovementStateInterfaceName, &EmptyInitBuffer);
    return self;
}
}   // namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_ctor

// @f4 0x140f35ca0  bspathfinding/movementcontrollerdescription.h:84
namespace ns_MovementControllerActiveSetDescription_Description_ctor_4_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Description {
    BSFixedString str0;
    BSFixedString str1;
    void* pInitBuffer;
    uint32_t uiInitBufferSize;
};

extern "C" Description* MovementControllerActiveSetDescription_Description_ctor_4_BSFixedString(Description* self, const BSFixedString* arIdentifier, const BSFixedString* arMovementState, void* apInitBuffer)
{
    BSFixedString_ctor_2(&self->str0, arIdentifier);
    BSFixedString_ctor_2(&self->str1, arMovementState);
    self->pInitBuffer = apInitBuffer;
    self->uiInitBufferSize = 4;
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_ctor_4_BSFixedString

// @f4 0x140f35d10  bspathfinding/movementcontrollerdescription.h:84
namespace ns_MovementControllerActiveSetDescription_Description_ctor_8_BSFixedString {
// MovementControllerActiveSetDescription_Description_ctor_8_BSFixedString: initialises a record from two names, a value and a fixed kind of 8.


void BSFixedString_ctor_2(BSFixedString* a_name, const char* a_text);

struct Description
{
    Description* MovementControllerActiveSetDescription_Description_ctor_8_BSFixedString(const char* a_first, const char* a_second, void* a_value);

    BSFixedString Identifier;
    BSFixedString MovementState;
    void* pInitBuffer;
    unsigned int uiInitBufferSize;
};

Description* Description::MovementControllerActiveSetDescription_Description_ctor_8_BSFixedString(const char* arIdentifier, const char* arMovementState, void* apInitBuffer)
{
    BSFixedString_ctor_2(&Identifier, arIdentifier);
    BSFixedString_ctor_2(&MovementState, arMovementState);
    pInitBuffer = apInitBuffer;
    uiInitBufferSize = 8;
    return this;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_ctor_8_BSFixedString

// @f4 0x140f35d80  bspathfinding/movementcontrollerdescription.h:84
namespace ns_MovementControllerActiveSetDescription_Description_ctor_256_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Description {
    uint64_t Identifier;
    uint64_t MovementState;
    void* pInitBuffer;
    uint32_t uiInitBufferSize;
};

extern "C" Description* MovementControllerActiveSetDescription_Description_ctor_256_BSFixedString(Description* self, void* arIdentifier, void* arMovementState, void* apInitBuffer)
{
    BSFixedString_ctor_2(self, arIdentifier);
    BSFixedString_ctor_2(&self->MovementState, arMovementState);
    self->pInitBuffer = apInitBuffer;
    self->uiInitBufferSize = 0x100;
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_ctor_256_BSFixedString

// @f4 0x140f36190  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_16 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_16(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_16

// @f4 0x140f361f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_256 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_256(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_256

// @f4 0x140f36250  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_24 {

// The callee: BSFixedString's copy constructor (keeps the shared string pool entry alive).  src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* pThis, const BSFixedString* aOther);

// The buffer of a small array (BSTSmallArrayHeapAllocatorCore, 24 in-object bytes here):
// while uiUsingInternalBuffer is set the elements live in Buffer's own storage, otherwise
// Buffer.pExternal is the heap block.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    union Buffer
    {
        BSFixedString* pExternal;
        BSFixedString internalBuffer[3];
    };

    unsigned int uiCapacity : 31;            // elements the current buffer holds
    unsigned int uiUsingInternalBuffer : 1;  // set: the elements are in Buffer's own storage
    Buffer Buffer;
};

// BSTSmallArrayHeapAllocator<24>  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator24
{
    BSTSmallArrayHeapAllocatorCore Core;
};

// BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>  src: PDB 1.10.155
struct BSTArray24
{
    BSTSmallArrayHeapAllocator24 ExtendedBuffer;

    // ConstructItems<const BSFixedString&>: copy-constructs aiCount strings into the buffer
    // starting at element aiStartIndex.  src: PDB 1.10.155
    void BSTArray_ConstructItems_BSFixedString_24(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0);
};

void BSTArray24::BSTArray_ConstructItems_BSFixedString_24(unsigned int aiStartIndex, unsigned int aiCount, const BSFixedString* aP0)
{
    BSFixedString* pItems;
    if (this->ExtendedBuffer.Core.uiUsingInternalBuffer != 0)
        pItems = this->ExtendedBuffer.Core.Buffer.internalBuffer;
    else
        pItems = this->ExtendedBuffer.Core.Buffer.pExternal;

    BSFixedString* pDest = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        __int64 i = aiCount;
        do
        {
            if (pDest != nullptr)
                BSFixedString_ctor_2(pDest, aP0);
            ++pDest;
            --i;
        } while (i != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_24

// @f4 0x140f362b0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_40 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_40(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_40

// @f4 0x140f36310  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_64 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_64(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_64

// @f4 0x140f36410  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MovementControllerActiveSetDescription_Description {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x104];
    uint8_t unknown108;
};

Object* BSTArray_ctor_MovementControllerActiveSetDescription_Description(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown108);
    return object;
}
}   // namespace ns_BSTArray_ctor_MovementControllerActiveSetDescription_Description

// @f4 0x140f36440  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_MovementControllerActiveSetDescription_1024(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}

// @f4 0x140f36470  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}

// @f4 0x140f364a0  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}

// @f4 0x140f364d0  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}

// @f4 0x140f36500  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_ctor

// @f4 0x140f36530  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}

// @f4 0x140f36a00  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MovementControllerActiveSetDescription_Description_8_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}

// @f4 0x140f36a30  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MovementControllerActiveSetDescription_Description_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}

// @f4 0x140f36a60  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSFixedString_2_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}

// @f4 0x140f36a90  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSFixedString_3_ctor {
// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTSmallArray with 0x18 bytes of inline storage: capacity (top bit = inline storage in use), storage, size.
struct SmallArray {
    uint32_t capacity;   // 00
    char pad04[4];
    char local[0x18];    // 08
    BSTArrayBase base;   // 20

    SmallArray* BSTSmallArray_BSFixedString_3_ctor();
};

// Constructor: start empty, using the inline storage.
SmallArray* SmallArray::BSTSmallArray_BSFixedString_3_ctor()
{
    capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTSmallArray_BSFixedString_3_ctor

// @f4 0x140f36ac0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSFixedString_5_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_BSFixedString_5_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTSmallArray_BSFixedString_5_ctor

// @f4 0x140f36af0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSFixedString_8_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}

// @f4 0x140f36b20  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSFixedString_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}

// @f4 0x140f36b70  bspathfinding/movementcontrollerdescription.h:93
namespace ns_MovementControllerActiveSetDescription_Description_ctor_MovementControllerNPCSetDescriptions {

BSFixedString* BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* src);

struct Description
{
    BSFixedString Identifier;   // 0x00
    BSFixedString MovementState;  // 0x08
    void* pInitBuffer;          // 0x10
    uint32_t uiInitBufferSize;       // 0x18
};

Description* MovementControllerActiveSetDescription_Description_ctor_MovementControllerNPCSetDescriptions(Description* self, const Description* arArbiterDesc)
{
    BSFixedString_ctor_2(&self->Identifier, &arArbiterDesc->Identifier);
    BSFixedString_ctor_2(&self->MovementState, &arArbiterDesc->MovementState);
    self->pInitBuffer = arArbiterDesc->pInitBuffer;
    self->uiInitBufferSize = arArbiterDesc->uiInitBufferSize;
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_ctor_MovementControllerNPCSetDescriptions

// @f4 0x140f36bb0
namespace ns_MovementControllerActiveSetDescription_ctor {
// Container whose two array members are constructed in place by the ctor below.
struct ArraySlot {
    uint64_t storage;
};

// Object built by MovementControllerActiveSetDescription_ctor; stand-in fields are named at their byte offsets.
struct MovementControllerActiveSetDescription {
    uint32_t indexA;   // +0x000
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;  // +0x008..+0x0ff
    uint64_t unk100;   // +0x100
    ArraySlot slotA;   // +0x108
    uint32_t indexB;   // +0x110
    uint64_t unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190;
    uint64_t unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310;
    uint64_t unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410;
    uint64_t unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490;
    uint64_t unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510;
    ArraySlot slotB;   // +0x518
};

void BSTArrayBase_ctor(ArraySlot* slot);

MovementControllerActiveSetDescription* MovementControllerActiveSetDescription_ctor(MovementControllerActiveSetDescription* self) {
    self->indexA = 0x80000000u;
    BSTArrayBase_ctor(&self->slotA);
    self->indexB = 0x80000000u;
    BSTArrayBase_ctor(&self->slotB);
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_ctor

// @f4 0x140f36bf0
namespace ns_MovementControllerLoadedSetDescription_ctor {
struct Member48
{
	char data[0x8];
};

struct Member158
{
	char data[0x8];
};

struct MovementControllerLoadedSetDescription
{
	unsigned int u0;
	char pad04[0x44];
	Member48 k48;
	unsigned int u50;
	char pad54[0x104];
	Member158 k158;
};
void BSTArrayBase_ctor(void* apThis);

MovementControllerLoadedSetDescription* MovementControllerLoadedSetDescription_ctor(MovementControllerLoadedSetDescription* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k48);
	apThis->u50 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k158);
	return apThis;
}
}   // namespace ns_MovementControllerLoadedSetDescription_ctor

// @f4 0x140f36c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_dtor {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[8];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[16];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140f36cb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_dtor {
// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { BSFixedString_dtor(this); }
    static void BSFixedString_dtor(BSFixedString* string);
};

// Small-buffer allocator: inline storage while the top bit of the capacity word is set.
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[0x18];
    };  // 0x08

    void* GetData() { return (capacity >> 31) ? local : heap; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTSmallArray<BSFixedString>.
struct SmallStringArray : SmallArrayAllocator, BSTArrayBase
{
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_dtor();
};

// Destroys the array: releases every string, frees the block, then destroys the base.
void SmallStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_dtor()
{
    if (GetData())
    {
        uint32_t count = size;
        BSFixedString* string = static_cast<BSFixedString*>(GetData());
        for (uint32_t i = 0; i < count; ++i, ++string)
            string->~BSFixedString();
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_dtor

// @f4 0x140f36d30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_dtor {
// The trailing array header (size field) with its own destructor BSTArrayBase_dtor.
struct ArrayHeader
{
    uint32_t size;
    void BSTArrayBase_dtor() throw();
};

struct SmallArray
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_dtor_* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x30 - 0x10];
    ArrayHeader header;   // 0x30

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_dtor() throw();
};

void SmallArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_dtor() throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_dtor_* first = local ? (BSFixedString_dtor_*)&storage : storage;
    if (first)
    {
        uint32_t count = header.size;
        BSFixedString_dtor_* it = local ? (BSFixedString_dtor_*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_dtor_();
        BSTSmallArrayHeapAllocatorCore_Deallocate();
        header.size = 0;
    }
    header.BSTArrayBase_dtor();
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_dtor

// @f4 0x140f36e90
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_256(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140f36ee0
namespace ns_BSPathingStreamSimpleBufferWrite_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* BSPathingStreamSimpleBufferWrite_scalar_deleting_dtor(unsigned int flags);
};

void* BSPathingStreamWrite::BSPathingStreamSimpleBufferWrite_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPathingStreamSimpleBufferWrite_scalar_deleting_dtor

// @f4 0x140f36f30
namespace ns_BSPathingStreamWrite_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamWrite, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamWrite
{
public:
	virtual ~BSPathingStreamWrite() {}

	void* BSPathingStreamWrite_scalar_deleting_dtor(unsigned int flags);
};

void* BSPathingStreamWrite::BSPathingStreamWrite_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPathingStreamWrite::~BSPathingStreamWrite();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPathingStreamWrite_scalar_deleting_dtor

// @f4 0x140f37170  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void BSFixedString_ctor_2(void* pDst, void* pSrc);

struct Struct {
    unsigned int m_o00;
    unsigned int m_o04;
    void* m_o08;
};

struct Functor {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add(Struct* pThis, void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x108, &functor, pThis->m_o00 & 0x7FFFFFFF, 8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        unsigned long long* arr = (pThis->m_o00 & 0x80000000) ? (unsigned long long*)&pThis->m_o08 : (unsigned long long*)pThis->m_o08;
        unsigned long long* elem = arr + idx;
        if (elem) {
            BSFixedString_ctor_2(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Add

// @f4 0x140f37200  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Add {
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Add(void* self, const void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.allocator = self;
    uint32_t cap = *reinterpret_cast<uint32_t*>(self) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(self) + 0x20, &functor, cap, 8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(self) & 0x80000000) ? (static_cast<char*>(self) + 8) : *reinterpret_cast<char**>(static_cast<char*>(self) + 8);
        char* elem = base + static_cast<uint64_t>(idx) * 8;
        if (elem) {
            BSFixedString_ctor_2(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Add

// @f4 0x140f37290  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

struct AllocatorFunctor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Add(void* pThis, const void* aValue) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_40_vftable;
    functor.m_o8 = pThis;

    uint32_t uIdx = BSTArrayBase_AddUninitialized((char*)pThis + 0x30, &functor, uSize, 8);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (uIdx != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        void* pElem = (char*)pData + (uint64_t)uIdx * 8;
        if (pElem) {
            BSFixedString_ctor_2(pElem, aValue);
        }
    }
    return uIdx;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Add

// @f4 0x140f373b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_256 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_256();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_256()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_256

// @f4 0x140f373f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_1024 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_1024();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_1024()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerActiveSetDescription_Description_1024

// @f4 0x140f37430  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x140f37470  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_AddUninitialized

// @f4 0x140f374b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_AddUninitialized

// @f4 0x140f374f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x28>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_AddUninitialized

// @f4 0x140f37530  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_AddUninitialized

// @f4 0x140f37570  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 256); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Allocate

// @f4 0x140f37580  bscore/BSTSmallArray.inl:36
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_256_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x100);
}

// @f4 0x140f37590  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_Clear {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x8];
    ~Elem() { BSFixedString_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x10];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x140f37610  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Clear {
void BSFixedString_dtor(FixedString* string);

// Small array of strings: up to three inline (top bit of the first word set), otherwise on the heap.
struct FixedStringSmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[3];
    };              // 0x08
    uint32_t size;  // 0x20

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Clear(bool freeMemory);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(FixedStringSmallArray* array);

// Releases every string, optionally frees the heap block, and empties the array.
void FixedStringSmallArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Clear(bool abFreeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            BSFixedString_dtor(&items[i]);
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x140f37690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Clear {
void BSFixedString_dtor(FixedString* string);

// Small array of strings: up to five inline (flag bit 31 set), otherwise on the heap.
struct StringSmallArray
{
    uint32_t capacityAndFlags;  // 0x00
    uint32_t pad04;
    union
    {
        FixedString* heapItems;
        FixedString localItems[5];
    };                          // 0x08
    uint32_t size;              // 0x30

    uint32_t IsLocal() const { return capacityAndFlags >> 31; }
    FixedString* data() { return IsLocal() ? localItems : heapItems; }

    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Clear(bool freeMemory);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(StringSmallArray* array);

// Releases every string; frees the heap block too when asked, and empties the array.
void StringSmallArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Clear(bool abFreeMemory)
{
    if (data())
    {
        uint32_t count = size;
        FixedString* items = data();
        for (uint32_t i = 0; i < count; ++i)
            BSFixedString_dtor(&items[i]);
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_Clear

// @f4 0x140f37710  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_Deallocate

// @f4 0x140f37720  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_DestructItems {
// Destroy the elements [index, index + count) of a small-buffer array.
// The high bit of the array's first word marks data stored inline at +8;
// otherwise +8 holds a pointer to the heap block.
// src: reasoned - destroys a range of elements in a small-buffer array
struct SmallBufferArray {
    uint32_t flags;
    uint32_t reserved;
    void* storage;
};

void BSFixedString_dtor(void* element);

void DestroySmallArrayElements(SmallBufferArray* array, uint32_t aiStartIndex, uint32_t aiCount) {
    unsigned char* data;
    if (array->flags & 0x80000000u)
        data = reinterpret_cast<unsigned char*>(&array->storage);
    else
        data = static_cast<unsigned char*>(array->storage);

    unsigned char* item = data + (size_t)aiStartIndex * 8;
    if (aiCount != 0) {
        for (size_t n = aiCount; n != 0; --n) {
            BSFixedString_dtor(item);
            item += 8;
        }
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_16_DestructItems

// @f4 0x140f37770  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_DestructItems {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = aiStartIndex;
    BSFixedString* item = &base[index];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_24_DestructItems

// @f4 0x140f377c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_DestructItems {
void BSFixedString_dtor(BSFixedString* item);

class BSFixedStringArray {
public:
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_DestructItems(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = aiStartIndex;
    BSFixedString* item = &base[index];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_40_DestructItems

// @f4 0x140f378a0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSFixedString_8 {
struct Object {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint8_t inlineData[8];
        uint8_t* heapData;
    };
};

struct Source {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct BSPathingStreamWrite {
    virtual void unk00(void* data) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t count) = 0;
};

bool BSPathingStream_Trait_Write_BSFixedString_8(BSPathingStreamWrite* arStream, Source* arVal)
{
    uint32_t count = arVal->unk10;
    arStream->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        Object* buffer = (Object*)arVal;
        uint8_t* data = (buffer->flags & 0x80000000) ? buffer->inlineData : buffer->heapData;
        arStream->unk00(data + i * 8);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSFixedString_8

// @f4 0x140f37930  bspathfinding/bspathingstreamhelper.h:226
// A small array of 8-byte items (two stored inline, flagged by the capacity's high bit).
struct ItemArray
{
    uint32_t capacity;          // 0x00
    union
    {
        uint64_t* heap;
        uint64_t local[2];
    };                          // 0x08
    uint32_t size;              // 0x18
};

// Serialization stream.
class SaveStream
{
public:
    virtual void WriteItem(const uint64_t* item);     // 0x00
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);          // 0x20
};

// Writes the item count, then every item.
bool BSPathingStream_Trait_Write_BSFixedString_16(SaveStream* stream, ItemArray* items)
{
    uint32_t count = items->size;
    stream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (items->capacity & 0x80000000) ? items->local : items->heap;
        stream->WriteItem(&data[i]);
    }
    return true;
}

// @f4 0x140f379c0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSFixedString_24 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;      // 0x00, top bit set while the elements are stored inline
    uint32_t pad04;
    union
    {
        void* heap;
        char local[N];
    };                      // 0x08

    void* Data() const { return (capacity & 0x80000000) ? (void*)&heap : heap; }
};


class BSPathingStreamWrite
{
public:
    virtual void WriteElement(const void* element);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void WriteCount(uint32_t count);
};

struct BSPathingStream
{
    template <class T> struct Trait;
};

template <>
struct BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >
{
    static bool Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal);
};

// src: PC_PDB_2019 0x140f379c0
bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> > >::Write(BSPathingStreamWrite& arStream, const BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24> >& arVal)
{
    uint32_t count = arVal.size;
    arStream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        const BSFixedString* data = (arVal.capacity & 0x80000000) ? (const BSFixedString*)&arVal.heap : (const BSFixedString*)arVal.heap;
        arStream.WriteElement(&data[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSFixedString_24

// @f4 0x140f37a50  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSFixedString_32 {
// addr: 0x140f37a50
// src: public symbol name, PC_PDB_2019 0x140f37a50


class BSPathingStreamWrite
{
public:
    virtual bool Write(const BSFixedString& arVal);
    virtual void F1();
    virtual void F2();
    virtual void F3();
    virtual bool WriteCount(unsigned int auiCount);
};

class SmallArray
{
public:
    unsigned int uiCapacity;
    union
    {
        BSFixedString* pHeap;
        char local[32];
    };
    unsigned int uiSize;
};

bool BSPathingStream_Trait_Write_BSFixedString_32(BSPathingStreamWrite& arStream, const SmallArray& arVal)
{
    unsigned int uiCount = arVal.uiSize;
    arStream.WriteCount(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BSFixedString* pData = (arVal.uiCapacity & 0x80000000) ? (BSFixedString*)arVal.local : arVal.pHeap;
        arStream.Write(pData[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSFixedString_32

// @f4 0x140f37ae0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSFixedString_40 {
// src: reasoned name unknown; kept as the placeholder.
// Hands every element of a small array to a visitor, after telling it how many there are.

class BSPathingStreamWrite
{
public:
    virtual void Visit(void* element);
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Begin(uint32_t count);
};

// A small array of 8-byte elements: stored inline while the high bit of the first word is set.
struct SmallArray
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t* heapData;
    uint8_t unk10[0x30 - 0x10];
    uint32_t size;

    uint64_t* Data() { return (flags & 0x80000000) ? (uint64_t*)&heapData : heapData; }
};

bool BSPathingStream_Trait_Write_BSFixedString_40(BSPathingStreamWrite* arStream, SmallArray* arVal)
{
    uint32_t count = arVal->size;
    arStream->Begin(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint64_t* data = (arVal->flags & 0x80000000) ? (uint64_t*)&arVal->heapData : arVal->heapData;
        arStream->Visit(&data[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSFixedString_40

// @f4 0x142aaea00  bscore/bscoremath.h:47
extern float DEG_1_MovementControllerNPCSetDescriptions;
extern float real_41700000;
extern float DEG_15_MovementControllerNPCSetDescriptions;

void init_DEG_15_MovementControllerNPCSetDescriptions()
{
	DEG_15_MovementControllerNPCSetDescriptions = real_41700000 * DEG_1_MovementControllerNPCSetDescriptions;
}

// @f4 0x142aaea20  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementControllerNPCSetDescriptions;
extern float DEG_1_MovementControllerNPCSetDescriptions;

void init_DEG_1_MovementControllerNPCSetDescriptions()
{
    DEG_1_MovementControllerNPCSetDescriptions = DEG_TO_RAD_MovementControllerNPCSetDescriptions;
}

// @f4 0x142aaea40  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementControllerNPCSetDescriptions;
extern float fMaxAngleToConsiderForwardC_MovementControllerNPCSetDescriptions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementControllerNPCSetDescriptions()
{
    fMaxAngleToConsiderForwardC_MovementControllerNPCSetDescriptions = DEG_15_MovementControllerNPCSetDescriptions;
}

// @f4 0x142aaea60  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementControllerNPCSetDescriptions;
extern float fSmallAngleS_MovementControllerNPCSetDescriptions;

void init_Movement_Constants_fSmallAngleS_MovementControllerNPCSetDescriptions()
{
    fSmallAngleS_MovementControllerNPCSetDescriptions = DEG_1_MovementControllerNPCSetDescriptions;
}

// @f4 0x142aaea80  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementControllerNPCSetDescriptions;
extern float fSmallAngleSpeedS_MovementControllerNPCSetDescriptions;

void init_Movement_Constants_fSmallAngleSpeedS_MovementControllerNPCSetDescriptions()
{
    fSmallAngleSpeedS_MovementControllerNPCSetDescriptions = DEG_1_MovementControllerNPCSetDescriptions;
}
