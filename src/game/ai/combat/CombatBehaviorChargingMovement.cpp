// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <new>
#include "NiRefObject.h"
#include <algorithm>
#include <type_traits>
#include "NiPoint3A.h"
#include "MemoryManager.h"
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <float.h>
#include "Setting.h"
#include <math.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <atomic>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathDestinationPoint.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathIntrusiveObject.h"
#include "shared/CombatPathIntrusivePointer.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefOffset.h"
#include "shared/CombatPathRequestCovered.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathRequestLanding.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestStandard.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathingGoalPolicyAvoidThreat.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFlankDistant.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingGoalPolicyWithdraw.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPtr.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/NullPtr_.h"
#include "shared/ObjectRegistration.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/Registrant.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/VtableObject.h"
#include "shared/Zero_.h"
#include "shared/CombatBehaviorAttacker.h"
#include "shared/CombatBehaviorNode.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/HandleManager.h"
#include "ActorState.h"
#include "BSFixedString.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/BGSSaveGameBuffer.h"
#include "fields/CombatBehaviorContextChargingMovement.h"
#include "types/BSNavmesh.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x140845f20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorChargingMovement_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorChargingMovement_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_3917b636_operator_call

// @f4 0x140845f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorChargingMovement_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorChargingMovement_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_4b841932_operator_call

// @f4 0x140845fc0  game/ai/combat/CombatBehaviorChargingMovement.cpp:304
namespace ns_CombatProblematicTargets_Add {
// One entry of the table: a key and a scalar value.  src: reasoned name
struct TableElement {
    int32_t m_iKey;             // 0x00
    float m_fValue;             // 0x04
};

// A counted table of keyed values.  src: reasoned name
struct CombatProblematicTargets {
    TableElement* Targets_pBuffer;      // 0x00
    uint8_t m_Pad08[8];         // 0x08
    uint32_t Targets_iSize;         // 0x10
    void Add(const int32_t* key, float delta);
};

// A held search result; -1 means "no entry".  src: reasoned name
struct SearchResult {
    uint32_t m_uiIndex;         // 0x00
};

// The value added to an entry.  src: reasoned name
extern "C" float AITimer_fTimer;

// Finds the entry for a key, appending one when missing.  src: reasoned name
extern "C" int32_t BSTArray_Add_CombatProblematicTargets(CombatProblematicTargets* self, const int32_t* key);

// Accumulates delta into the value of the entry for key.  src: reasoned name
void CombatProblematicTargets::Add(const int32_t* ahTarget, float delta)
{
    uint32_t count = Targets_iSize;
    SearchResult found;
    found.m_uiIndex = (uint32_t)-1;

    uint32_t i = 0;
    while (i < count && found.m_uiIndex == (uint32_t)-1) {
        if (Targets_pBuffer[i].m_iKey == *ahTarget)
            found.m_uiIndex = i;
        ++i;
    }

    uint32_t index = found.m_uiIndex;
    if (index == (uint32_t)-1) {
        int32_t lookupKey = *ahTarget;
        index = (uint32_t)BSTArray_Add_CombatProblematicTargets(this, &lookupKey);
    }

    float value = AITimer_fTimer;
    value += delta;
    Targets_pBuffer[index].m_fValue = value;
}
}   // namespace ns_CombatProblematicTargets_Add

// @f4 0x140846050  game/ai/combat/CombatBehaviorChargingMovement.cpp:316
namespace ns_CombatProblematicTargets_QContains {
// A timer keyed by id: the time it runs out.
struct IdTimer
{
    uint32_t id;  // 00
    float expireTime;  // 04
};

extern float AITimer_fTimer;

struct CombatProblematicTargets : BSTArrayHeapAllocator, BSTArrayBase
{
    IdTimer* items() const { return static_cast<IdTimer*>(data); }
    // Index of the timer for id, or 0xffffffff.
    uint32_t Find(const uint32_t& id) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i].id == id)
                index = i;
        }
        return index;
    }

    bool CombatProblematicTargets_QContains(const uint32_t& id) const;
};

// Returns whether the timer for id exists and has not yet run out.
bool CombatProblematicTargets::CombatProblematicTargets_QContains(const uint32_t& ahTarget) const
{
    bool result = false;
    uint32_t index = Find(ahTarget);
    if (index != 0xffffffff)
        result = items()[index].expireTime - AITimer_fTimer > 0.0f;
    return result;
}
}   // namespace ns_CombatProblematicTargets_QContains

// @f4 0x1408462b0  game/ai/combat/CombatBehaviorChargingMovement.cpp:348
namespace ns_CombatProblematicTargets_LoadGame {
extern void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
extern void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize(uint64_t, uint32_t);
extern uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(uint64_t);
extern void AITimeStamp_LoadGame(uint64_t, uint64_t);

void CombatProblematicTargets_LoadGame(int64_t *self,uint64_t apLoadGameBuffer)
{
  int64_t value1;
  uint32_t loadVariableSizedValue;
  uint64_t value3;
  int64_t index;

  loadVariableSizedValue = BGSLoadGameBuffer_LoadVariableSizedValue((uint64_t)(apLoadGameBuffer));
  BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_SetSize((uint64_t)(self), (uint32_t)(loadVariableSizedValue));
  if (loadVariableSizedValue != 0) {
    index = 0;
    value3 = (uint64_t)loadVariableSizedValue;
    do {
      value1 = *self;
      BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5((uint64_t)(apLoadGameBuffer), (uint64_t)(value1 + index));
      AITimeStamp_LoadGame((uint64_t)(value1 + index + 4), (uint64_t)(apLoadGameBuffer));
      index = index + 8;
      value3 = value3 - 1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace ns_CombatProblematicTargets_LoadGame

// @f4 0x140846360  game/ai/combat/CombatBehaviorChargingMovement.cpp:364
namespace ns_CombatProblematicTargets_Target_SaveGame {
class BGSSaveFormBuffer;
class NiRefObject
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

struct Object
{
    char pad[0x20];
    NiRefObject inner;     // 0x20
};

struct Target
{
    uint32_t handle;
    uint32_t rest;
    void SaveGame(BGSSaveFormBuffer* arg);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* key, Object** out);
void BGSSaveGameBuffer_SaveFormID_TESForm(void* a, Object* obj, uint64_t c);
void AITimeStamp_SaveGame(uint32_t* p, void* a);

static void Process(Target* self, void* arg)
{
    Object* found = 0;
    uint32_t key = self->handle;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&key, &found);
    Object* obj = found;
    BGSSaveGameBuffer_SaveFormID_TESForm(arg, obj, 0);
    if (obj)
    {
        NiRefObject* r = &obj->inner;
        if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
            r->Destroy();
    }
}

void Target::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Process(this, apSaveGameBuffer);
    AITimeStamp_SaveGame(&rest, apSaveGameBuffer);
}
}   // namespace ns_CombatProblematicTargets_Target_SaveGame

// @f4 0x1408463f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:372
namespace ns_CombatProblematicTargets_Target_LoadGame {
class BGSLoadFormBuffer;
extern "C" void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* self, void* src);
extern "C" void AITimeStamp_LoadGame(void* self, void* src);

extern "C" void CombatProblematicTargets_Target_LoadGame(void* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self);
    AITimeStamp_LoadGame(reinterpret_cast<uint8_t*>(self) + 4, apLoadGameBuffer);
}
}   // namespace ns_CombatProblematicTargets_Target_LoadGame

// @f4 0x140846750  game/ai/combat/CombatBehaviorChargingMovement.cpp:407
namespace ns_CombatBehaviorContextChargingMovement_Enter {
class CombatBehaviorContextChargingMovement;
extern "C" void CombatBehaviorContextCloseMovement_Enter(void* self);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float fCombatChargingFlipThrowRechargeMaxTime_uValue_str;
extern "C" float fCombatChargingFlipThrowRechargeMinTime_uValue_str;
extern "C" float AITimer_fTimer;

extern "C" void CombatBehaviorContextChargingMovement_Enter(CombatBehaviorContextChargingMovement* self)
{
    CombatBehaviorContextCloseMovement_Enter(self);
    float t = BSRandom_Float(fCombatChargingFlipThrowRechargeMinTime_uValue_str, fCombatChargingFlipThrowRechargeMaxTime_uValue_str);
    float r = BSRandom_Float(0.0f, t);
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x30) = AITimer_fTimer + r;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_Enter

// @f4 0x140846ac0  game/ai/combat/CombatBehaviorChargingMovement.cpp:468
namespace ns_CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent {
// src: PC_PDB_2019 0x140846ac0
// CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent&): when the charging actor is hit by
// someone who can kill it, and no preferred target is pending, make the attacker its preferred target.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20

    // src: PC_PDB_2019 (Actor::CanKillMe)
    bool CanKillMe(Actor* apKiller) const;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
class CombatController
{
public:
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorController
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorController* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

class CombatActorHitEvent
{
public:
    Actor* pAttacker;   // 00
    Actor* pTarget;     // 08
};

class TargetSource;

// src: PC_PDB_2019 (the default game heap allocation)
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

class CombatTargetSelectorPreferred
{
public:
    CombatTargetSelectorPreferred(void* apCombatController, TargetSource* apTarget, unsigned int auiPriority);

    // Reasoned: slot 5, starts using the selector once it is installed
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void Activate();

    // src: Gamebryo (NiPointer user operator new is the game heap)
    void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }
    void operator delete(void* apMemory);

    char unk08[0x20 - 0x08];
    unsigned int bActive : 1;     // 20
    unsigned int bFinished : 1;   // 20
    char unk24[0x38 - 0x24];

    bool QInProgress() const { return !bFinished; }
};

// src: PC_PDB_2019 (NiPointer<CombatTargetSelectorPreferred>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorContextChargingMovement
{
public:
    void ProcessEvent(const CombatActorHitEvent& arEvent) throw();

    char unk00[0x28];
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;   // 28
};

void CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent& arEvent) throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    if (arEvent.pAttacker && arEvent.pTarget && arEvent.pTarget == spattacker.pActor)
    {
        if ((!spPriorityTarget || !spPriorityTarget->QInProgress()) && arEvent.pAttacker->CanKillMe(spattacker.pActor))
        {
            spPriorityTarget = new CombatTargetSelectorPreferred(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController,
                                                                 reinterpret_cast<TargetSource*>(arEvent.pAttacker), 3);
            spPriorityTarget->Activate();
        }
    }
}
}   // namespace ns_CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent

// @f4 0x140846c10  game/ai/combat/CombatBehaviorChargingMovement.cpp:490
namespace ns_CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatMeleeAttackEvent {
public:
  Actor *pAttacker;
  Actor *pTarget;
};

class CombatBehaviorContextChargingMovement {
public:
  char closeMovementData[0x50];
  float fTimeNearTargetWithoutHitting;

  void ProcessEvent(const CombatMeleeAttackEvent &arEvent);
};

// src: PC_PDB_2019 0x140846c10
void CombatBehaviorContextChargingMovement::ProcessEvent(
    const CombatMeleeAttackEvent &arEvent) {
  if (arEvent.pAttacker && arEvent.pTarget) {
    ActorRef spattacker(
        CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
    Actor *attacker = spattacker.actor;
    ActorRef sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->Target());
    Actor *target = sptarget.actor;
    if (arEvent.pTarget == target && arEvent.pAttacker == attacker)
      fTimeNearTargetWithoutHitting = 0.0f;
  }
}
}   // namespace ns_CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent

// @f4 0x140846f30  game/ai/combat/CombatBehaviorChargingMovement.cpp:838
namespace ns_CombatBehaviorContextChargingMovement_CalcAllowSprintChance {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct CombatActor
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t formState;
    NiRefObject handle;
};

struct CombatTarget
{
    uint8_t targetState[0x68];
    uint32_t actorHandle;
    uint8_t threatState[0x178 - 0x6c];
    CombatActor* actor;
};

struct CombatGroup
{
    uint8_t groupState[0x68];
    CombatTarget* target;
};

struct CombatContext
{
    uint8_t contextState[0x158];
    CombatGroup* group;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const float real_3f800000;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, CombatActor** actor) throw();
float CombatAIFormulas_CalcFlipThrowProbability(CombatActor* actor) throw();
float CombatAIFormulas_CalcSprintChargeProbability(CombatActor* actor) throw();

struct TargetLookup
{
    CombatActor* acquired;
    CombatActor* actor;
    CombatActor* direct;
    uint32_t handle;

    TargetLookup(CombatActor* current, const uint32_t& selected)
    {
        direct = current;
        const uint32_t value = selected;
        acquired = 0;
        handle = value;
        if (value)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &acquired);
            current = acquired;
        }
        actor = current;
    }

    void Release(CombatActor* owned) const
    {
        if (owned)
            owned->handle.Release();
    }
};

struct CombatBehaviorContextChargingMovement
{
    float CombatBehaviorContextChargingMovement_CalcAllowSprintChance();
};

float CombatBehaviorContextChargingMovement::CombatBehaviorContextChargingMovement_CalcAllowSprintChance()
{
    CombatTarget* target = CombatBehaviorController_pCurrentThread->group->target;
    uint32_t targetHandle = target->actorHandle;
    CombatActor* actor = target->actor;
    float ratio = 0.0f;
    TargetLookup spattacker(actor, actor ? BSUntypedPointerHandle_21_5_hNull : targetHandle);
    CombatActor* owned = spattacker.acquired;
    CombatActor* selected = spattacker.actor;
    if (selected)
    {
        const float remainder = real_3f800000 - CombatAIFormulas_CalcFlipThrowProbability(selected);
        ratio = CombatAIFormulas_CalcSprintChargeProbability(selected) / remainder;
    }
    spattacker.Release(owned);
    return ratio;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcAllowSprintChance

// @f4 0x140847160  game/ai/combat/CombatBehaviorChargingMovement.cpp:623
namespace ns_CombatBehaviorContextChargingMovement_CalcFlipDynamicObjectChance {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

float CombatAIFormulas_CalcFlipThrowProbability(Actor* apActor) throw();   // the actor's chance to flip a dynamic object

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement, 112 bytes: bKeepTryingToFlipThrow at 0x54)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckShouldFlipThrow(bool abForce) throw();
    float CalcFlipDynamicObjectChance();

    char cContextData[0x54];
    bool bKeepTryingToFlipThrow;   // 0x54
};

// The chance that the attacker flips a dynamic object near its target (certain while it keeps trying to).
// src: PC_PDB_2019 0x140847160
float CombatBehaviorContextChargingMovement::CalcFlipDynamicObjectChance()
{
    float fChance = 0.0f;
    if (!bKeepTryingToFlipThrow)
    {
        CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pCombatController->GetAttacker());
        if (spattacker.pActor && CheckShouldFlipThrow(false))
            fChance = CombatAIFormulas_CalcFlipThrowProbability(spattacker.pActor);
        return fChance;
    }
    return 1.0f;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcFlipDynamicObjectChance

// @f4 0x140847470  game/ai/combat/CombatBehaviorChargingMovement.cpp:678
namespace ns_CombatBehaviorContextChargingMovement_CalcFlipVeryNearDynamicObjectChance {
class CombatBehaviorContextChargingMovement;
extern float real_3f800000;  // the value when the test passes

bool CombatBehaviorContextChargingMovement_CheckShouldFlipThrow(void* object, bool flag);  // the test

// src: reasoned name. real_3f800000 when the object passes 0x1408479b0 (with true), else 0.
float CombatBehaviorContextChargingMovement_CalcFlipVeryNearDynamicObjectChance(CombatBehaviorContextChargingMovement* object)
{
    if (CombatBehaviorContextChargingMovement_CheckShouldFlipThrow(object, true)) {
        return real_3f800000;
    }
    return 0.0f;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CalcFlipVeryNearDynamicObjectChance

// @f4 0x140847de0  game/ai/combat/CombatBehaviorChargingMovement.cpp:524
namespace ns_CombatBehaviorContextChargingMovement_CheckDisengage {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorController
{
    char cData[0x68];
    CombatController* pCombatController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorController* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

extern float AITimer_fTimer;   // the current combat AI time

float CombatAIFormulas_CalcDisengageProbability(Actor* apActor) throw();   // the actor's chance to disengage from a charge

namespace BSRandom
{
    float Float0To1() throw();
}

// src: PC_PDB_2019 (AITimeStamp: a moment on the combat AI clock)
struct AITimeStamp
{
    float fTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement, 112 bytes: AllowDisengage at 0x44)
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckDisengage() const;

    char cContextData[0x44];
    AITimeStamp AllowDisengage;   // 0x44
};

// Whether the attacker breaks off its charge: once disengaging is allowed, with its disengage chance.
// src: PC_PDB_2019 0x140847de0
bool CombatBehaviorContextChargingMovement::CheckDisengage() const
{
    bool bDisengage = false;
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pCombatController->GetAttacker());
    if (!(AllowDisengage.fTime - AITimer_fTimer > 0.0f) && spattacker.pActor)
        bDisengage = CombatAIFormulas_CalcDisengageProbability(spattacker.pActor) >= BSRandom::Float0To1();
    return bDisengage;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CheckDisengage

// @f4 0x140848120  game/ai/combat/CombatBehaviorChargingMovement.cpp:880
namespace ns_CombatBehaviorContextChargingMovement_QCanStartSideswipe {
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned name. A timed object with its end time at +0x3c.
struct CombatBehaviorContextChargingMovement {
    char unk00[0x3c];
    float AllowSideswipe;  // 3C
    bool QCanStartSideswipe();
};

bool CombatBehaviorContextChargingMovement_QCanSideswipe(CombatBehaviorContextChargingMovement* check);  // the check

// src: reasoned name. Whether the time is up and the check passes.
bool CombatBehaviorContextChargingMovement::QCanStartSideswipe()
{
    return !(AllowSideswipe - AITimer_fTimer > 0.0f) && CombatBehaviorContextChargingMovement_QCanSideswipe(this);
}
}   // namespace ns_CombatBehaviorContextChargingMovement_QCanStartSideswipe

// @f4 0x140848160  game/ai/combat/CombatBehaviorChargingMovement.cpp:886
namespace ns_CombatBehaviorContextChargingMovement_QCanSideswipe {
// src: PC_PDB_2019 0x140848160
// CombatBehaviorContextChargingMovement::QCanSideswipe: the thread's current combat attacker may sideswipe when its
// combat style allows it and it is not mobility-crippled.


// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20

    // src: PC_PDB_2019 (Actor::GetMobilityCrippled)
    unsigned char GetMobilityCrippled() const throw();
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat style settings the controller uses.
struct CombatState
{
    char unk00[0x22];
    bool bTargetKnown;   // 22
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x48];
    CombatState* pStyleData;  // 048
    char unk050[0x68 - 0x50];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorController
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorController* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

class CombatBehaviorContextChargingMovement
{
public:
    bool QCanSideswipe() const throw();
};

bool CombatBehaviorContextChargingMovement::QCanSideswipe() const throw()
{
    bool bCanSideswipe = false;
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    if (spattacker.pActor)
        bCanSideswipe = CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->pStyleData->bTargetKnown && !spattacker.pActor->GetMobilityCrippled();
    return bCanSideswipe;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_QCanSideswipe

// @f4 0x140848260  game/ai/combat/CombatBehaviorChargingMovement.cpp:898
namespace ns_CombatBehaviorContextChargingMovement_ResetTooLongWithoutHittingTimer {
struct CombatBehaviorContextChargingMovement
{
    unsigned char unknown[0x50];
    unsigned fTimeNearTargetWithoutHitting;
    void ResetTooLongWithoutHittingTimer();
};

void CombatBehaviorContextChargingMovement::ResetTooLongWithoutHittingTimer()
{
    fTimeNearTargetWithoutHitting = 0;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_ResetTooLongWithoutHittingTimer

// @f4 0x1408482d0  game/ai/combat/CombatBehaviorChargingMovement.cpp:911
namespace ns_CombatBehaviorContextChargingMovement_SetMoveTarget {
struct Actor
{
    uint8_t unknown000[0x28];
    uint32_t m_uiRefCount;
};

struct CombatBehaviorContextChargingMovement
{
    uint8_t unknown000[0x20];
    uint32_t hMoveTarget;
    void SetMoveTarget(Actor* source);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* result);

void CombatBehaviorContextChargingMovement::SetMoveTarget(Actor* apTarget)
{
    uint32_t field;
    if (apTarget && (apTarget->m_uiRefCount & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&field);
    hMoveTarget = field;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_SetMoveTarget

// @f4 0x140848320  game/ai/combat/CombatBehaviorChargingMovement.cpp:918
namespace ns_CombatBehaviorContextChargingMovement_CheckMoveTarget {
struct NiRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Actor {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void Slot8D();
    virtual void Slot8E();
    virtual void Slot8F();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot9A();
    virtual void Slot9B();
    virtual void Slot9C();
    virtual void Slot9D();
    virtual void Slot9E();
    virtual void Slot9F();
    virtual void SlotA0();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void SlotA3();
    virtual void SlotA4();
    virtual void SlotA5();
    virtual void SlotA6();
    virtual void SlotA7();
    virtual void SlotA8();
    virtual void SlotA9();
    virtual void SlotAA();
    virtual void SlotAB();
    virtual void SlotAC();
    virtual void SlotAD();
    virtual void SlotAE();
    virtual void SlotAF();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void SlotB7();
    virtual void SlotB8();
    virtual void SlotB9();
    virtual void SlotBA();
    virtual void SlotBB();
    virtual void SlotBC();
    virtual void SlotBD();
    virtual void SlotBE();
    virtual void SlotBF();
    virtual bool Check(int mode);
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject handleCount;
};

struct CombatBehaviorContextChargingMovement {
    uint64_t spAimController;
    uint64_t spTargetLocation;
    uint64_t unk10;
    uint64_t spChargeTargetLocation;
    uint32_t hMoveTarget;
    bool CheckMoveTarget();
};

struct ReferenceSlot {
    Actor* ref;
    void* unk08;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, ReferenceSlot* out);

bool CombatBehaviorContextChargingMovement::CheckMoveTarget()
{
    uint32_t handle = hMoveTarget;
    ReferenceSlot spmoveTarget;
    spmoveTarget.ref = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmoveTarget);
    Actor* held = spmoveTarget.ref;
    bool result;
    if (held && !held->Check(0))
        result = true;
    else
        result = false;
    if (held) {
        NiRefObject* h = &held->handleCount;
        if (((_InterlockedExchangeAdd((long*)&h->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            h->DeleteThis();
    }
    return result;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_CheckMoveTarget

// @f4 0x140848570  game/ai/combat/CombatBehaviorChargingMovement.cpp:969
namespace ns_CombatBehaviorContextChargingMovement_LoadGame {
// src: PC_PDB_2019 0x140848570 (declaration types; members are read and written at byte offsets)

bool BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(uint8_t*, uint8_t*);
bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint8_t*, uint8_t*);
uint8_t* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint8_t*);
void CombatProblematicTargets_LoadGame(uint8_t*, uint8_t*);
void BGSLoadGameBuffer_LoadDataEndian(uint8_t*, uint8_t*, uint32_t, uint32_t);
void AITimeStamp_LoadGame(uint8_t*, uint8_t*);
void CombatBehaviorContextCloseMovement_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorContextChargingMovement_LoadGame(uint8_t* self, uint8_t* apLoadGameBuffer)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* combatObjectSaveLoadManager;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint8_t* combatObjectSaveLoadManager2;
    uint64_t t4;
    int32_t interlockedDecrement2;
    uint64_t t6;
    uint64_t r7;
    CombatBehaviorContextCloseMovement_LoadGame(self, apLoadGameBuffer);
    combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t1 = *(uint64_t *)&((fields::CombatBehaviorContextChargingMovement *)self)->spChargeTargetLocation_m_pObject;
    if ((t1 != (uint64_t)combatObjectSaveLoadManager)) {
        if (((uint64_t)combatObjectSaveLoadManager != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager + 0x8));
            v0 = combatObjectSaveLoadManager;
        } else {
            v0 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorContextChargingMovement *)self)->spChargeTargetLocation_m_pObject = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    combatObjectSaveLoadManager2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    t4 = *(uint64_t *)&((fields::CombatBehaviorContextChargingMovement *)self)->spPriorityTarget_m_pObject;
    if ((t4 != (uint64_t)combatObjectSaveLoadManager2)) {
        if (((uint64_t)combatObjectSaveLoadManager2 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(combatObjectSaveLoadManager2 + 0x8));
            v1 = combatObjectSaveLoadManager2;
        } else {
            v1 = 0;
        }
        *(uint64_t *)&((fields::CombatBehaviorContextChargingMovement *)self)->spPriorityTarget_m_pObject = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    AITimeStamp_LoadGame((self + 0x30), apLoadGameBuffer);
    AITimeStamp_LoadGame((self + 0x34), apLoadGameBuffer);
    AITimeStamp_LoadGame((self + 0x38), apLoadGameBuffer);
    AITimeStamp_LoadGame((self + 0x3c), apLoadGameBuffer);
    AITimeStamp_LoadGame((self + 0x40), apLoadGameBuffer);
    t6 = *(uint64_t*)(apLoadGameBuffer);
    r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))(apLoadGameBuffer);
    if (((uint8_t)r7 >= (uint8_t)0x6)) {
        AITimeStamp_LoadGame((self + 0x44), apLoadGameBuffer);
    }
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, (self + 0x48));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0x50), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0x4c), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, (self + 0x54), 1, 1);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, (self + 0x20));
    CombatProblematicTargets_LoadGame((self + 0x58), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextChargingMovement_LoadGame

// @f4 0x1408486c0  game/ai/combat/CombatBehaviorChargingMovement.cpp:929
namespace ns_CombatBehaviorContextChargingMovement_AddProblematicFlipThrowTarget {
// src: reasoned name. An object with a value tracker at +0x58 and a pending flag at +0x54.
struct CombatBehaviorContextChargingMovement {
    char unk00[0x54];
    bool bKeepTryingToFlipThrow;     // 54
    char unk55[3];
    char tracker[8];  // 58
    void AddProblematicFlipThrowTarget(const uint32_t* value);
};

extern float fCombatChargingProblematicTargetIgnoreSeconds_uValue_str;  // the rate the tracker uses

void CombatProblematicTargets_Add(void* tracker, const uint32_t* value, float rate);  // feeds the tracker

// src: reasoned name. Feeds a copy of the value to the tracker at the usual rate and clears the pending flag.
void CombatBehaviorContextChargingMovement::AddProblematicFlipThrowTarget(const uint32_t* ahRef)
{
    uint32_t copy = *ahRef;
    CombatProblematicTargets_Add(tracker, &copy, fCombatChargingProblematicTargetIgnoreSeconds_uValue_str);
    bKeepTryingToFlipThrow = false;
}
}   // namespace ns_CombatBehaviorContextChargingMovement_AddProblematicFlipThrowTarget

// @f4 0x140848700  game/ai/combat/CombatBehaviorChargingMovement.cpp:938
// src: reasoned name. A set at +0x58 of its owner keyed by 32-bit ids.
class IdSet {
public:
    void CombatProblematicTargets_QContains(uint32_t* id);  // works on the id through its address
};

// src: reasoned name. An owner with its id set at +0x58.
class IdSetOwner {
public:
    void CombatBehaviorContextChargingMovement_IsFlipThrowTargetProblematic(const uint32_t& id);

    char unk00[0x58];
    IdSet ids;  // 58
};

// Passes a copy of the id to the set.
void IdSetOwner::CombatBehaviorContextChargingMovement_IsFlipThrowTargetProblematic(const uint32_t& id)
{
    uint32_t copy = id;
    ids.CombatProblematicTargets_QContains(&copy);
}

// @f4 0x140849160  game/ai/combat/CombatBehaviorChargingMovement.cpp:1752
namespace ns_CombatBehaviorSideswipe_ProcessEvent {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
    void ProcessEvent(const void* /*event*/);
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
void CombatBehaviorSideswipe::ProcessEvent(const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && spPath != nullptr && ShouldStopForContactEvent(current) != 0)
    {
        CombatPath_Stop(spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorSideswipe_ProcessEvent

// @f4 0x140849260  game/ai/combat/CombatBehaviorChargingMovement.cpp:1767
namespace ns_CombatBehaviorSideswipe_SaveGame {
struct BGSSaveFormBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);
void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* writer, void* ptr);

class CombatPath;
class CombatDisableAimController;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;
class CombatChargingSearchData;
struct CombatBehaviorSideswipe
{
    uint32_t pad00;
    uint32_t pad04;
    CombatPath* spPath;
    CombatDisableAimController* spAimController;
    CombatTargetLocationSearch* spTargetLocationSearch;
    CombatTargetLocationSearchResult* spTargetLocationSearchResult;
    CombatChargingSearchData* spSearchData;
    uint32_t uiConsecutiveSideswipePathFailures;

    void CombatBehaviorSideswipe_SaveGame(BGSSaveFormBuffer* writer);
};

void CombatBehaviorSideswipe::CombatBehaviorSideswipe_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spTargetLocationSearch);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spTargetLocationSearchResult);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spSearchData);
    uint32_t value = uiConsecutiveSideswipePathFailures;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorSideswipe_SaveGame

// @f4 0x1408492f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1782
namespace ns_CombatBehaviorSideswipe_LoadGame {
class BGSLoadFormBuffer;
// Refcounted combat object; the first two vtable slots are its destructor and DeleteThis. // src: PDB 1.10.155
struct CombatObject
{
    virtual ~CombatObject() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +0x08
};

// CombatBehaviorSideswipe // src: PDB 1.10.155
struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatObject* spPath;                      // +0x08
    CombatObject* spAimController;             // +0x10
    CombatObject* spTargetLocationSearch;      // +0x18
    CombatObject* spTargetLocationSearchResult;// +0x20
    CombatObject* spSearchData;                // +0x28
    unsigned int uiConsecutiveSideswipePathFailures; // +0x30
    void LoadGame(BGSLoadFormBuffer* loadGameBuffer);
};

CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* loadGameBuffer);
void BGSLoadGameBuffer_LoadDataEndian(void* loadGameBuffer, void* data, unsigned int length, unsigned int count);

// CombatBehaviorSideswipe::LoadGame // src: PDB 1.10.155
void CombatBehaviorSideswipe::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatObject* loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatObject* previous = spPath;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        spPath = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    previous = spAimController;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        spAimController = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    previous = spTargetLocationSearch;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        spTargetLocationSearch = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    previous = spTargetLocationSearchResult;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        spTargetLocationSearchResult = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    previous = spSearchData;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        spSearchData = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiConsecutiveSideswipePathFailures, 4, 4);
}
}   // namespace ns_CombatBehaviorSideswipe_LoadGame

// @f4 0x140849440  game/ai/combat/CombatBehaviorChargingMovement.cpp:1981
namespace ns_CombatBehaviorWithdraw_ctor_CombatBehaviorChargingMovement {
// The small sub-object that the owner hands to the engine.  src: reasoned name
struct SubObject {
    uint8_t bytes[3];  // +0x00
};

// The object this initialiser fills in.  src: reasoned name
struct Owner {
    uint8_t flag;         // +0x00
    SubObject sub;        // +0x01
    uint32_t firstFive;   // +0x04
    uint32_t secondFive;  // +0x08
    void* pointer10;      // +0x10
    void* pointer18;      // +0x18
    void* pointer20;      // +0x20
    uint8_t lastFlag;     // +0x28
};

extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(void* subObject);

// Initialises the owner and its sub-object.  src: reasoned name
Owner* InitOwner(Owner* self)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(&self->sub);

    self->firstFive = 5;
    self->secondFive = 5;

    // The three references and the trailing flag are cleared as one block.
    memset(&self->pointer10, 0, sizeof(self->pointer10) * 3 + sizeof(self->lastFlag));

    return self;
}
}   // namespace ns_CombatBehaviorWithdraw_ctor_CombatBehaviorChargingMovement

// @f4 0x140849480  game/ai/combat/CombatBehaviorChargingMovement.cpp:1990
namespace ns_CombatBehaviorWithdraw_ctor_CombatPath {
// src: reasoned name. A record: a part built at +1, two words, three cleared pointers and a flag.
struct CombatBehaviorWithdraw {
    uint8_t unk00;        // 00
    char part[3];         // 01
    uint32_t eSpeed;       // 04
    uint32_t eGoalSpeed;      // 08
    char unk0C[4];
    void* pointers[3];    // 10
    bool bRelentMode;            // 28
};

void CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(void* part);  // builds the part

// src: reasoned name (a constructor, written out). Builds the part, stores both words and the flag and clears the
// pointers; returns the record.
CombatBehaviorWithdraw* CombatBehaviorWithdraw_ctor(CombatBehaviorWithdraw* record, uint32_t aeSpeed, uint32_t aeGoalSpeed, bool abRelentMode)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(record->part);
    record->eSpeed = aeSpeed;
    record->eGoalSpeed = aeGoalSpeed;
    record->pointers[0] = 0;
    record->pointers[1] = 0;
    record->pointers[2] = 0;
    record->bRelentMode = abRelentMode;
    return record;
}
}   // namespace ns_CombatBehaviorWithdraw_ctor_CombatPath

// @f4 0x140849780  game/ai/combat/CombatBehaviorChargingMovement.cpp:2019
namespace ns_CombatBehaviorWithdraw_Update {
// src: modding community reference-counted object layout
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

// src: modding community packed handle reference count
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    template <class T, class S>
    unsigned int DecRefCountThen(T*& reloaded, S& source)
    {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&refCount));
        if ((count & 0x3ff) == 0) {
            DeleteThis();
            reloaded = source.GetAcquiredPointer();
        } else {
            reloaded = source.GetAcquiredPointer();
        }
        return count;
    }
};

// src: modding community reference hierarchy
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR {
public:
    bool IsMovementAnimationDriven() const;
};

// src: modding community intrusive pointer layout
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool HasValue() const { return value != 0; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool HasValue() const { return handle.HasValue(); }

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor>& handle, NiPointer<Actor>& result);

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* ptr, const BSPointerHandle<T>& handle) : ptr(ptr), handle(handle) {}

    T* ptr;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x1410332f0
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const CombatHandlePtrProxy<T>& source)
    {
        T* resolved = source.ptr;
        if (source.handle.HasValue()) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(source.handle, smartPtr);
            resolved = smartPtr.get();
        }
        ptr = resolved;
    }
    T* Resolve(const CombatHandlePtrProxy<T>& source, T*& acquired)
    {
        acquired = 0;
        if (source.handle.HasValue()) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, smartPtr);
            acquired = smartPtr.get();
            ptr = acquired;
        } else {
            ptr = source.ptr;
        }
        return ptr;
    }

    T* GetAcquiredPointer() const { return smartPtr.get(); }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    NiPointer<T> smartPtr;
    T* ptr;
};

// src: reasoned names for the controller's actor handles and borrowed references
class CombatController {
    std::aligned_storage<0x68, 8>::type controllerData;
    BSPointerHandle<Actor> attackerHandle;
    BSPointerHandle<Actor> targetHandle;
    std::aligned_storage<0x108, 8>::type combatState;
    Actor* attackerOverride;
    Actor* targetOverride;

public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        BSPointerHandle<Actor> handle = attackerHandle;
        Actor* attacker = attackerOverride;
        return CombatHandlePtrProxy<Actor>(attacker, attacker ? BSUntypedPointerHandle_21_5_hNull : handle);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        BSPointerHandle<Actor> handle = targetHandle;
        Actor* target = targetOverride;
        return CombatHandlePtrProxy<Actor>(target, target ? BSUntypedPointerHandle_21_5_hNull : handle);
    }
};

// src: reasoned names for the controller used by the active behavior thread
class CombatBehaviorController {
    std::aligned_storage<0x68, 8>::type controllerData;

public:
    CombatController* combatController;
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread {
    std::aligned_storage<0x158, 8>::type threadState;

public:
    CombatBehaviorController* behaviorController;

    void SetFailed(bool failed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x140848320
class CombatBehaviorContextChargingMovement {
public:
    bool CheckMoveTarget() const;
};


template <class Context, class Action>
class CombatBehaviorContextChild : public Action {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {};

class CombatNonSupportContactEvent;

template <class Action, class Event>
class CombatBehaviorEventSink {};

// src: PC_PDB_2019 0x1411d8f80
class CombatPath {
public:
    enum SPEED { kDefaultSpeed };
    enum STATE {
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual bool GetPathDestination(class BSPathingLocation& destination) const;
    virtual bool GetPathDistance(float& distance) const;
    virtual bool CalculatePathLocation(float distance, class NiPoint3& location) const;
    virtual void Update();

    STATE GetState() const { return state; }
    void DecRefCount();

private:
    long refCount;
    unsigned int pathFlags;
    unsigned int requestID;
    STATE state;
};

class CombatAimController;
class CombatDisableActionController;

// src: PC_PDB_2019 0x140849780
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent> {
public:
    void Update();
    void Initialize();

private:
    CombatPath::SPEED eSpeed;
    CombatPath::SPEED eGoalSpeed;
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatDisableActionController> spDisableActionController;
    bool bRelentMode;
};

// src: PC_PDB_2019 0x14123c6e0
class CombatAIFormulas {
public:
    static float CalcRelentDistance(Actor* attacker, Actor* target);
};

float CombatAIFormulas_CalcChargeDistance(Actor* attacker, Actor* target);

// src: PC_PDB_2019 0x1410b6a90
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* attacker, const TESObjectREFR* target);
};

// src: PC_PDB_2019 0x140849780
void CombatBehaviorWithdraw::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->behaviorController->combatController->GetAttacker());
    Actor* const attacker = spattacker;
    Actor* attackerRef = spattacker.GetAcquiredPointer();
    if (!spPath.get()) {
        if ((reinterpret_cast<uintptr_t>(attacker) & 1) != 0) {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        } else {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        }
    }

    if (spPath.get()) {
        spPath->Update();
        if (spPath->GetState() == CombatPath::kFailed) {
            CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
            thread->SetFailed(true);
            thread->Ascend();
        } else {
            const CombatPath* __restrict pPath = spPath.get();
            if (static_cast<unsigned int>(pPath->GetState()) - CombatPath::kFirstActiveState <=
                    CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
                GetContext()->CheckMoveTarget()) {
            CombatHandlePtr<Actor> sptarget;
            Actor* targetRef;
            Actor* const target = sptarget.Resolve(
                CombatBehaviorController_pCurrentThread->behaviorController->combatController->GetTarget(), targetRef);
            float distance = CombatAIFormulas_CalcChargeDistance(attacker, target);
            if (bRelentMode) {
                const float relentDistance = CombatAIFormulas::CalcRelentDistance(attacker, target);
                if (!(distance > relentDistance))
                    distance = relentDistance;
            }

            if (CombatUtilities::CalculateDistanceSquared(attacker, target) >= distance * distance)
                CombatBehaviorController_pCurrentThread->Ascend();
            if (targetRef)
                targetRef->DecRefCountThen(attackerRef, spattacker);
            } else {
                CombatBehaviorController_pCurrentThread->Ascend();
            }
        }
    }
    if (attackerRef) {
        if ((reinterpret_cast<uintptr_t>(attackerRef) & 1) != 0)
            attackerRef->DecRefCount();
        else
            attackerRef->DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorWithdraw_Update

// @f4 0x140849ee0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2093
namespace ns_CombatBehaviorWithdraw_SaveGame {
struct BGSSaveFormBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

void BGSSaveGameBuffer_SaveDataEndian(BGSSaveFormBuffer* writer, const void* src, uint32_t elemSize, uint32_t count, int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);
void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* writer, void* ptr);

class CombatPath;
class CombatAimController;
class CombatDisableActionController;
struct CombatBehaviorWithdraw
{
    uint32_t pad00;
    uint32_t eSpeed;
    uint32_t eGoalSpeed;
    uint32_t pad0c;
    CombatPath* spPath;
    CombatAimController* spAimController;
    CombatDisableActionController* spDisableActionController;
    uint8_t bRelentMode;

    void CombatBehaviorWithdraw_SaveGame(BGSSaveFormBuffer* writer);
};

void CombatBehaviorWithdraw::CombatBehaviorWithdraw_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spDisableActionController);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &eSpeed, 4, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &eGoalSpeed, 4, 4, 0);
    uint8_t value = bRelentMode;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 1;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorWithdraw_SaveGame

// @f4 0x140849f90  game/ai/combat/CombatBehaviorChargingMovement.cpp:2108
namespace ns_CombatBehaviorWithdraw_LoadGame {
class BGSLoadFormBuffer;
class NiRefObject {
public:
    virtual void Unknown();
    virtual void Destroy();
    void DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            Destroy();
        }
    }

    long m_uiRefCount;
};

struct RefPointer {
    NiRefObject* object;
    RefPointer& operator=(NiRefObject* value)
    {
        NiRefObject* previous = object;
        if (previous != value) {
            if (value) {
                _InterlockedIncrement(&value->m_uiRefCount);
            }
            object = value;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
};

struct CombatBehaviorWithdraw {
    uint32_t field00;
    uint32_t eSpeed;
    uint32_t eGoalSpeed;
    RefPointer spPath;
    RefPointer spAimController;
    RefPointer spDisableActionController;
    uint8_t bRelentMode;
    void CombatBehaviorWithdraw_LoadGame(BGSLoadFormBuffer* source);
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);
void BGSLoadGameBuffer_LoadDataEndian(void* source, void* value, uint32_t size, uint32_t alignment);

void CombatBehaviorWithdraw::CombatBehaviorWithdraw_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    spAimController = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    spDisableActionController = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eSpeed, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eGoalSpeed, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bRelentMode, 1, 1);
}
}   // namespace ns_CombatBehaviorWithdraw_LoadGame

// @f4 0x14084a500  game/ai/combat/CombatBehaviorChargingMovement.cpp:2150
namespace ns_CombatBehaviorChargePast_BuildPath {
// The shared Actor header lacks GetLocationOnActor. Only the bases
// needed for the handle reference count are described here.
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;
};
class HandleManager;
class CombatController;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

// The handle copy constructor preserves the order of the cached actor and handle reads.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// Partial layouts for the fields used by this movement action.

class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint16_t uiUnknown20;  // meaning unknown
    bool bUnknown22;       // meaning unknown
};

class CombatInventory
{
public:
    unsigned char unknown00[0x1B4];

    float fOptimalMinRange;                                       // +1B4
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    unsigned char unknown00[0x48];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    unsigned char unknown58[0x10];

    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    unsigned char unknown70[0x108];

    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorController
{
public:
    unsigned char unknown00[0x68];
    CombatController* pCombatController;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    unsigned char unknown00[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

float Actor_GetWidth(Actor* apActor);  // Actor::GetActorWidthOrRefDiameter (not bound in the map)

class CombatPathingRequest
{
public:
    uint64_t uiUnknown00[0x12];  // placeholder
    float fSpeed;                // +90
};

class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
public:
    enum SPEED : int
    {
        SPEED_5 = 5
    };

    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void Start();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* GetPathingRequest() const;

    static float GetNormalizedSpeed(SPEED aeSpeed);
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aFlags);
};

// Only the zero-initialized options word is observed here.
struct CommandOptions
{
    struct Flags { unsigned int value; } data;
    CommandOptions() { data.value = 0; }
};

class CombatAimControllerBase : public NiRefObject
{
public:
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int;

    CombatController* pCombatController;               // +10
    NiPoint3 AimLocation;                              // +18
    BSPointerHandle<TESObjectREFR> hTarget;            // +24
    PRIORITY ePriority;                                // +28
    PRIORITY eCurrentPriority;                         // +2C
    unsigned int uiOwnerID;                            // +30
    CombatFlagsT<int> Flags;                           // +34
    AITimer UpdateTimer;                               // +38
};

class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(void* apCombatController, unsigned int auiOwnerID, CommandOptions aOptions) throw();
};

extern const float fCombatChargingChargePastRunRangeMult_uValue_str;
extern const float fCombatChargingChargePastSprintRangeMult_uValue_str;

class CombatBehaviorChargePast
{
public:
    bool BuildPath();
    NiPoint3A CalculateDestination() throw();

    unsigned char ucBases[0x10];                    // the two base classes
    __declspec(align(16)) NiPoint3A SavedTargetPos;                       // +0x10
    NiPointer<CombatPath> spPath;                   // +0x20
    NiPointer<CombatAimController> spAimController;  // +0x28
    bool bSide;                                     // +0x30
    bool bFront;                                    // +0x31
    bool Sprint;                                    // +0x32
};

template <class T>
__forceinline void ReleaseHandleRef(NiPointer<T>& arsp)
{
    T* p = arsp;
    if (p)
        p->DecRefCount();
}

// src: PC_PDB_2019 0x14084a500
bool CombatBehaviorChargePast::BuildPath()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
    bool bResult = spattacker.pPointer && sptarget.pPointer && CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bUnknown22;
    if (bResult)
    {
        const NiPoint3& attackerLocation = spattacker.pPointer->GetLocationOnActor();
        float fX = attackerLocation.x;
        float fY = attackerLocation.y;
        float fZ = attackerLocation.z;
        const NiPoint3& targetLocation = sptarget.pPointer->GetLocationOnActor();
        fY -= targetLocation.y;
        fX -= targetLocation.x;
        fZ -= targetLocation.z;
        CombatInventory* pInventory = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatInventory;
        // Separate thresholds keep sprinting stable as the distance changes.
        if (Sprint)
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = fCombatChargingChargePastRunRangeMult_uValue_str * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if (!((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) >= 0.0f))
                Sprint = false;
        }
        else
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = fCombatChargingChargePastSprintRangeMult_uValue_str * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if ((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) > 0.0f)
                Sprint = true;
        }

        float fRadius = Actor_GetWidth(spattacker.pPointer);
        __declspec(align(16)) NiPoint3A destination = CalculateDestination();
        spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, destination, fRadius, Sprint ? 7 : 5);
        spPath->GetPathingRequest()->fSpeed = CombatPath::GetNormalizedSpeed(CombatPath::SPEED_5);
        spPath->Start();
        SavedTargetPos.NiPoint3::operator=(sptarget.pPointer->GetLocationOnActor());
        if (!spAimController)
        {
            void* storage = MemoryManager::Instance().Allocate(sizeof(CombatDisableAimController), 0, false);
            CombatDisableAimController* aim = 0;
            if (storage)
            {
                CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
                aim = new (storage) CombatDisableAimController(controller, 6, CommandOptions());
            }
            spAimController = aim;
        }
    }
    ReleaseHandleRef(sptarget.spPointer);
    ReleaseHandleRef(spattacker.spPointer);
    return bResult;
}
}   // namespace ns_CombatBehaviorChargePast_BuildPath

// @f4 0x14084a910  game/ai/combat/CombatBehaviorChargingMovement.cpp:2195
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorChargePast_CalculateDestination {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    explicit NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class TESBoundObject;

struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;   // 0x0
    NiPoint3A Location;   // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class CombatController;
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    signed char cNotifying;                              // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BGSWorldLocation GetWorldLocation() const;

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};


class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;

class bhkNonSupportContactEvent;
class bhkCharacterController;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>
{
};
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern unsigned int CombatEventT_CombatMeleeAttackEvent_uiEventID;
extern unsigned int CombatEventT_CombatActorHitEvent_uiEventID;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
template<class Event> unsigned int EventID();
template<> inline unsigned int EventID<const CombatActorHitEvent>() { return CombatEventT_CombatActorHitEvent_uiEventID; }
template<> inline unsigned int EventID<const CombatMeleeAttackEvent>() { return CombatEventT_CombatMeleeAttackEvent_uiEventID; }

CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatPtr*, CombatBehaviorThread*, const void*);

template<class Owner, class Event>
class CombatBehaviorEventSink
{
public:
    ~CombatBehaviorEventSink()
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        Owner* context = this;
        CombatEventSource* source = thread->pController->pCombatController;
        CombatPtr ptr;
        const CombatPtr& owner = *CombatPtr_ctor_CombatBehaviorThread(&ptr, thread, context);
        source->Unregister(EventID<Event>(), owner);
    }
};

// src: PC_PDB_2019 0x140d86590
float Actor_GetWidth(const TESObjectREFR* apRef);

// The axis the sideways charge offset is taken across.
extern const NiPoint3 NiPoint3_UNIT_Z;
// Every component infinite: a normalized vector whose length overflowed is dropped.
extern const __m128 DirectX_g_XMInfinity;

class CombatPath;
class CombatAimController;

// src: PC_PDB_2019 CombatBehaviorChargePast (bases omitted; the fields used here)
class CombatBehaviorChargePast
{
public:
    NiPoint3A CalculateDestination();

    unsigned char ucBases[0x10];                    // the two base classes
    NiPoint3A SavedTargetPos;                       // +0x10
    NiPointer<CombatPath> spPath;                   // +0x20
    NiPointer<CombatAimController> spAimController;  // +0x28
    bool bSide;                                     // +0x30
    bool bFront;                                    // +0x31
    bool Sprint;                                    // +0x32
};

// src: PC_PDB_2019 0x14084a910

__forceinline DirectX::XMVECTOR NormalizeOrZero(DirectX::FXMVECTOR v)
{
    using namespace DirectX;
    XMVECTOR length = _mm_sqrt_ps(XMVector3Dot(v, v));
    XMVECTOR result = _mm_div_ps(v, length);
    XMVECTOR zeroMask = _mm_cmpneq_ps(length, _mm_setzero_ps());
    XMVECTOR infMask = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    result = _mm_and_ps(result, zeroMask);
    result = _mm_and_ps(result, infMask);
    return result;
}

NiPoint3A CombatBehaviorChargePast::CalculateDestination()
{
    using namespace DirectX;

    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());

    float fAttackerWidth = Actor_GetWidth(spattacker.pPointer);
    float fTargetWidth = Actor_GetWidth(sptarget.pPointer);

    NiPoint3A destination(sptarget.pPointer->data.Location);
    XMVECTOR targetPos = destination;
    float fOffset = fAttackerWidth + fTargetWidth;
    NiPoint3A toTarget(XMVectorSubtract(targetPos, NiPoint3A(spattacker.pPointer->GetWorldLocation().Point)));

    NiPoint3A offsetVec;
    if (bFront)
    {
        _mm_store_ps(&offsetVec.x, NormalizeOrZero(toTarget));
        _mm_store_ps(&offsetVec.x, _mm_mul_ps(offsetVec, _mm_set_ps1(fOffset)));
    }
    else
    {
        XMVECTOR side = XMVector3Cross(toTarget, NiPoint3A(NiPoint3_UNIT_Z.x, NiPoint3_UNIT_Z.y, NiPoint3_UNIT_Z.z));
        offsetVec = NiPoint3A(NormalizeOrZero(side));
        if (!bSide)
            fOffset = -fOffset;
        _mm_store_ps(&offsetVec.x, _mm_mul_ps(offsetVec, _mm_set_ps1(fOffset)));
    }

    _mm_store_ps(&destination.x, _mm_add_ps(offsetVec, destination));
    sptarget.spPointer.Release();
    spattacker.spPointer.Release();
    return destination;
}
}   // namespace ns_CombatBehaviorChargePast_CalculateDestination
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14084ac10  game/ai/combat/CombatBehaviorChargingMovement.cpp:2271
namespace ns_CombatBehaviorChargePast_ProcessEvent {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the resolved target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorChargePast
{
    char pad0[0x20];
    CombatPath* spPath;  // src: PDB 1.10.155
    void ProcessEvent(const void* /*event*/);
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorChargePast::ProcessEvent  // src: PDB 1.10.155
void CombatBehaviorChargePast::ProcessEvent(const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && spPath != nullptr && ShouldStopForContactEvent(current) != 0)
    {
        CombatPath_Stop(spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorChargePast_ProcessEvent

// @f4 0x14084ad10  game/ai/combat/CombatBehaviorChargingMovement.cpp:2286
namespace ns_CombatBehaviorChargePast_SaveGame {
struct CombatBehaviorChargePast;
struct BGSSaveFormBuffer;

class CombatPath;
class CombatAimController;
struct CombatBehaviorChargePast
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    CombatPath* spPath_m_pObject; // +0x20
    CombatAimController* spAimController_m_pObject; // +0x28
    unsigned char bSide; // +0x30
    unsigned char bFront; // +0x31
    unsigned char Sprint; // +0x32
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* Buffer_pBuffer; // +0x8
    unsigned int iBufferSize; // +0x10
    int iBufferPosition; // +0x14
};

void* BGSSaveGameBuffer_SaveData_NiPoint3A(void*, void*, int, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);
void* CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorChargePast::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath_m_pObject);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController_m_pObject);
    int value6 = apSaveGameBuffer->iBufferPosition + 1;
    int value7 = bSide;
    if (((unsigned int)(apSaveGameBuffer->iBufferPosition + 1)) > apSaveGameBuffer->iBufferSize)
    {
        int value3 = apSaveGameBuffer->iBufferPosition + 1;
        int value4 = bSide;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition + 1);
        value6 = value3;
        value7 = value4;
    }
    void* value8 = apSaveGameBuffer->Buffer_pBuffer;
    ((unsigned char*)apSaveGameBuffer->Buffer_pBuffer)[(unsigned int)apSaveGameBuffer->iBufferPosition] = value7;
    apSaveGameBuffer->iBufferPosition = value6;
    int value12 = bFront;
    if (((unsigned int)(value6 + 1)) > apSaveGameBuffer->iBufferSize)
    {
        int value10 = bFront;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, value6 + 1);
        value12 = value10;
    }
    ((unsigned char*)apSaveGameBuffer->Buffer_pBuffer)[(unsigned int)apSaveGameBuffer->iBufferPosition] = value12;
    apSaveGameBuffer->iBufferPosition = value6 + 1;
    BGSSaveGameBuffer_SaveData_NiPoint3A(apSaveGameBuffer, &m10, 0 + 0x10, 0);
    int value17 = Sprint;
    int value18 = apSaveGameBuffer->iBufferPosition + 1;
    if (((unsigned int)(apSaveGameBuffer->iBufferPosition + 1)) > apSaveGameBuffer->iBufferSize)
    {
        int value14 = Sprint;
        int value15 = apSaveGameBuffer->iBufferPosition + 1;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition + 1);
        value17 = value14;
        value18 = value15;
    }
    ((unsigned char*)apSaveGameBuffer->Buffer_pBuffer)[(unsigned int)apSaveGameBuffer->iBufferPosition] = value17;
    apSaveGameBuffer->iBufferPosition = value18;
}
}   // namespace ns_CombatBehaviorChargePast_SaveGame

// @f4 0x14084ade0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2301
namespace ns_CombatBehaviorChargePast_LoadGame {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Stream;

struct NiRefObject {
    virtual void Dummy0();
    virtual void Destroy();     // slot 1
    volatile long refCount;     // 0x08
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(Stream* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* dst, uint32_t size, uint32_t flag);
void BGSLoadGameBuffer_LoadData_NiPoint3A(Stream* stream, void* dst, uint32_t size);

struct Ref {
    NiRefObject* p;

    void Assign(NiRefObject* n) {
        NiRefObject* old = p;
        if (old == n)
            return;
        if (n)
            _InterlockedIncrement(&n->refCount);
        p = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
};

struct CombatBehaviorChargePast {
    char pad00[0x10];
    char data[0x10];            // 0x10
    Ref a;            // 0x20
    Ref b;            // 0x28
    uint8_t bSide;                 // 0x30
    uint8_t bFront;                 // 0x31
    uint8_t Sprint;                 // 0x32

    void CombatBehaviorChargePast_LoadGame(Stream* s);
};

void CombatBehaviorChargePast::CombatBehaviorChargePast_LoadGame(Stream* apLoadGameBuffer) {
    a.Assign(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    b.Assign(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bSide, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bFront, 1, 1);
    BGSLoadGameBuffer_LoadData_NiPoint3A(apLoadGameBuffer, data, 0x10);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &Sprint, 1, 1);
}
}   // namespace ns_CombatBehaviorChargePast_LoadGame

// @f4 0x14084b290  game/ai/combat/CombatBehaviorChargingMovement.cpp:2370
namespace ns_CombatBehaviorSprintAway_Update {
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckMoveTarget() const;
};

// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct ObjectPtr
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    ObjectPtr kContext;              // +128

    void SetFailed(bool abFailed);
    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        ObjectPtr kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The path the sprint follows (names are guesses; only what Update needs).
class CombatPath : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // unused here
    virtual void UnknownVirtual18();  // unused here
    virtual void UnknownVirtual20();  // unused here
    virtual void Update();

    unsigned int uiUnknown0C;  // meaning unknown
    enum STATE : unsigned;
    STATE eState;              // +14

    // True for states 1 to 4. The name and the meaning of these states are guesses.
    bool QInProgress() const { return eState >= 1 && eState <= 4; }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class CombatAimController;

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatNonSupportContactEvent;

template <class Sink, class Event>
class CombatBehaviorEventSink
{
};

class CombatBehaviorSprintAway
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent>
{
public:
    NiPointer<CombatPath> spPath;                  // +08
    NiPointer<CombatAimController> spAimController;  // +10

    void Update();
};

// src: PC_PDB_2019 0x14084b290
void CombatBehaviorSprintAway::Update()
{
    spPath->Update();
    if (spPath->eState == 6)  // failed (QBuildingFailed tests the same state)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }
    if (spPath->QInProgress() && GetContext()->CheckMoveTarget())
        return;
    CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace ns_CombatBehaviorSprintAway_Update

// @f4 0x14084b360  game/ai/combat/CombatBehaviorChargingMovement.cpp:2382
namespace ns_CombatBehaviorSprintAway_ProcessEvent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char ShouldStopForContactEvent(Actor* attacker);  // ShouldStopForContactEvent
void CombatBehaviorAccessors_Fail();                 // Fail
void CombatPath_Stop(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
// CombatBehaviorSprintAway::ProcessEvent in the 2019 PC symbols; placeholder name kept (this parameter type CombatBehaviorSideswipe* is not a stand-in)
void CombatBehaviorSprintAway_ProcessEvent(CombatBehaviorSideswipe* self, const void* /*event*/)
{
    ContactEvent* contact = CombatBehaviorController_pCurrentThread->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && ShouldStopForContactEvent(current) != 0)
    {
        CombatPath_Stop(self->spPath);
        if (CombatBehaviorController_pCurrentThread->stateFlag != 1)
            CombatBehaviorAccessors_Fail();
    }

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorSprintAway_ProcessEvent

// @f4 0x14084b460  game/ai/combat/CombatBehaviorChargingMovement.cpp:2397
namespace ns_CombatBehaviorSprintAway_SaveGame {
class BGSSaveFormBuffer;
// Callee at 0x14108bbf0: feeds one tagged value into the object in rcx.
void CombatObjectT_Save_CombatObject(void* collector, void* value);

// A lock-guarded holder of two tagged values.  src: xs
class CombatPath;
class CombatAimController;
struct CombatBehaviorSprintAway {
    BSSpinLock lock;
    CombatPath* spPath;
    CombatAimController* spAimController;
    void SaveGame(BGSSaveFormBuffer* collector);
};

// Visit both values held by this pair with the given collector.
void CombatBehaviorSprintAway::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
}
}   // namespace ns_CombatBehaviorSprintAway_SaveGame

// @f4 0x14084b4a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2407
namespace ns_CombatBehaviorSprintAway_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;


// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// src: PC_PDB_2019 (CombatNonSupportContactEvent)
class CombatNonSupportContactEvent;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// Sprints away from the target.  src: PC_PDB_2019 CombatBehaviorSprintAway
class CombatBehaviorSprintAway : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
};

// Reads the path and the aim controller from a save game.  src: PC_PDB_2019 0x14084b4a0
void CombatBehaviorSprintAway::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace ns_CombatBehaviorSprintAway_LoadGame

// @f4 0x14084b590  game/ai/combat/CombatBehaviorChargingMovement.cpp:2454
namespace ns_CombatBehaviorAnimate_Enter {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char referenceData[0xd0 - 0x30];
  NiPoint3 Location;
  void StopMoving(float) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>
  CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
inline ActorHandle GetHandle(Actor *target) {
  if (target && !(target->m_uiRefCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return ActorManager::CreateHandle(target);
}
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x20];
  ActorHandle hMoveTarget;
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
  void Ascend() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatObject : public NiRefObject {
public:
  void Release() { DecRefCount(); }
  virtual void Save();
  virtual void Load();
  virtual void PostLoad();
};
class CombatPath : public CombatObject {
public:
  virtual void Update();
  virtual void Stop();
  virtual void Begin();
};
class CombatDisableActionController : public CombatObject {
public:
  ActorHandle hActor;
  CombatDisableActionController(Actor *) throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(const T &value) : bits(value) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreateRotatePath(Actor *, const NiPoint3 &,
                                      CombatFlagsT<__int64>) throw();
};
class CombatBehaviorAnimate {
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableActionController> spDisableActionController;
  AITimer fAnimTimer;
  unsigned eAnimation, ActionData;
  bool bTurnTowardTarget;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x14084b590
void CombatBehaviorAnimate::Enter() throw() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  if (spattacker.actor && sptarget.actor) {
    spDisableActionController.Set(
        new CombatDisableActionController(spattacker.actor));
    if (bTurnTowardTarget) {
      spPath.Set(CombatPathUtilities::CreateRotatePath(
          spattacker.actor, sptarget.actor->Location, 5));
      spPath.ptr->Begin();
    } else
      spattacker.actor->StopMoving(1.0f);
    CombatBehaviorContextChargingMovement *ctx = CombatBehaviorController_pCurrentThread->Context();
    ctx->hMoveTarget = GetHandle(sptarget.actor);
  } else
    CombatBehaviorController_pCurrentThread->Fail();
}
}   // namespace ns_CombatBehaviorAnimate_Enter

// @f4 0x14084bb70  game/ai/combat/CombatBehaviorChargingMovement.cpp:2557
namespace ns_CombatBehaviorAnimate_SaveGame {
struct Form;
struct BGSSaveFormBuffer;

struct CombatBehaviorAnimate
{
    Form* spPath;
    Form* spDisableActionController;
    float fAnimTimer_fStartTime;
    uint32_t fAnimTimer_fTargetTime;
    uint32_t eAnimation;
    uint32_t ActionData;
    uint8_t bTurnTowardTarget;
    void SaveGame(BGSSaveFormBuffer* buffer) const;
};

struct BGSSaveFormBuffer
{
    void* vtable;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void WriteByte(uint8_t value);
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* buffer, const Form* form);
void AITimer_SaveGame(const float* time, BGSSaveFormBuffer* buffer);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveFormBuffer* buffer, const void* data, uint32_t bytes,
                  uint32_t elementSize, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t minimumCapacity);

inline void BGSSaveFormBuffer::WriteByte(uint8_t value)
{
    const uint32_t newLength = iBufferPosition + 1;
    if (newLength > iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(this, newLength);
    }
    Buffer[iBufferPosition] = value;
    iBufferPosition = newLength;
}

void CombatBehaviorAnimate::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spDisableActionController);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    AITimer_SaveGame(&fAnimTimer_fStartTime, apSaveGameBuffer);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &eAnimation, sizeof(eAnimation), sizeof(eAnimation), 0);
    apSaveGameBuffer->WriteByte(bTurnTowardTarget);
}
}   // namespace ns_CombatBehaviorAnimate_SaveGame

// @f4 0x14084bc10  game/ai/combat/CombatBehaviorChargingMovement.cpp:2569
namespace ns_CombatBehaviorAnimate_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;


// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// The combat animations.  src: PC_PDB_2019 CombatAnimation::ANIM
namespace CombatAnimation {
    enum ANIM {
    };
}

// The input data of an action.  src: PC_PDB_2019 (ActionInput::Data)
struct Data {
    uint32_t uiData;
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Plays a combat animation.  src: PC_PDB_2019 CombatBehaviorAnimate
class CombatBehaviorAnimate : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer fAnimTimer;
    CombatAnimation::ANIM eAnimation;
    Data ActionData;
    bool bTurnTowardTarget;
};

// Reads the controllers, the timer, the animation and the turn flag from a save game.  src: PC_PDB_2019 0x14084bc10
void CombatBehaviorAnimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    fAnimTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&eAnimation, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bTurnTowardTarget, 1, 1);
}
}   // namespace ns_CombatBehaviorAnimate_LoadGame

// @f4 0x14084c4f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:2724
namespace ns_CombatBehaviorAOEAttack_SaveGame {
class BGSSaveFormBuffer;
void CombatObjectT_Save_CombatObject(void* self, void* arg);
void AITimer_SaveGame(void* self, void* arg);

class CombatDisableAimController;
class CombatPath;
struct CombatBehaviorAOEAttack {
    CombatDisableAimController* spAimController;
    CombatPath* spPath;
    void* fAOEAttackTimer;
    void SaveGame(BGSSaveFormBuffer* rhs);
};

void CombatBehaviorAOEAttack::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    AITimer_SaveGame(&fAOEAttackTimer, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorAOEAttack_SaveGame

// @f4 0x14084c540  game/ai/combat/CombatBehaviorChargingMovement.cpp:2734
namespace ns_CombatBehaviorAOEAttack_LoadGame {
class BGSLoadFormBuffer;


struct CombatBehaviorAOEAttack {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t fAOEAttackTimer;
};

extern NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* object);
extern void AITimer_LoadGame(void* dest, void* object);

// src: none; placeholder name.
void CombatBehaviorAOEAttack_LoadGame(CombatBehaviorAOEAttack* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    self->m_first = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    self->m_second = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AITimer_LoadGame(&self->fAOEAttackTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAOEAttack_LoadGame

// @f4 0x14084df20  game/ai/combat/CombatBehaviorChargingMovement.cpp:2763
namespace ns_CombatBehaviorFlipDynamicObject_FailAndWaitBeforeRetry {
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

extern float fCombatChargingFlipThrowQuickRechargeTime_uValue_str;
extern float fCombatChargingFlipThrowRechargeMinTime_uValue_str;
extern float fCombatChargingFlipThrowRechargeMaxTime_uValue_str;
extern float AITimer_fTimer;

struct CombatBehaviorContextEntry
{
    void* pType;
    uint32_t uiOffset;
};

struct CombatBehaviorContextStack
{
    char* pBase;
    void* pPad08;
    uint32_t uiFlags;
    union {
        CombatBehaviorContextEntry* pHeap;
        CombatBehaviorContextEntry Local[1];
    };
    CombatBehaviorContextEntry* GetData() { return (uiFlags & 0x80000000) ? Local : pHeap; }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();
    void* GetContext() const { return pStack->pBase + pStack->GetData()[uiIndex].uiOffset; }

    char cPad[0x128];
    CombatBehaviorContextStack* pStack;
    uint32_t uiIndex;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextChargingMovement
{
public:
    char cPad[0x30];
    float fRetryTime;
    char cPad34[0x20];
    bool bFlag;
};

class CombatPath;
class CombatAimController;
class CombatBehaviorFlipDynamicObject
{
public:
    void FailAndWaitBeforeRetry(bool abQuick);
    static CombatBehaviorContextChargingMovement* GetContext()
    {
        return (CombatBehaviorContextChargingMovement*)CombatBehaviorController_pCurrentThread->GetContext();
    }

    void* pVtbl;
    CombatPath* spPath;
    CombatAimController* spAimController;
    float fFlipTimer[2];
    float AllowRecheckPath;
    uint32_t hRefToFlip;
    uint32_t ePhase;
};

// src: PC_PDB_2019 0x14084df20
void CombatBehaviorFlipDynamicObject::FailAndWaitBeforeRetry(bool abQuick)
{
    ePhase = 0;
    float fDelay = abQuick ? fCombatChargingFlipThrowQuickRechargeTime_uValue_str : BSRandom::Float(fCombatChargingFlipThrowRechargeMinTime_uValue_str, fCombatChargingFlipThrowRechargeMaxTime_uValue_str);
    GetContext()->fRetryTime = AITimer_fTimer + fDelay;
    GetContext()->bFlag = false;
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_FailAndWaitBeforeRetry

// @f4 0x14084e350  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorChargingMovement_lambda_4e1c977e_operator_call {
struct Shape
{
    uint16_t size;
    uint8_t type;
    uint8_t flags;
};

struct ShapeQuery
{
    const Shape* otherShape;
};

typedef uint8_t (*ShapePairTest)(const Shape* shape, const Shape* other);

extern ShapePairTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t CombatBehaviorChargingMovement_lambda_4e1c977e_operator_call(const ShapeQuery* query, const Shape* arShape)
{
    if ((arShape->flags & 0x80) == 0)
    {
        const Shape* other = query->otherShape;
        uint8_t type = arShape->type;
        uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[type][other->type](arShape, other);
        if (result == (arShape->flags & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_4e1c977e_operator_call

// @f4 0x14084e3c0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorChargingMovement_lambda_d7f30910_operator_call {
struct TypeContainer {
    void* object;
};

struct TypeData {
    uint8_t field_00;
    uint8_t field_01;
    uint8_t subtype_id;
    uint8_t flags;
};


typedef bool (*TypeCompareFn)(TypeData* data1, TypeData* data2);

extern TypeCompareFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatBehaviorChargingMovement_lambda_d7f30910_operator_call(TypeContainer* container, TypeData* arShape) {
    if ((arShape->flags & 0x80) == 0) {
        TypeData* container_data = (TypeData*)container->object;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->subtype_id][container_data->subtype_id](arShape, container_data);
        bool flag_check = (arShape->flags & 1) != 0;
        if (result == flag_check) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_d7f30910_operator_call

// @f4 0x14084e430  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorChargingMovement_lambda_d6403082_operator_call {
typedef bool (*CombatBehaviorChargingMovement_lambda_d6403082_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatBehaviorChargingMovement_lambda_d6403082_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatBehaviorChargingMovement_lambda_d6403082_operator_call(unsigned char** owner, unsigned char* arShape)
{
    if (arShape[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape[2]][other[2]](arShape, other);
        if (result != (unsigned char)(arShape[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_d6403082_operator_call

// @f4 0x1408516b0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1066
namespace ns_CombatChargingSearchData_ctor {
// src: PC_PDB_2019 0x1408516b0

extern volatile long NiRefObject_ms_uiObjects;  // NiRefObject live-object count

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // the shared origin point

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 0x08
};

class CombatObject : public NiRefObject
{
public:
};

class CombatChargingSearchData : public CombatObject
{
public:
    CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference);
    virtual ~CombatChargingSearchData();

    NiPoint3 StartLocation;       // 0x10
    NiPoint3 GoalLocation;        // 0x1c
    NiPoint3 StartDirection;      // 0x28
    NiPoint3 ChosenLocation;      // 0x34
    float fStartAngle;            // 0x40
    float fGoalAngle;             // 0x44
    float fCurrentAngle;          // 0x48
    float fStartDistance;         // 0x4c
    float fChargeDistance;        // 0x50
    float fRange;                 // 0x54
    unsigned int uiDirection;     // 0x58
    bool bConsiderDirectPath;     // 0x5c
    bool bIsSideChosen;           // 0x5d
    bool bSidePreference;         // 0x5e
};

CombatChargingSearchData::CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference) :
    StartLocation(NiPoint3_ZERO),
    GoalLocation(NiPoint3_ZERO),
    StartDirection(NiPoint3_ZERO),
    ChosenLocation(NiPoint3_ZERO),
    fStartAngle(0.0f),
    fGoalAngle(0.0f),
    fCurrentAngle(0.0f),
    fStartDistance(0.0f),
    fChargeDistance(afChargeDistance),
    fRange(afRange),
    uiDirection(0),
    bConsiderDirectPath(abConsiderDirectPath),
    bIsSideChosen(abIsSideChosen),
    bSidePreference(abSidePreference)
{
}
}   // namespace ns_CombatChargingSearchData_ctor

// @f4 0x1408518b0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1091
namespace ns_CombatChargingSearchData_SaveGame {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, unsigned int);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* buffer;
    unsigned int size, bufferPosition;

    template<class T> void Write(T value) {
        unsigned int end = bufferPosition + sizeof(T);
        if (end > size)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T*>(buffer + bufferPosition) = value;
        bufferPosition = end;
    }
};

class CombatObject : public NiRefObject {
public:
    virtual unsigned int GetObjectID() const;
    virtual void Save(BGSSaveGameBuffer& output) const;
};

class CombatChargingSearchData : public CombatObject {
public:
    NiPoint3 searchPoints[4];
    float searchValues[6];
    unsigned int searchState;
    unsigned char searchFlags[3];

    void Save(BGSSaveGameBuffer& output) const;
};

// src: RTTI and the paired save and load functions
void CombatChargingSearchData::Save(BGSSaveGameBuffer& apSaveGameBuffer) const {
    apSaveGameBuffer.Write(searchPoints[0]);
    apSaveGameBuffer.Write(searchPoints[1]);
    apSaveGameBuffer.Write(searchPoints[2]);
    apSaveGameBuffer.Write(searchPoints[3]);
    apSaveGameBuffer.Write(searchValues[0]);
    apSaveGameBuffer.Write(searchValues[1]);
    apSaveGameBuffer.Write(searchValues[2]);
    apSaveGameBuffer.Write(searchValues[3]);
    apSaveGameBuffer.Write(searchValues[4]);
    apSaveGameBuffer.Write(searchValues[5]);
    apSaveGameBuffer.Write(searchState);
    apSaveGameBuffer.Write(searchFlags[0]);
    apSaveGameBuffer.Write(searchFlags[1]);
    apSaveGameBuffer.Write(searchFlags[2]);
}
}   // namespace ns_CombatChargingSearchData_SaveGame

// @f4 0x140851b70  game/ai/combat/CombatBehaviorChargingMovement.cpp:1111
namespace ns_CombatChargingSearchData_LoadGame {
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadDataEndian(const void*,unsigned,unsigned);};struct Point{float x,y,z;};struct CombatChargingSearchData{void* unk00;void* unk08;Point field10;Point field1c;Point field28;Point field34;unsigned field40;unsigned field44;unsigned field48;unsigned field4c;unsigned field50;unsigned field54;unsigned field58;bool field5c;bool field5d;bool field5e;void CombatChargingSearchData_LoadGame(BGSLoadGameBuffer*);};
void CombatChargingSearchData::CombatChargingSearchData_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field10,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field1c,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field28,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field34,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field40,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field44,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field48,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field4c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field50,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field54,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field58,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field5c,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field5d,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field5e,1,1);}
}   // namespace ns_CombatChargingSearchData_LoadGame

// @f4 0x140851d20  game/ai/combat/CombatBehaviorChargingMovement.cpp:1189
extern "C" void CombatPathingGoalPolicyFindTargetLocation_Setup(void* self);
extern "C" float CombatPath_GetNormalizedSpeed(int value);

extern "C" void CombatPathingGoalPolicyCharge_Setup(void* self)
{
    CombatPathingGoalPolicyFindTargetLocation_Setup(self);
    uint8_t* obj = *reinterpret_cast<uint8_t**>(self);
    uint8_t* sub = *reinterpret_cast<uint8_t**>(obj + 0x170);
    sub[0x83] &= 0xF3;
    uint8_t* target = *reinterpret_cast<uint8_t**>(*reinterpret_cast<uint8_t**>(self) + 0x170);
    float result = CombatPath_GetNormalizedSpeed(5);
    *reinterpret_cast<float*>(target + 0x90) = result;
}

// @f4 0x140851d70  game/ai/combat/CombatBehaviorChargingMovement.cpp:1202
namespace ns_CombatPathingGoalPolicyCharge_SaveGame {
class BGSSaveGameBuffer;
// src: reasoned name. The fields this function touches.
class CombatChargingSearchData;
struct CombatPathingGoalPolicyCharge {
    char unk0[0x30];
    CombatChargingSearchData* spSearchData;  // 30
    void SaveGame(BGSSaveGameBuffer* target);
};

void CombatPathingGoalPolicyFindTargetLocation_SaveGame(CombatPathingGoalPolicyCharge* record);  // the first step
void CombatObjectT_Save_CombatObject(void* target, void* value);  // the call

// src: reasoned name. Runs the first step, then calls 0x14108bbf0 on the target with the value at +0x30.
void CombatPathingGoalPolicyCharge::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingGoalPolicyFindTargetLocation_SaveGame(this);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spSearchData);
}
}   // namespace ns_CombatPathingGoalPolicyCharge_SaveGame

// @f4 0x140851db0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1211
namespace ns_CombatPathingGoalPolicyCharge_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class CombatPathingGoalPolicyCharge;

void CombatPathingGoalPolicyFindTargetLocation_LoadGame(CombatPathingGoalPolicyCharge* a_object, LoadSource* a_source);

// Loads the first part through CombatPathingGoalPolicyFindTargetLocation_LoadGame, then the object pointer at +0x30 from the source.
class CombatNavmeshSearch;
class BSNavmesh;
class CombatTargetLocationSearch;
class CombatPathingGoalPolicyCharge
{
public:
	void CombatPathingGoalPolicyCharge_LoadGame(LoadSource* a_source);

	CombatNavmeshSearch*                  pSearch;     // 00
	BSNavmesh*                  Goal_pNavMesh;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	CombatTargetLocationSearch*                  spTargetLocationSearch;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void CombatPathingGoalPolicyCharge::CombatPathingGoalPolicyCharge_LoadGame(LoadSource* apLoadGameBuffer)
{
	CombatPathingGoalPolicyFindTargetLocation_LoadGame(this, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingGoalPolicyCharge_LoadGame

// @f4 0x140851e10  game/ai/combat/CombatBehaviorChargingMovement.cpp:1253
namespace ns_CombatPathingSearchPolicyCharge_GetNodeKey {
struct Flags
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

struct CombatNavmeshSearch
{
    uint8_t unknown000[0x118];
    Flags* pLastSearchedNode;
};

struct CombatChargingSearchData
{
    uint8_t unknown000[0x58];
    uint32_t uiDirection;
};

struct CombatPathingSearchPolicyCharge
{
    CombatNavmeshSearch* pSearch;
    uint8_t unknown008[0x18];
    CombatChargingSearchData* spSearchData;
};

struct CombatNavmeshSearchNode
{
    uint8_t unknown000[0x10];
    float Location_x;
    float Location_y;
};

uint32_t CombatPathingSearchPolicyCharge_GetNodeKey(CombatPathingSearchPolicyCharge* object, const CombatNavmeshSearchNode& arNode)
{
    uint32_t flags;
    CombatNavmeshSearch* holder = object->pSearch;
    Flags* flagsPtr = holder->pLastSearchedNode;
    if (flagsPtr != nullptr)
    {
        flags = flagsPtr->unknown048 & 0xf;
    }
    else
    {
        flags = object->spSearchData->uiDirection;
    }
    int32_t lowValue = static_cast<int32_t>(arNode.Location_y);
    int32_t highValue = static_cast<int32_t>(arNode.Location_x);
    return (static_cast<uint32_t>((lowValue & 0x3fff) << 4)
          | static_cast<uint32_t>((highValue << 18) & 0xfffc0000))
          | flags;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_GetNodeKey

// @f4 0x140852fa0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1533
namespace ns_CombatPathingSearchPolicyCharge_CalculateCost {
// src: PC_PDB_2019 0x140852fa0 (Game/AI/Combat/CombatBehaviorChargingMovement.cpp)
// CombatPathingSearchPolicyCharge::CalculateCost: the standard cost, scaled up by the searcher's charge level and by
// how often the destination cell was already used (NodeMap, keyed by level and the quantized position).

extern const float real_3f800000;   // 1.0f
extern const float fCombatChargingDirectionOffsetCostMult_uValue_str;   // cost scale per charge level
extern const float fCombatChargingAngleOffsetCostMult_uValue_str;   // cost scale per node use
extern const float fCombatChargingLocationGridSize_uValue_str;   // node cell size

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSNavmesh;
class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;             // 00 (BSFastNavmeshTriHandle)
    unsigned int uiTriangle;    // 08
    unsigned int uiEdgeFlags;   // 0c (reasoned)
    NiPoint3 Location;          // 10
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // 20
    unsigned short usUserData;   // 24
    unsigned char ucGoalIndex;   // 26
    char Flags;                  // 27
};

struct BSFastNavmeshEdgeHandle;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
class BSTTuple
{
public:
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this)
        {
            first = arRHS.first;
            second = arRHS.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>)
template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };

    bool GetAt(const K& akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;      // 00
    unsigned int uiSize;       // 04
    unsigned int uiFree;       // 08
    unsigned int uiCapacity;   // 0c
    Entry* pEndOfLoop;         // 10
    Entry* pSentinel;          // 18
    void* pAllocator;          // 20
    Entry* pEntries;           // 28
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard)
class CombatPathingRequest;
class CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance) const;

    // Reasoned: the searching actor's charge level, low 4 bits at +0x48 of the object at +0x118 of the search owner.
    unsigned int GetChargeLevel() const
    {
        return *(const unsigned int*)(*(const char* const*)(pOwner + 0x118) + 0x48) & 0xF;
    }

    const char* pOwner;   // 00
    CombatPathingRequest* pGoal;          // 08
    void* pPath;          // 10
};

class CombatChargingSearchData;

// src: PC_PDB_2019 (CombatPathingSearchPolicyCharge)
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode& arStartLocation, const CombatNavmeshSearchNode& arEndLocation,
        const BSFastNavmeshEdgeHandle& arConnection, float afDistance);

    CombatTargetLocationSearch* spTargetLocationSearch;                 // 18
    CombatChargingSearchData* spSearchData;                             // 20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool> > NodeMap;   // 28
};

// src: PC_PDB_2019 0x140852fa0
float CombatPathingSearchPolicyCharge::CalculateCost(const CombatNavmeshSearchNode& arStartLocation,
    const CombatNavmeshSearchNode& arEndLocation, const BSFastNavmeshEdgeHandle& arConnection, float afDistance)
{
    float fCost = CombatPathingSearchPolicyStandard::CalculateCost(arStartLocation, arEndLocation, arConnection,
        afDistance);

    unsigned int uiLevel = GetChargeLevel();
    if (uiLevel / 2)
        fCost *= (float)((uiLevel / 2 + 1) / 2) * fCombatChargingDirectionOffsetCostMult_uValue_str;

    float fScale = real_3f800000 / fCombatChargingLocationGridSize_uValue_str;
    int iX = (int)(fScale * arEndLocation.Location.x);
    int iY = (int)(fScale * arEndLocation.Location.y);
    unsigned int uiKey = ((iX & 0x3FFF) << 18) | ((iY & 0x3FFF) << 4) | (uiLevel & 0xF);

    BSTTuple<unsigned char, bool> nodeData;
    if (NodeMap.GetAt(uiKey, nodeData) && nodeData.first)
        fCost *= (float)((nodeData.first + 1) / 2) * fCombatChargingAngleOffsetCostMult_uValue_str;
    return fCost;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_CalculateCost

// @f4 0x1408530f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1554
namespace ns_CombatPathingSearchPolicyCharge_Setup {
extern SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount;
extern const float DEG_360_CombatBehaviorChargingMovement;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

extern void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(void* self, void* search);
extern void BSPathingLocation_GetFastNavMeshTriLocation(void* location, void* out);
extern void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCharge(void* search);
extern void CombatChargingSearchData_Setup(void* self, void* start, void* goal);
extern float NiPoint3_GetZAngleFromVector(void* vec);


struct BSFastNavmeshTriLocation
{
    char unk00[0x10];
    NiPoint3 Location;
};


struct CombatPathBuilder
{
    char unk00[0x18];
    BSPathingLocation StartLocation;
};

struct CombatPathingRequest
{
    char unk00[0x3b];
    uint8_t uiClientData;
    char unk01[4];
    float Tangent;
    char unk02[0x100];
    uint32_t Flags;

    bool IsCharging() const { return ((Flags >> 1) & 1) != 0; }
};

struct CombatNavmeshSearch
{
    virtual void unk0() = 0;
    virtual void GetNodeConnections() = 0;
    virtual void IsGoalNode() = 0;
    virtual void AddStartNode(BSFastNavmeshTriLocation* node, float weight) = 0;
    char unk00[0x160];
    CombatPathBuilder* pBuilder;
    CombatPathingRequest* pRequest;
};

struct CombatPathingGoalPolicyCharge
{
    char unk00[0x18];
    NiPoint3 GoalLocation;
};

struct CombatChargingSearchData
{
    char unk00[0x34];
    NiPoint3 ChosenLocation;
    float fStartAngle;
    char unk01[4];
    float fCurrentAngle;
    char unk02[0xc];
    uint32_t uiDirection;
};

struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;
};

struct CombatPathingSearchPolicyCharge : CombatPathingSearchPolicyStandard
{
    char unk00[0x18];
    CombatChargingSearchData* spSearchData;

    void Setup(CombatNavmeshSearch* apSearch);
};

inline float NormalizeAngle(float afAngle)
{
    float fValue = fmodf(afAngle, DEG_360_CombatBehaviorChargingMovement);
    return fValue >= 0.0f ? fValue : fValue + DEG_360_CombatBehaviorChargingMovement;
}

inline float MaxAngle(float a, float b)
{
    return a > b ? a : b;
}

// CombatPathingSearchPolicyCharge::Setup  // src: PC_PDB_2019 0x1408530f0
void CombatPathingSearchPolicyCharge::Setup(CombatNavmeshSearch* apSearch)
{
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(this, apSearch);

    BSFastNavmeshTriLocation startNode;
    BSPathingLocation_GetFastNavMeshTriLocation(&this->pSearch->pBuilder->StartLocation, &startNode);

    CombatPathingGoalPolicyCharge* goal =
        (CombatPathingGoalPolicyCharge*)CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCharge(this->pSearch);
    NiPoint3* goalLocation = &goal->GoalLocation;

    if (!this->pSearch->pRequest->IsCharging())
    {
        CombatChargingSearchData_Setup(this->spSearchData, &startNode.Location, goalLocation);

        CombatPathingRequest* pPtr = this->pSearch->pRequest;
        pPtr->uiClientData &= 0xfc;
        pPtr->Tangent = 3.402823466e38f;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t j = i + 1;
            do
            {
                this->spSearchData->uiDirection = 2 * i;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                this->spSearchData->uiDirection = j;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                j += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }
    }
    else
    {
        uint32_t dir = this->spSearchData->uiDirection & 1;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t d = dir;
            do
            {
                this->spSearchData->uiDirection = d;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                d += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }

        NiPoint3 vec;
        vec.x = startNode.Location.x - goalLocation->x;
        vec.y = startNode.Location.y - goalLocation->y;
        vec.z = startNode.Location.z - goalLocation->z;
        float delta;
        if (dir != 0)
        {
            float startAngle = this->spSearchData->fStartAngle;
            delta = startAngle - NiPoint3_GetZAngleFromVector(&vec);
        }
        else
        {
            float startAngle = this->spSearchData->fStartAngle;
            float angle = NiPoint3_GetZAngleFromVector(&vec);
            delta = angle - startAngle;
        }
        CombatChargingSearchData* pData = this->spSearchData;
        float fCurrent = pData->fCurrentAngle;
        pData->fCurrentAngle = MaxAngle(NormalizeAngle(delta), fCurrent);
    }

    CombatChargingSearchData* pSearchData = this->spSearchData;
    pSearchData->ChosenLocation.x = NiPoint3_ZERO;
    pSearchData->ChosenLocation.y = NiPoint3_ZERO_y;
    pSearchData->ChosenLocation.z = NiPoint3_ZERO_z;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_Setup

// @f4 0x140853340  game/ai/combat/CombatBehaviorChargingMovement.cpp:1611
namespace ns_CombatPathingSearchPolicyCharge_SaveGame {
struct CombatPathingSearchPolicyCharge;

struct CombatPathingSearchPolicyCharge
{
	char pad00[0x18];
	unsigned __int64 spTargetLocationSearch;
	unsigned __int64 spSearchData;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatPathingSearchPolicyStandard_SaveGame();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatPathingSearchPolicyCharge::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatPathingSearchPolicyStandard_SaveGame();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spTargetLocationSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spSearchData);
}
}   // namespace ns_CombatPathingSearchPolicyCharge_SaveGame

// @f4 0x140853380  game/ai/combat/CombatBehaviorChargingMovement.cpp:1621
namespace ns_CombatPathingSearchPolicyCharge_LoadGame {
// Reference-counted object: the count sits just after the vtable pointer and
// the object destroys itself through the second virtual slot.
struct NiRefObject
{
    virtual void DeleteThis();  // vtable +0
    virtual void Destroy();     // vtable +8
    long m_uiRefCount;              // +0x08

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRefCount()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

// Engine smart pointer: assigning a raw pointer retains the new target and
// releases the old one, skipping the work when both are equal.
struct RefPtr
{
    NiRefObject* pointer;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = pointer;
        if (old != rhs)
        {
            if (rhs)
                rhs->IncRefCount();
            pointer = rhs;
            if (old)
            {
                long count = old->DecRefCount();
                if (count == 0)
                    old->Destroy();
            }
        }
        return *this;
    }
};

struct Arg;

struct CombatPathingSearchPolicyCharge
{
    uint8_t prefix[0x18];
    RefPtr  spTargetLocationSearch;
    RefPtr  spSearchData;
    void LoadGame(Arg* arg);
};

void CombatPathingSearchPolicyStandard_LoadGame(CombatPathingSearchPolicyCharge* self, Arg* arg);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(Arg* arg);

void CombatPathingSearchPolicyCharge::LoadGame(Arg* apLoadGameBuffer)
{
    CombatPathingSearchPolicyStandard_LoadGame(this, apLoadGameBuffer);
    spTargetLocationSearch = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    spSearchData = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingSearchPolicyCharge_LoadGame

// @f4 0x140853410  game/ai/combat/CombatBehaviorChargingMovement.cpp:1600
namespace ns_CombatPathingSearchPolicyCharge_operator_assign {
// src: PC_PDB_2019 0x140853410 (declaration types; members are read and written at byte offsets)

void BSTHashMapBase_CopyTo_BSTTuple(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyCharge_operator_assign(uint8_t* self, uint8_t* arPolicy)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement2;
    *(uint64_t*)(self) = *(uint64_t*)(arPolicy);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(arPolicy + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(arPolicy + 0x10);
    t0 = *(uint64_t*)(self + 0x18);
    t1 = *(uint64_t*)(arPolicy + 0x18);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v0;
        if ((t0 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x20);
    t4 = *(uint64_t*)(arPolicy + 0x20);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v1;
        if ((t3 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    BSTHashMapBase_CopyTo_BSTTuple((arPolicy + 0x28), (self + 0x28));
}
}   // namespace ns_CombatPathingSearchPolicyCharge_operator_assign

// @f4 0x140853510  game/ai/combat/CombatBehaviorChargingMovement.cpp:1277
namespace ns_ShouldStopForContactEvent {
// Movement speed metrics queried from an actor's movement interface.
struct MovementSpeedData
{
    uint8_t cReservedHeader[0x1C];  // 0x00
    float fCurrentSpeed;            // 0x1C
    uint8_t cReservedGap[0x04];     // 0x20
    float fMaxSpeed;                // 0x24
};

// Base movement interface queried from MovementControllerNPC.
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual const MovementSpeedData* GetSpeedData() const = 0;  // +0x08
};

// NPC movement controller holding an intrusive reference count and movement interfaces.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC() = 0;
    virtual void OnControllerAttach() = 0;
    virtual void OnControllerDetach() = 0;
    virtual IMovementInterface* QueryMovementInterface(const void* apInterfaceID) = 0;  // +0x18

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;        // 0x08
};

// Intrusive smart-pointer handle returned by Actor::QMovementControllerNPC.
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t cActorBaseData[0x130];  // 0x000
    uint32_t uiActorStateFlags;     // 0x130 (bits 14-16: knock state)
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

// Singleton holding the player actor pointer at +0x90.
struct PlayerCharacterHolder
{
    uint8_t cHolderData[0x90];      // 0x00
    Actor* pPlayer;                 // 0x90
};

extern PlayerCharacterHolder* BSTSingletonSDMBase_pinstanceS_VATS;
extern const void* IMovementQueryStaticAvoider_TypeString;
extern float fCombatChargingResolveContactMinSampleTime_uValue_str;
extern float fCombatChargingResolveContactMaxXYErrorPerSecond_uValue_str;

// src: PC_PDB_2019 0x140853510
// Returns true when an actor should stop for a contact event: standing or recovering from knock,
// not incapacitated, not the player, and moving above the minimum speed but below the run threshold.
bool ShouldStopForContactEvent(Actor& arActor)
{
    bool bStop = false;
    const uint32_t uiKnockState = (arActor.uiActorStateFlags >> 14) & 7;
    if ((uiKnockState == 0 || uiKnockState == 5)
        && !CombatUtilities::IsTargetIncapacitated(&arActor)
        && &arActor != BSTSingletonSDMBase_pinstanceS_VATS->pPlayer)
    {
        const BSTSmartPointer<MovementControllerNPC>& rControllerRef = arActor.QMovementControllerNPC();
        MovementControllerNPC* pController = rControllerRef.pObject;
        if (rControllerRef.pObject)
            rControllerRef.pObject->IncRef();
        if (pController)
        {
            IMovementInterface* pMovement = pController->QueryMovementInterface(&IMovementQueryStaticAvoider_TypeString);
            if (pMovement)
            {
                const MovementSpeedData* pSpeedData = pMovement->GetSpeedData();
                float fSpeed = pSpeedData->fCurrentSpeed;
                float fSpeedFactor = fCombatChargingResolveContactMaxXYErrorPerSecond_uValue_str;
                bStop = (fSpeed >= fCombatChargingResolveContactMinSampleTime_uValue_str) && !(fSpeedFactor * fSpeed >= pSpeedData->fMaxSpeed);
            }
            if (pController->DecRef() == 0)
                delete pController;
        }
    }
    return bStop;
}
}   // namespace ns_ShouldStopForContactEvent

// @f4 0x140853710  game/ai/combat/CombatBehaviorChargingMovement.cpp:1888
namespace ns_CombatPathingSearchPolicyWithdraw_SaveGame {
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint64_t Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct CombatPathingSearchPolicyWithdraw {
    uint64_t pSearch;
    uint64_t pRequest;
    uint64_t unk10;
    float fGoalDirection;
};

extern "C" void CombatPathingSearchPolicyWithdraw_SaveGame(CombatPathingSearchPolicyWithdraw* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingSearchPolicyStandard_SaveGame(self);
    float value = self->fGoalDirection;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t index = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = reinterpret_cast<uint8_t*>(apSaveGameBuffer->Buffer);
    *reinterpret_cast<float*>(data + index) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatPathingSearchPolicyWithdraw_SaveGame

// @f4 0x140853770  game/ai/combat/CombatBehaviorChargingMovement.cpp:1897
namespace ns_CombatPathingSearchPolicyWithdraw_LoadGame {
class BGSLoadGameBuffer;
// src: reasoned name. An object with a 4-byte value at +0x18 that is written out.
struct CombatPathingSearchPolicyWithdraw {
    char unk00[0x18];
    uint32_t fGoalDirection;  // 18
    void LoadGame(BGSLoadGameBuffer* stream);
};

void CombatPathingSearchPolicyStandard_LoadGame(CombatPathingSearchPolicyWithdraw* object);  // the first step
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t count);  // writes the data

// src: reasoned name (one instance of a save template). Runs the first step, then writes the 4-byte value.
void CombatPathingSearchPolicyWithdraw::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingSearchPolicyStandard_LoadGame(this);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fGoalDirection, 4, 4);
}
}   // namespace ns_CombatPathingSearchPolicyWithdraw_LoadGame

// @f4 0x140853800  game/ai/combat/CombatBehaviorChargingMovement.cpp:1961
namespace ns_CombatPathingGoalPolicyWithdraw_SaveGame {
struct NiPoint3
{
    float x, y, z;
};

struct BGSSaveGameBuffer
{
    uintptr_t unknown00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    uint8_t* WritePosition(uint32_t end);
    void WritePoint(const NiPoint3& point);
    void WriteFloat(float value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t capacity);

inline uint8_t* BGSSaveGameBuffer::WritePosition(uint32_t end)
{
    if (end > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
    return Buffer + iBufferPosition;
}

__forceinline void BGSSaveGameBuffer::WritePoint(const NiPoint3& point)
{
    const float x = point.x;
    const float y = point.y;
    const float z = point.z;
    const uint32_t end = iBufferPosition + 3 * sizeof(float);
    float* dest = reinterpret_cast<float*>(WritePosition(end));
    dest[0] = x;
    dest[1] = y;
    dest[2] = z;
    iBufferPosition = end;
}

inline void BGSSaveGameBuffer::WriteFloat(float value)
{
    const uint32_t end = iBufferPosition + sizeof(float);
    *reinterpret_cast<float*>(WritePosition(end)) = value;
    iBufferPosition = end;
}

struct CombatPathingGoalPolicyWithdraw
{
    uintptr_t unknown00;
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fChargeDistance;
    void SaveGame(BGSSaveGameBuffer* buffer) const;
};

void CombatPathingGoalPolicyWithdraw::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->WritePoint(StartLocation);
    apSaveGameBuffer->WritePoint(GoalLocation);
    apSaveGameBuffer->WriteFloat(fChargeDistance);
}
}   // namespace ns_CombatPathingGoalPolicyWithdraw_SaveGame

// @f4 0x1408538f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1970
namespace ns_CombatPathingGoalPolicyWithdraw_LoadGame {
struct BGSLoadGameBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t alignment);
};

struct CombatPathingGoalPolicyWithdraw
{
    void CombatPathingGoalPolicyWithdraw_LoadGame(BGSLoadGameBuffer* stream);

    char pad00[8];
    float a[3];         // 0x08
    float b[3];         // 0x14
    float fChargeDistance;            // 0x20
};

void CombatPathingGoalPolicyWithdraw::CombatPathingGoalPolicyWithdraw_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(a, 12, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(b, 12, 4);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fChargeDistance, 4, 4);
}
}   // namespace ns_CombatPathingGoalPolicyWithdraw_LoadGame

// @f4 0x140853970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorChargingMovement_lambda_b74d170b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorChargingMovement_lambda_b74d170b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_b74d170b_operator_call

// @f4 0x1408539f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorChargingMovement_lambda_315572ef_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorChargingMovement_lambda_315572ef_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_315572ef_operator_call

// @f4 0x140853a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorChargingMovement_lambda_11096d47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatBehaviorChargingMovement_lambda_11096d47_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_11096d47_operator_call

// @f4 0x140853aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorChargingMovement_lambda_11096d47_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatBehaviorChargingMovement_lambda_11096d47_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_11096d47_helper_func_cdecl

// @f4 0x140853af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorChargingMovement_lambda_a16603f9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorChargingMovement_lambda_a16603f9_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_a16603f9_operator_call

// @f4 0x140853b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorChargingMovement_lambda_a16603f9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorChargingMovement_lambda_a16603f9_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_a16603f9_helper_func_cdecl

// @f4 0x140853bf0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorChargingMovement_lambda_7ce62c09_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct Reference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    Reference* pointer;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, Reference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, Reference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853bf0
int CombatBehaviorChargingMovement_lambda_7ce62c09_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.pointer);

    Reference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_7ce62c09_operator_call

// @f4 0x140853cc0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorChargingMovement_lambda_700a7aa9_operator_call {
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((Reference*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853cc0
int CombatBehaviorChargingMovement_lambda_700a7aa9_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference**)&sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorChargingMovement_lambda_700a7aa9_operator_call

// @f4 0x140853eb0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorMemberFunc1 {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853eb0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)(bool), bool> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Expression.Function)(Expression.Arg1);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorMemberFunc1

// @f4 0x140853f20  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA, ContextBaseB
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc)() const;

struct ValueNode
{
    MemberFunc func;
    char pad00[0x30];

};

uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement(const ValueNode* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->func)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement

// @f4 0x140853f80  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement_2 {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853f80
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Expression.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement_2

// @f4 0x140853fe0  game/ai/combat/CombatBehaviorExpression.h:157
namespace ns_CombatBehaviorMemberFunc1_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853fe0
template<> template<>
CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)(bool), bool>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Function)(Arg1);
}
}   // namespace ns_CombatBehaviorMemberFunc1_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement

// @f4 0x140854050  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement_bool_Co {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA, ContextBaseB
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc)() const;

struct ValueNode
{
    MemberFunc func;
    char pad00[0x30];

};

uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement(const ValueNode* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->func)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextChargingMovement_bool_Co

// @f4 0x1408540b0  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1408540b0
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorChargingMovement

// @f4 0x140854110  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc1 {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* slot);

// Hands the sub-object's value to the object's callback.
void CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc1(CallbackObject* self)
{
    self->callback(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&self->unk08));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc1

// @f4 0x140854260  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_float_float {


// src: PDB 1.10.155
struct CombatBehaviorFunc1
{
    float (*Function)(Actor *);         // +0x00
    CombatBehaviorAttacker Data1;       // +0x08
};

// CombatBehaviorTree::CombatBehaviorAttacker::operator Actor *
// src: PDB 1.10.155
extern Actor *CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(CombatBehaviorAttacker *pAttacker);

// CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>::operator float
// src: PDB 1.10.155
float CombatBehaviorFunc1_operator_cast_float_float(CombatBehaviorFunc1 *pThis)
{
    Actor *pActor = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&pThis->Data1);
    return pThis->Function(pActor);
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_float_float

// @f4 0x140854410  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc

// @f4 0x140854440  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement

// @f4 0x1408544b0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement_2 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement_2(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorChargingMovement_2

// @f4 0x140854520  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc {
// src: reasoned name. A step: a follow-up to run, and a function applied to the step itself.
struct SelfStep {
    void (*next)();               // 00
    void (*apply)(SelfStep* step);  // 08
};

// src: reasoned name (one instance of a template). Applies the step to itself, then runs the follow-up.
void CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc(SelfStep* step)
{
    step->apply(step);
    step->next();
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc

// @f4 0x140854540  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMemberFunc1 {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140854540
template<> template<>
CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)(bool) const, bool> > >::operator bool() const {
    return Function((CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Arg1.Expression.Function)(Arg1.Expression.Arg1));
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMemberFunc1

// @f4 0x1408545b0  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement

// @f4 0x140854620  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement_2 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;
};

bool CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement_2(const Expression* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*expr->member)());
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement_2

// @f4 0x140854d60  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_unsigned_int_int(void* apThis);

void* CombatBehaviorTree_AddValueNode_int(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_unsigned_int_int(apThis);
	return apThis;
}

// @f4 0x140854d80  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement(apThis);
	return apThis;
}

// @f4 0x140854da0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextChargingMovement_bool(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextChargingMovement_bool(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextChargingMovement_bool(apThis);
	return apThis;
}

// @f4 0x140854dc0  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorMemberFunc {
void CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorMemberFunc(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorMemberFunc(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorMemberFunc(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorMemberFunc

// @f4 0x140854de0  game/ai/combat/CombatBehaviorTree.h:75
namespace ns_CombatBehaviorTree_AddValueNodeF_CombatBehaviorFunc1 {
void CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorFunc1(void* apThis);

void* CombatBehaviorTree_AddValueNodeF_CombatBehaviorFunc1(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorFunc1(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeF_CombatBehaviorFunc1

// @f4 0x1408550f0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorMemberFunc {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorMemberFunc(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorMemberFunc

// @f4 0x1408551e0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorFunc1 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_ValueNode_s[];     // "ValueNode - %s"

// A temporary BSFixedString; the destructor is FUN_141b41e60.
class BSFixedString_dtor_;
BSFixedString_dtor_* BSFixedString_ctor_char(BSFixedString_dtor_* self, const char* s) throw();
class BSFixedString_dtor_
{
public:
    const char* data;
    ~BSFixedString_dtor_() throw();
};

class BSFixedString_dtor_;
// A stored BSFixedString; its assignment is FUN_141b41fc0.
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString_dtor_& other) throw();

    const char* pData;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    };
}

template <class F, class C>
class CombatBehaviorFunc1
{
public:
    void* data[2];
};

template <class F>
class CombatBehaviorExpression
{
public:
    F func;
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > AttackerFloatExpression;

struct CombatBehaviorTreeNode
{
    void* pad00;
    BSFixedString Name;      // 0x08
};

// src: RTTI (vtable ??_7?$CombatBehaviorTreeValueNodeT@IW4TYPE@CombatInventoryItem@@@@6B@)
template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeValueNodeT(CombatBehaviorTreeNode* context, const Value& value) throw() : context(context), value(value) {}
    virtual ~CombatBehaviorTreeValueNodeT();

    CombatBehaviorTreeNode* context;    // 0x28
    Value value;                        // 0x30
};

// The registration entry for a named node; its constructor is FUN_1410c95a0.
class NodeEntry_CombatBehaviorTree_AddNode
{
public:
    NodeEntry_CombatBehaviorTree_AddNode(const char* name, CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor* node);

    void* data[2];
};

NodeEntry_CombatBehaviorTree_AddNode CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorFunc1(const char* apName, const AttackerFloatExpression* arValue, CombatBehaviorTreeNode* apNode)
{
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor* node =
        new CombatBehaviorTreeValueNodeT<float, AttackerFloatExpression>(apNode, *arValue);
    {
        BSFixedString_dtor_ tmp;
        apNode->Name = *BSFixedString_ctor_char(&tmp, apName);
    }
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ValueNode_s, apName);
    return NodeEntry_CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_float_CombatBehaviorFunc1

// @f4 0x1408552e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChildSelector_RandomChanceChildSelector {
struct Elem8 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_RandomChanceChildSelector();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_RandomChanceChildSelector() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk04 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140855330  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector {
class CombatBehaviorThread;


class ConditionalChildSelector
{
public:
    char sel;
};

extern float AITimer_fTimer;    // current AI timer time

class AITimer
{
public:
    AITimer() throw() : fLastUpdate(-3.402823466e+38f), fInterval(-3.402823466e+38f) {}
    float fLastUpdate;      // 0x00
    float fInterval;        // 0x04
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    CombatBehaviorDynamicSelector() throw()
        : pChildThread(0), uiCurrentChild(0xffffffff), fInterval(1.0f)
    {
        float fNow = AITimer_fTimer;
        UpdateTimer.fInterval = 1.0f;
        UpdateTimer.fLastUpdate = fNow;
    }

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
    float fInterval;                        // 0x14
    AITimer UpdateTimer;                    // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* s, uint32_t p) throw() : pStack(s), uiPosition(p) {}
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t size);
    template <class T> ObjectPtr Allocate();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x140855330
template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t newSize = uiSize + sizeof(T);
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    ObjectPtr result(this, position);
    uiSize = newSize;
    new (pBuffer + position) T();
    return result;
}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >();
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector

// @f4 0x1408553b0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector_ConditionalChildSelector_float {
extern float AITimer_fTimer;

struct TimedValue {
    TimedValue() : time(-FLT_MAX), value(-FLT_MAX) {}
    void Set(float newTime, float newValue) {
        value = newValue;
        time = newTime;
    }

    float time;
    float value;
};

struct TimedEntry {
    TimedEntry(float initialValue) : unk08(0), id(0xffffffff), initial(initialValue) {
        last.Set(AITimer_fTimer, initialValue);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t id;
    float initial;
    TimedValue last;
};

struct CombatBehaviorStack;

struct PoolHandle {
    CombatBehaviorStack* pool;
    uint32_t offset;
};

struct CombatBehaviorStack {
    PoolHandle CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector(const float& value);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* pool, uint32_t size);

// Allocates a timed entry in the pool and returns its handle.
PoolHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector(const float& arData1) {
    uint32_t newUsed = uiSize + sizeof(TimedEntry);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    PoolHandle handle;
    uint32_t offset = uiSize;
    handle.pool = this;
    handle.offset = offset;
    uiSize = newUsed;
    new (pBuffer + offset) TimedEntry(arData1);
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicSelector_ConditionalChildSelector_float

// @f4 0x140855440  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_NextChildSelector {
struct Result;

struct Entry {
	uint32_t first;
	int marker;
};

struct CombatBehaviorStack {
	char* pBuffer;
	uint32_t uiBufferSize;
	uint32_t uiSize;

	void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
	Result CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_NextChildSelector();
};

struct Result {
	CombatBehaviorStack* buffer;
	uint32_t offset;
};

Result CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_NextChildSelector()
{
	Result r;
	uint32_t newSize = uiSize + 8;
	CombatBehaviorStack_CheckBuffer(newSize);
	r.buffer = this;
	r.offset = uiSize;
	uiSize = newSize;
	Entry* p = (Entry*)(pBuffer + r.offset);
	if (p)
		p->marker = -1;
	return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x140855490  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAOEAttack {
struct BehaviorState
{
    void* action;
    void* target;
    float lastUpdate;
    float nextUpdate;

    BehaviorState() : action(0), target(0), lastUpdate(-FLT_MAX), nextUpdate(-FLT_MAX) {}
};

struct CombatBehaviorStack;

struct BehaviorStateHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    BehaviorStateHandle CombatBehaviorStack_Allocate_CombatBehaviorAOEAttack();
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);

BehaviorStateHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAOEAttack()
{
    const uint32_t newSize = uiSize + sizeof(BehaviorState);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = uiSize;
    BehaviorStateHandle handle = { this, offset };
    uiSize = newSize;
    new (pBuffer + offset) BehaviorState;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAOEAttack

// @f4 0x1408554f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAdvance {
struct ZeroBlock32 { uint64_t a, b, c, d; };
struct ByteStack;
void CombatBehaviorStack_CheckBuffer(ByteStack* self, uint32_t size);
struct StackSlot { ByteStack* owner; uint32_t offset; };
struct ByteStack { char* data; uint32_t capacity; uint32_t size; StackSlot Push32(); };
StackSlot ByteStack::Push32() { uint32_t n = size + 0x20; CombatBehaviorStack_CheckBuffer(this, n); StackSlot r; r.owner = this; r.offset = size; size = n; ZeroBlock32* p = (ZeroBlock32*)(data + r.offset); if (p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; } return r; }
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAdvance

// @f4 0x140855550  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAnimate {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorAnimate();
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Inner
{
	Inner() { u10 = 0xff7fffff; u14 = 0xff7fffff; u0 = 0; u8 = 0; }
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Blob2
{
	Blob2() : u18(0x19), u20(1) {}
	Inner kInner;
	unsigned __int64 u18;
	unsigned char u20;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAnimate()
{
	unsigned int v0 = this->uiSize + 0x28;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	new ((char*)this->pBuffer + v1) Blob2;
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAnimate

// @f4 0x1408555c0  game/ai/combat/CombatBehaviorStack.inl:113
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAnimate_CombatAnimation {
// src: PC_PDB_2019 0x1408555c0
// CombatBehaviorStack::Allocate<CombatBehaviorAnimate, enum CombatAnimation::ANIM, int, bool>
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    unsigned int hActor;
    unsigned int uiPad14;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 ActionInput::Data  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(int aiData) : iData(aiData) { }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation::ANIM  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_NONE = 0
    };
};

class CombatBehaviorContextChargingMovement;
class CombatBehaviorAction;

// game/ai/combat/combatbehaviorcontext.h
template <class TContext, class TBase>
class CombatBehaviorContextChild
{
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorAnimate  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorAnimate
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>
{
public:
    CombatBehaviorAnimate(CombatAnimation::ANIM aeAnimation, ActionInput::Data aAnimData,
        bool abTurnTowardTarget)
        : eAnimation(aeAnimation), ActionData(aAnimData)
    {
        bTurnTowardTarget = abTurnTowardTarget;
    }

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer fAnimTimer;
    CombatAnimation::ANIM eAnimation;
    ActionInput::Data ActionData;
    bool bTurnTowardTarget;

private:
    CombatBehaviorAnimate(CombatBehaviorAnimate&);
    CombatBehaviorAnimate& operator=(CombatBehaviorAnimate&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1, class TData2, class TData3>
    ObjectPtr Allocate(const TData1& arData1, const TData2& arData2,
        const TData3& arData3);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1, class TData2, class TData3>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1,
    const TData2& arData2, const TData3& arData3)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1, arData2, arData3);

    return kPtr;
}

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorAnimate, CombatAnimation::ANIM, int, bool>(
    const CombatAnimation::ANIM& arData1, const int& arData2, const bool& arData3);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAnimate_CombatAnimation

// @f4 0x140855660  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBackoff {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// The second copy of RangeStream::AppendEntry (0x1408557b0) in this unit. It is declared on a derived view so that
// RangeStream keeps the same definition in this unit.
struct LocalRangeStream : RangeStream {
    RangeStreamRef AppendEntry();
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it; byte copy of 0x1408557b0)
RangeStreamRef LocalRangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBackoff

// @f4 0x1408557b0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCircle {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCircle

// @f4 0x140855880  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallback {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorFallback();
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Blob2
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFallback()
{
	unsigned int v0 = this->uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob2* v2 = (Blob2*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	v2->u8 = 0xff7fffff;
	v2->uc = 0xff7fffff;
	v2->u0 = 0;
	v2->u10 = 0xff7fffff;
	v2->u14 = 0xff7fffff;
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFallback

// @f4 0x140855970  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorForceFail {
struct Pool {
    uint8_t header[0xc];
    uint32_t count;
};

struct Range {
    Pool* pool;
    uint32_t first;
};

void CombatBehaviorStack_CheckBuffer(Pool* pool, uint32_t capacity);

Range* CombatBehaviorStack_Allocate_CombatBehaviorForceFail(Pool* pool, Range* result) {
    uint32_t newCount = pool->count + 4;
    CombatBehaviorStack_CheckBuffer(pool, newCount);
    uint32_t firstIndex = pool->count;
    result->pool = pool;
    result->first = firstIndex;
    pool->count = newCount;
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorForceFail

// @f4 0x140855a80  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorRepeat();
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorRepeat()
{
	unsigned int v0 = this->uiSize + 0x10;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob2* v2 = (Blob2*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 3;
	v2->u4 = 0x3a83126f;
	v2->u8 = 0xff7fffff;
	v2->uc = 0xff7fffff;
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat

// @f4 0x140855af0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorReposition {
struct ZeroBlock32 { uint64_t a, b, c, d; };
struct ByteStack;
void CombatBehaviorStack_CheckBuffer(ByteStack* self, uint32_t size);
struct StackSlot { ByteStack* owner; uint32_t offset; };
struct ByteStack { char* data; uint32_t capacity; uint32_t size; StackSlot Push32(); };
StackSlot ByteStack::Push32() { uint32_t n = size + 0x20; CombatBehaviorStack_CheckBuffer(this, n); StackSlot r; r.owner = this; r.offset = size; size = n; ZeroBlock32* p = (ZeroBlock32*)(data + r.offset); if (p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; } return r; }
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorReposition

// @f4 0x140855b50  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSequence {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that runs its children in order.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSequence {
public:
    CombatBehaviorSequence() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorSequence on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSequence>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSequence) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSequence;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSequence

// @f4 0x140855ba0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardFlag {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardFlag(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSetBlackboardFlag

// @f4 0x140855c60  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSideswipe {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorSideswipe(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x38));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x30) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSideswipe

// @f4 0x140855cd0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSprintAway {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorSprintAway(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = static_cast<uint64_t>(0);
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSprintAway

// @f4 0x140855d30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSurround {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorSurround();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSurround() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSurround

// @f4 0x140855d80  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw {
void CombatBehaviorStack_CheckBuffer(void* pool, uint32_t size);
void CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(void* p);

struct Pool_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw {
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

struct Handle {
    Pool_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw* pool;
    uint32_t offset;
};

struct Entry {
    uint32_t header;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    void* p[3];
    uint8_t flag;
};

Handle* CombatBehaviorStack_Allocate_CombatBehaviorWithdraw(Pool_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw* pool, Handle* out) {
    uint32_t newUsed = pool->used + 0x30;
    CombatBehaviorStack_CheckBuffer(pool, newUsed);
    uint32_t old = pool->used;
    pool->used = newUsed;
    out->pool = pool;
    out->offset = old;
    Entry* e = (Entry*)(pool->data + old);
    if (e) {
        CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw((uint8_t*)&e->header + 1);
        e->a = 5;
        e->b = 5;
        e->p[0] = 0;
        e->p[1] = 0;
        e->p[2] = 0;
        e->flag = 0;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw

// @f4 0x140855df0  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw_CombatPath {
struct CombatPath
{
    enum SPEED { SPEED_WALK };
};

struct CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw_
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw_() throw();
};

struct Speeds { Speeds(CombatPath::SPEED a, CombatPath::SPEED b) throw() : speed1(a), speed2(b) {} CombatPath::SPEED speed1; CombatPath::SPEED speed2; };
class CombatAimController;
class CombatDisableActionController;
class CombatBehaviorWithdraw
{
public:
    CombatBehaviorWithdraw(CombatPath::SPEED aeSpeed1, CombatPath::SPEED aeSpeed2) throw()
        : speeds(aeSpeed1, aeSpeed2)
    {
        p10 = 0;
        p18 = 0;
        p20 = 0;
        flag28 = false;
    }

    char pad00;                                         // 0x00
    CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw_ sink;         // 0x01
    Speeds speeds;                            // 0x04
    CombatPath* p10;
    CombatAimController* p18;
    CombatDisableActionController* p20;
    bool flag28;
    char pad29[7];
};

class CombatBehaviorStack
{
public:
    struct ObjectPtr
    {
        ObjectPtr(const CombatBehaviorStack* s, uint32_t p) throw() : pStack(s), uiPosition(p) {}
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t size);
    template <class T, class A, class B> ObjectPtr Allocate(const A& arData1, const B& arData2);

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x140855df0
template <class T, class A, class B>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const A& arData1, const B& arData2)
{
    uint32_t newSize = uiSize + sizeof(T);
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    ObjectPtr result(this, position);
    uiSize = newSize;
    new (pBuffer + position) T(arData1, arData2);
    return result;
}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWithdraw, CombatPath::SPEED, CombatPath::SPEED>(const CombatPath::SPEED&, const CombatPath::SPEED&);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw_CombatPath

// @f4 0x140855e80  game/ai/combat/CombatBehaviorStack.inl:113
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw_CombatPath_SPEED_bool {
// src: PC_PDB_2019 0x140855e80
namespace CombatPath { enum SPEED { SPEED_0=0, SPEED_1=1, SPEED_2=2, SPEED_3=3 }; }
class CombatBehaviorWithdraw;
class CombatNonSupportContactEvent;
template <class T, class U> class CombatBehaviorEventSink { public: CombatBehaviorEventSink() throw(); };
struct CombatBehaviorWithdrawImpl {
  unsigned char tag;
  CombatBehaviorEventSink<CombatBehaviorWithdraw, CombatNonSupportContactEvent const> sink;
  unsigned char pad2[2];
  CombatPath::SPEED e1;
  CombatPath::SPEED e2;
  unsigned char padC[4];
  unsigned long long z0,z1,z2;
  bool flag;
  CombatBehaviorWithdrawImpl(CombatPath::SPEED, CombatPath::SPEED, bool) throw();
};
class CombatBehaviorStack {
public:
  class ObjectPtr { public: const CombatBehaviorStack* pStack; unsigned int uiPosition; };
  unsigned char* pBuffer; unsigned int uiBufferSize; unsigned int uiSize;
  void CheckBuffer(unsigned int);
  template<class T,class S1,class S2,class B> ObjectPtr Allocate(S1 const& a, S2 const& b, B const& c) throw();
};
inline CombatBehaviorWithdrawImpl::CombatBehaviorWithdrawImpl(CombatPath::SPEED a, CombatPath::SPEED b, bool c) throw() {
  e1 = a; e2 = b; memset(&z0,0,24); flag = c;
}
template<class T,class S1,class S2,class B>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(S1 const& arData1, S2 const& arData2, B const& arData3) throw() {
  unsigned int newSize = uiSize + 0x30;
  CheckBuffer(newSize);
  ObjectPtr result;
  unsigned int pos = uiSize;
  result.pStack = this;
  result.uiPosition = pos;
  uiSize = newSize;
  CombatBehaviorWithdrawImpl* obj = (CombatBehaviorWithdrawImpl*)(pBuffer + pos);
  if (obj) {
    ::new ((void*)obj) CombatBehaviorWithdrawImpl(arData1, arData2, (bool)arData3);
  }
  return result;

}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<
  CombatBehaviorWithdraw,CombatPath::SPEED,CombatPath::SPEED,bool>(
  CombatPath::SPEED const&,CombatPath::SPEED const&,bool const&);
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWithdraw_CombatPath_SPEED_bool

// @f4 0x140855f20  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_CombatBehaviorChargingMovement {
struct BSFastNavmeshEdgeHandle
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class BSNavmeshInfo;
struct BSNavmeshTriHandle
{
    BSNavmeshTriHandle(const BSNavmeshTriHandle& o) throw() : pNavmesh(o.pNavmesh), usTriangle(o.usTriangle) {}
    BSNavmeshInfo* pNavmesh;
    uint16_t usTriangle;
};

class BSFastNavmeshTriLocation
{
public:
    BSNavmeshTriHandle hTriangle;
    NiPoint3 kLocation;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    char Flags;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    void* Reserve() throw();
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> Node;

// src: PC_PDB_2019 0x140855f20
template <>
template <>
Node* BSTObjectArena<Node, BSTObjectArenaHeapAlloc, 512>::Allocate<CombatNavmeshSearchNode>(const CombatNavmeshSearchNode& arU0) throw()
{
    void* memory = Reserve();
    return memory ? new (memory) Node(arU0) : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_CombatBehaviorChargingMovement

// @f4 0x140855ff0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator {
struct SortEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct SortEntryArray
{
    SortEntry* data;
};

void BSTArrayInternal_SwapElements(SortEntry* destination, SortEntry* source, SortEntry* temp, uint32_t size);

void ArrayReverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator(SortEntryArray* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t index = auiStart;
    uint32_t remaining = auiEnd;
    do {
        SortEntry temp;
        SortEntry* base = arArray->data;
        BSTArrayInternal_SwapElements(&base[index], &base[remaining], &temp, sizeof(SortEntry));
        ++index;
        --remaining;
    } while (index < remaining);
}
}   // namespace ns_ArrayReverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator

// @f4 0x140856050  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_Actor_NiPoint3 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_4;
};

void* CombatUtilities_CheckDistance_Actor_NiPoint3(TargetObject* self, void* arArg1, void* arArg2) {
    void* param_rax = *(void**)arArg1;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_NiPoint3(param_rax, arArg2);
    self->unk_field_4 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckDistance_Actor_NiPoint3

// @f4 0x140856080  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_BSPointerHandleSmartPointer {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult* CombatUtilities_CheckDistance_BSPointerHandleSmartPointer_CombatBehaviorChargingMovement(FloatResult* result, void* const* arArg1, const DataHolder* arArg2)
{
    float value = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(*arArg1, arArg2->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace ns_CombatUtilities_CheckDistance_BSPointerHandleSmartPointer

// @f4 0x1408560b0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatBehaviorChargingMovement {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult* CombatUtilities_CheckDistance_CombatBehaviorChargingMovement(FloatResult* result, const DataHolder* arArg1, const DataHolder* arArg2)
{
    float value = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(arArg1->data, arArg2->data);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatBehaviorChargingMovement

// @f4 0x1408560e0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_NiPoint3 {
// src: reasoned name. An object whose pointer at +8 is passed on.
struct DataHolder {
    void* unk00;  // 00
    void* data;   // 08
};

// src: reasoned name. A float result with a cleared word after it.
struct FloatResult {
    float value;     // 00
    uint32_t extra;  // 04
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(void* first, void* second);  // computes the value

// src: reasoned name (one instance of a template). Stores the computed float and clears the extra word; returns
// the result.
FloatResult* CombatUtilities_CheckDistance_CombatHandlePtr_Actor_NiPoint3(FloatResult* result, const DataHolder* arArg1, void* arArg2)
{
    float value = CombatUtilities_CalculateDistanceSquared_NiPoint3(arArg1->data, arArg2);
    result->extra = 0;
    result->value = value;
    return result;
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_NiPoint3

// @f4 0x1408561b0  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_CombatNavmeshSearchNode {
extern void BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_CombatNavmeshSearchNode(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(self, base + 0x8, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_CombatNavmeshSearchNode

// @f4 0x140856210  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(TreePool* pool, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
	TreeNode* node = *appNode;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(pool, child, arFunctor, abFreeMemory);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(pool, child, arFunctor, abFreeMemory);
		}
		if (abFreeMemory)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode

// @f4 0x140856300  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_700a7aa9 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_700a7aa9(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_700a7aa9

// @f4 0x140856510  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_7ce62c09 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

template <unsigned A, unsigned B> struct BSUntypedPointerHandle {
  unsigned handle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> HandleList;

struct HandleIterator {
  ActorHandle *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ActorHandle *entries() const { return static_cast<ActorHandle *>(data); }
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
}
enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(const ActorHandle &entry, bool &remove) const {
    ResolvedActor owner(entry.handle);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: PC_PDB_2019 0x140856510
template <>
void HandleList::ConditionalRemove<ProximityVisitor>(
    const ProximityVisitor &visit, bool unordered) {
  HandleList &list = *this;
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.size - moved;
        list.MoveItems(list.entries(), index, source, moved,
                             sizeof(ActorHandle));
        --list.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.size == 1) {
          if (list.entries())
            list.size = 0;
        } else {
          unsigned remaining = list.size - index - 1;
          list.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(ActorHandle));
          --list.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_7ce62c09

// @f4 0x140856880  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray

// @f4 0x140856990  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_float_bool {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

typedef BSTTuple<float, BSTTuple<unsigned, bool>> MovementEntry;

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x140856990
void BSTArray<MovementEntry, BSScrapArrayAllocator>::ConstructItems<const MovementEntry&>(unsigned aiStartIndex, unsigned aiCount, const MovementEntry& aP0)
{
    MovementEntry* next = static_cast<MovementEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementEntry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_float_bool

// @f4 0x140856ae0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode {
// src: PC_PDB_2019 0x140856ae0
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::ConstructItems<CombatNavmeshSearchNode const&>
// (Game/AI/Combat/CombatBehaviorChargingMovement.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};


struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::ConstructItems<const CombatNavmeshSearchNode&>(unsigned int, unsigned int, const CombatNavmeshSearchNode&);
}   // namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode

// @f4 0x140856cd0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatProblematicTargets {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern float fCombatChargingProblematicTargetIgnoreSeconds_uValue_str;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(const ObjectRefHandle& handle) : target(handle), time(fCombatChargingProblematicTargetIgnoreSeconds_uValue_str) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140856cd0
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CombatProblematicTargets

// @f4 0x140856db0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
class ScrapHeap;
class NavMesh;

struct TriangleRef {
    NavMesh* mesh;
    unsigned short triangle;

    TriangleRef(const TriangleRef& other) : mesh(other.mesh), triangle(other.triangle) {}
};

struct PathPoint {
    float x, y, z;

    PathPoint(const PathPoint& other) : x(other.x), y(other.y), z(other.z) {}
};

struct TrianglePoint {
    TriangleRef face;
    PathPoint position;
};

struct PathLocation {
    TrianglePoint point;
    float distance;
    unsigned short index;
    unsigned char flags;
    unsigned char kind;
};

struct PathLink {
    TriangleRef face;
    unsigned index;
};

struct PathEntry {
    PathLocation location;
    PathLink link;

    PathEntry(const PathLocation& location, const PathLink& link) : location(location), link(link) {}
};

struct PathStorage {
    ScrapHeap* heap;
    PathEntry* entries;
};

void BSTArray_ConstructItems_BSFastNavmeshEdgeHandle(PathStorage* storage, unsigned aiStartIndex, unsigned aiCount, const PathLocation& aP0,
                   const PathLink& aP1)
{
    PathEntry* next = storage->entries + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathEntry(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x140857030  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BSTTuple {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_BSTTuple_uchar(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_uchar_bool(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo_BSTTuple(Container* self, Container* arRhs)
{
    if (self == arRhs)
        return;

    Entry* entry = arRhs->inner.data;
    if (entry != 0) {
        uint32_t count = arRhs->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple_uchar(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        arRhs->inner.count = 0;
    }

    uint32_t count = arRhs->inner.count;
    arRhs->inner.count10 = count;
    arRhs->inner.count14 = count;
    Container* temp = arRhs;
    BSTScatterTableBase_ForEachImpl_uchar_bool(&self->inner, &temp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_BSTTuple

// @f4 0x1408572d0  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge* vtbl;
};

struct CombatGroup
{
	uint8_t pad00[0x30];
	uint32_t MemberArray_iSize; // 0x30
};

struct CombatController
{
	uint8_t pad00[0x40];
	CombatGroup* pCombatGroup; // 0x40
};

struct Actor
{
	uint8_t pad00[0x328];
	CombatController* pCombatController; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_9(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_5(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_13(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x1A8);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x150);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_9(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x170);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_5(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x118);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_13(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge

// @f4 0x1408574b0  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw
{
	uint64_t bits;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw* vtbl;
};

struct CombatGroup
{
	uint8_t pad00[0x30];
	uint32_t MemberArray_iSize; // 0x30
};

struct CombatController
{
	uint8_t pad00[0x40];
	CombatGroup* pCombatGroup; // 0x40
};

struct Actor
{
	uint8_t pad00[0x328];
	CombatController* pCombatController; // 0x328
};

bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_3(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_11(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_7(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);
CombatPath* CombatPathT_ctor_CombatBehaviorChargingMovement_15(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw aParameters)
{
	CombatPath* made;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x140);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_3(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xE8);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_11(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x108);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_7(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			made = memory ? CombatPathT_ctor_CombatBehaviorChargingMovement_15(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	made->vtbl->Setup(made, aParameters);
	return made;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw

// @f4 0x140857690  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc {
// The combat behavior expression templates only have to name the node's
// vtable here; their bodies live in the game's own headers.
template <class T> class CombatBehaviorExpression;
template <class F> class CombatBehaviorFunc;
template <class F, class E> class CombatBehaviorFunc1;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Heap context initialiser, and the node base's constructor.
void MemoryManager_UpdateInitState(void* context, void* mode);
void CombatBehaviorTreeNode_ctor(void* object);

// The two function objects a conditional node copies out of its input.
struct CombatBehaviorNodeInput {
    void* condition;
    void* expression;
};

// src: RTTI
template <class Expr>
class CombatBehaviorTreeConditionalNode {
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual void Unknown() {}
    uint8_t baseData[0x20];
    void* condition;
    void* expression;
    bool enabled;
};

typedef CombatBehaviorTreeConditionalNode<
    CombatBehaviorExpression<
        CombatBehaviorFunc1<bool (*)(float),
            CombatBehaviorExpression<CombatBehaviorFunc<float (*)(void)> > > > > CombatBehaviorConditionalNode;

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

void* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc(CombatBehaviorNodeInput* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatBehaviorConditionalNode* node =
        static_cast<CombatBehaviorConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        new (node) CombatBehaviorConditionalNode;
        node->condition = arCondition->condition;
        node->expression = arCondition->expression;
        node->enabled = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc

// @f4 0x140857730  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_float_CombatBehaviorMemberFunc1 {
class MemoryManager {
protected:
    static void UpdateInitState(char* state, uint32_t* initFlag);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    static void EnsureInit(char* state, uint32_t* initFlag) {
        if (*initFlag != 2) {
            UpdateInitState(state, initFlag);
        }
    }
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

class CombatBehaviorContextChargingMovement {};

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {};

template <class E>
class CombatBehaviorExpression {
public:
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
};

template <class F, class E>
class CombatBehaviorFunc1 {};

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode();
    virtual void V0();
    uint8_t pad08[0x20];
};

template <class Expr>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    Expr expr;
    bool flag;
    __forceinline CombatBehaviorTreeConditionalNode(const Expr& e, bool f) : expr(e), flag(f) {}
    virtual void V0();
};

typedef CombatBehaviorExpression<
    CombatBehaviorFunc1<
        bool (*)(float),
        CombatBehaviorExpression<
            CombatBehaviorMemberFunc1<
                CombatBehaviorContextChargingMovement,
                float (CombatBehaviorContextChargingMovement::*)(bool) const,
                bool>>>>
    TargetExpr;

typedef CombatBehaviorTreeConditionalNode<TargetExpr> TargetNode;

extern "C" TargetNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1(const TargetExpr& arCondition, bool abFail) {
    MemoryManager::EnsureInit(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(0x50, 0, false);
    if (mem) {
        return new (mem) TargetNode(arCondition, abFail);
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_float_CombatBehaviorMemberFunc1

// @f4 0x1408577e0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorChargingMovement {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* flags);
extern void CombatBehaviorTreeNode_ctor(void* object);

class CombatBehaviorContextChargingMovement;

template <class T, class MemberFunc>
class CombatBehaviorMemberFunc { };


// The 24 bytes the node copies out of its first parameter.
struct CombatBehaviorSource {
    void* first;
    void* second;
    void* third;
};

// src: RTTI (?$CombatBehaviorTreeConditionalNode@...@@6B@)
template <class Expr>
class CombatBehaviorTreeConditionalNode {
public:
    CombatBehaviorTreeConditionalNode(const CombatBehaviorSource* source, bool flag)
        : field28(source->first), field30(source->second), field38(source->third), flag40(flag) { }

    virtual void Evaluate() { }

private:
    uint8_t unk_08[0x20];
    void* field28;
    void* field30;
    void* field38;
    bool flag40;
    uint8_t unk_41[7];
};

typedef float (CombatBehaviorContextChargingMovement::*ChargingMovementFunc)();
typedef CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, ChargingMovementFunc> MemberFuncExpression;
typedef CombatBehaviorExpression<MemberFuncExpression> InnerExpression;
typedef CombatBehaviorFunc1<bool (*)(float), InnerExpression> ChargingExpression;
typedef CombatBehaviorExpression<ChargingExpression> OuterExpression;
typedef CombatBehaviorTreeConditionalNode<OuterExpression> ConditionalNode;

static_assert(sizeof(ConditionalNode) == 0x48, "node size");

ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement(const CombatBehaviorSource* arCondition, bool abFail) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    ConditionalNode* node = (ConditionalNode*)MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        new (node) ConditionalNode(arCondition, abFail);
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorChargingMovement

// @f4 0x140857920  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextChargingMovement {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextChargingMovement;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextChargingMovement

// @f4 0x140857990  game/ai/combat/CombatBehaviorTree.inl:276
namespace ns_CombatBehaviorTree_CreateExpression_float_Actor {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_float_Actor: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_float_Actor(Pair* result, void* aFunc)
{
    Pair local;
    local.first = aFunc;
    *result = local;
    return result;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_float_Actor

// @f4 0x140857a50  game/ai/combat/CombatBehaviorTree.inl:235
namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement {
struct ValueField
{
    float value;
    uint8_t unknown004[4];
};

struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    ValueField value010;
};

Value* CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement(Value* output, Value* aFunc, const float* arData1)
{
    Value result;
    result.unknown000 = aFunc->unknown000;
    result.unknown008 = aFunc->unknown008;
    result.value010.value = *arData1;
    *output = result;
    return output;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement

// @f4 0x140857aa0  game/ai/combat/CombatBehaviorTree.inl:235
namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_bool {
struct Value
{
    uint64_t first;
    uint64_t second;
    uint8_t third;
};

Value* CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_bool(Value* destination, const Value* aFunc, const uint8_t* arData1)
{
    Value temporary = { aFunc->first, aFunc->second, *arData1 };
    *destination = temporary;
    return destination;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_bool

// @f4 0x140857af0  game/ai/combat/CombatBehaviorTree.inl:235
namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_float_bool {
struct Value
{
    uint64_t first;
    uint64_t second;
    uint8_t third;
};

Value* CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_float_bool(Value* destination, const Value* aFunc, const uint8_t* arData1)
{
    Value temporary = { aFunc->first, aFunc->second, *arData1 };
    *destination = temporary;
    return destination;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorContextChargingMovement_float_bool

// @f4 0x140857b50  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyCharge {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct NavMesh;

struct Goal {
    NavMesh* pNavMesh;
    unsigned short usTriangle;
    int unk0A;
    NiPoint3 Location;
};

struct RefCounted {
    void** vtable;
    long refCount;
};

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyCharge {
    CombatNavmeshSearch* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct GoalData {
    void* pSearch;
    Goal Goal;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
};

struct NodeMap {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    int unk20, unk24, unk28, unk2C;
};

struct SearchData {
    int unk00, unk04, unk08, unk0C, unk10, unk14;
    RefCounted* spTargetLocationSearch;
    RefCounted* spSearchData;
    int unk28, unk2C;
    NodeMap nodeMap;
};

struct Request {
    RefCounted* spRequest;
    GoalData GoalData;
    SearchData SearchData;
};

void CombatPathingSearchPolicyCharge_ctor(SearchData* searchData, const void* searchPolicy);
void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge(void* actor, Request* request, void* destination, __int64 params);
void BSTScatterTableBase_dtor_BSTTuple_uchar(NodeMap* nodeMap);

// src: PDB 1.10.155 -- CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge,CombatPathDestinationActor>
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyCharge(void* apActor, const CombatPathingGoalPolicyCharge* arGoalPolicy,
                    const void* arSearchPolicy, void* arDestination, __int64 aParameters)
{
    Request request;
    request.GoalData.pSearch = arGoalPolicy->pSearch;
    request.GoalData.Goal.pNavMesh = arGoalPolicy->Goal.pNavMesh;
    request.GoalData.Goal.usTriangle = arGoalPolicy->Goal.usTriangle;
    request.GoalData.Goal.Location.x = arGoalPolicy->Goal.Location.x;
    request.GoalData.Goal.Location.y = arGoalPolicy->Goal.Location.y;
    request.GoalData.Goal.Location.z = arGoalPolicy->Goal.Location.z;

    RefCounted* targetSearch = arGoalPolicy->spTargetLocationSearch;
    request.spRequest = nullptr;
    request.GoalData.spTargetLocationSearch = targetSearch;
    if (targetSearch) _InterlockedIncrement(&targetSearch->refCount);
    request.GoalData.spTargetLocationSearch = targetSearch;

    RefCounted* searchData = arGoalPolicy->spSearchData;
    request.GoalData.spSearchData = searchData;
    if (searchData) _InterlockedIncrement(&searchData->refCount);
    request.GoalData.spSearchData = searchData;

    CombatPathingSearchPolicyCharge_ctor(&request.SearchData, arSearchPolicy);
    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyCharge(apActor, &request, arDestination, aParameters);
    BSTScatterTableBase_dtor_BSTTuple_uchar(&request.SearchData.nodeMap);

    RefCounted* p;
    p = request.SearchData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.SearchData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spSearchData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.GoalData.spTargetLocationSearch;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        ((void(*)(RefCounted*))p->vtable[1])(p);
    p = request.spRequest;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete reinterpret_cast<NiRefObject*>(p);
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyCharge

// @f4 0x140857ca0  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyWithdraw {
struct StackArg { void* ptr; };

struct CombatPathingRequest {
    virtual void release(int mode) = 0;
    long uiRefCount;
};

struct RefPtr {
    CombatPathingRequest* ptr;
    ~RefPtr() {
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->release(1);
        }
    }
};

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyWithdraw {
    CombatNavmeshSearch* handle;
    float a0, a1, a2, a3, a4, a5, a6;
};

struct CombatPathingSearchPolicyWithdraw {
    void* slots[4];
};

struct RequestData {
    RefPtr ref;
    void* handle;
    float a0, a1, a2, a3, a4, a5, a6;
    void* slots[4];
};

extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw(void* owner, RequestData* request, void* arg4, StackArg arg5);

void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyWithdraw(void* apActor, const CombatPathingGoalPolicyWithdraw* arGoalPolicy, const CombatPathingSearchPolicyWithdraw* arSearchPolicy, void* arDestination, StackArg aParameters) {
    RequestData req;
    req.ref.ptr = nullptr;
    req.handle = arGoalPolicy->handle;
    req.a0 = arGoalPolicy->a0;
    req.a1 = arGoalPolicy->a1;
    req.a2 = arGoalPolicy->a2;
    req.a3 = arGoalPolicy->a3;
    req.a4 = arGoalPolicy->a4;
    req.a5 = arGoalPolicy->a5;
    req.a6 = arGoalPolicy->a6;
    req.slots[0] = arSearchPolicy->slots[0];
    req.slots[1] = arSearchPolicy->slots[1];
    req.slots[2] = arSearchPolicy->slots[2];
    req.slots[3] = arSearchPolicy->slots[3];

    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyWithdraw(apActor, &req, arDestination, aParameters);
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyWithdraw

// @f4 0x140857d70  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class RandomChanceChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChanceChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140857de0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDynamicSelector {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint8_t CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorDynamicSelector;

struct CombatBehaviorTreeNodeObject1 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" CombatBehaviorTreeNodeObject1* CombatBehaviorTree_CreateObject_CombatBehaviorDynamicSelector(uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    CombatBehaviorTreeNodeObject1* obj =
        static_cast<CombatBehaviorTreeNodeObject1*>(
            MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (obj != nullptr) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorDynamicSelector;
        obj->unk28 = *arData1;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDynamicSelector

// @f4 0x140857e60  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackSelector_NextChildSelector {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw();
    virtual ~CombatBehaviorTreeNode();

    char pad08[0x28 - 0x8];
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorFallbackSelector@VNextChildSelector@@@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

typedef CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<NextChildSelector> > FallbackNode;

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorFallbackSelector()
{
    return new FallbackNode;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x140857ed0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAOEAttack {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject<CombatBehaviorAOEAttack>.
extern char CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_vftable;

// A behaviour-tree node; only its vtable pointer is touched here.
struct CombatBehaviorTreeNode {
    const void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorAOEAttack()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_vftable;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAOEAttack

// @f4 0x140857f40  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAdvance {
extern const unsigned char CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void CombatBehaviorTreeNode_ctor(void* node);
void* MemoryManager_Allocate(unsigned char* buffer, unsigned int size, unsigned int arg3, bool arg4);
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* fence);
}

// src: PDB 1.10.155 - CombatBehaviorTreeNode
struct CombatBehaviorTreeNode
{
    const unsigned char* vftable;
};

// CombatBehaviorTree::CreateObject<CombatBehaviorAdvance>  // src: PDB 1.10.155
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorAdvance()
{
    if (MemoryManager_Instance_uiinitFence != 2u)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNode* node =
        (CombatBehaviorTreeNode*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28u, 0u, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vftable = CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_vftable;
        return node;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAdvance

// @f4 0x140857fb0  game/ai/combat/CombatBehaviorTree.inl:130
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAnimate {
struct Result1;
struct Object;
struct Arg1;
struct Arg2;

struct Result1
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Object
{
	unsigned int u0;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned char u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAnimate[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatBehaviorTreeNode_ctor(Result1*);

Result1* CombatBehaviorTree_CreateObject_CombatBehaviorAnimate(Object* arData1, Arg1* arData2, Arg2* arData3)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	CombatBehaviorTreeNode_ctor(r1);
	r1->pVtable = CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAnimate;
	r1->u28 = arData1->u0;
	r1->u2c = arData2->u0;
	r1->u30 = (unsigned char)arData3->u0;
	}
	return r1;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAnimate

// @f4 0x140858050  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBackoff {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBackoff;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBackoff>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBackoff

// @f4 0x1408580c0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChargePast {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorChargePast;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChargePast

// @f4 0x1408581b0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCircle {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCircle;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCircle>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCircle

// @f4 0x140858220  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallback {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFallback;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallback>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFallback

// @f4 0x140858290  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlipDynamicObject {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlipDynamicObject;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlipDynamicObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlipDynamicObject

// @f4 0x140858300  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorForceFail {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorForceFail;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceFail>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorForceFail

// @f4 0x140858370  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIdle_float {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorIdle_float(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorIdle_float

// @f4 0x1408583f0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat {
struct MemoryManager;

struct CombatBehaviorTreeNode
{
    const void* dispatchTable;
    void* Name;
    CombatBehaviorTreeNode* pParent;
    const char* pChildArray;
    uint32_t uiChildCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorRepeat()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatBehaviorTreeNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatchTable = CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat

// @f4 0x140858460  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorReposition {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorReposition;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorReposition>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorReposition

// @f4 0x1408584d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSequence {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSequence;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSequence>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSequence

// @f4 0x140858540  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardFlag {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardFlag[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardFlag(void** arData1, uint8_t* arData2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* node = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        ((void**)node)[0] = CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardFlag;
        *(void**)((uint8_t*)node + 0x28) = *arData1;
        *((uint8_t*)node + 0x30) = *arData2;
        return node;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSetBlackboardFlag

// @f4 0x1408585e0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSideswipe {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSideswipe;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSideswipe>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSideswipe

// @f4 0x140858650  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSprintAway {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorSprintAway;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorSprintAway>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSprintAway

// @f4 0x1408586c0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSurround {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of the behaviour-tree node class.
extern char CombatBehaviorTreeNodeObject_CombatBehaviorSurround_vftable;

// A behaviour-tree node; only its vtable pointer is touched here.
struct CombatBehaviorTreeNode {
    const void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorSurround()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorSurround_vftable;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSurround

// @f4 0x140858730  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of the behaviour-tree node class.
extern char CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_vftable;

// A behaviour-tree node; only its vtable pointer is touched here.
struct CombatBehaviorTreeNode {
    const void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x28-byte node, runs the base initialiser on it and installs the node's vtable.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_vftable;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw

// @f4 0x1408587a0  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" void CombatBehaviorTreeNode_ctor(void* object);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorWithdraw[];

// src: reasoned name — a combat behavior tree node object.
struct Obj
{
    void* m_pVtable;       // 0x00
    uint8_t m_auGap08[0x20];
    int32_t m_iField28;    // 0x28
    int32_t m_iField2c;    // 0x2c
};

// src: reasoned name — creates the node object.
Obj* CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath(int32_t* arData1, int32_t* arData2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Obj* object = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (object)
    {
        CombatBehaviorTreeNode_ctor(object);
        object->m_pVtable = CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorWithdraw;
        object->m_iField28 = *arData1;
        object->m_iField2c = *arData2;
        return object;
    }
    return NULL;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath

// @f4 0x140858830  game/ai/combat/CombatBehaviorTree.inl:130
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath_SPEED_bool {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorWithdraw[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

enum class PathSpeed : uint32_t;

struct WithdrawNode
{
    const void* const* dispatchTable;
    uint64_t nodeState[4];
    PathSpeed withdrawSpeed;
    PathSpeed returnSpeed;
    bool allowFallback;

    void CombatBehaviorTreeNode_ctor();
};

WithdrawNode* CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath_SPEED_bool(const PathSpeed& arData1, const PathSpeed& arData2,
                            const bool& arData3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    WithdrawNode* node = static_cast<WithdrawNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WithdrawNode), 0, false));
    if (node)
    {
        node->CombatBehaviorTreeNode_ctor();
        node->dispatchTable = CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorWithdraw;
        node->withdrawSpeed = arData1;
        node->returnSpeed = arData2;
        node->allowFallback = arData3;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWithdraw_CombatPath_SPEED_bool

// @f4 0x1408588e0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDynamicSelector {
struct CombatBehaviorStack;
struct Object2;

struct CombatBehaviorStack
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorThread_dtor(void*, Object2*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatBehaviorStack::Deallocate()
{
    auto t1 = (uint8_t*)m0;
    Object2* sub = (Object2*)(t1 + ((unsigned __int64)(unsigned int)(uiSize - 0x20)));
    if (sub->m8 != 0)
    {
        void* value2 = sub->m8;
        CombatBehaviorThread_dtor(sub->m8, sub);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
    }
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDynamicSelector

// @f4 0x140858970  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAOEAttack {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x18)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAOEAttack

// @f4 0x1408589d0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAdvance {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x1408633d0 destroys one.
struct StackElement {
    char bytes[0x20];

    void CombatBehaviorAdvance_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x20))->CombatBehaviorAdvance_dtor();
    uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAdvance

// @f4 0x140858a60  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorBackoff {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct ObjectStackEntry {
    NiRefObject* object;
    uintptr_t metadata;

    ~ObjectStackEntry()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
            current->DeleteThis();
    }
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void CombatBehaviorStack_Deallocate_CombatBehaviorBackoff();
};

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorBackoff()
{
    uint32_t offset = uiSize - sizeof(ObjectStackEntry);
    ObjectStackEntry* entry = reinterpret_cast<ObjectStackEntry*>(pBuffer + offset);
    entry->~ObjectStackEntry();
    uiSize -= sizeof(ObjectStackEntry);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorBackoff

// @f4 0x140858a90  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChargePast {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement {
    char bytes[0x40];

    void CombatBehaviorChargePast_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x40))->CombatBehaviorChargePast_dtor();
    uiSize -= 0x40;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChargePast

// @f4 0x140858ac0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCircle {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct ObjectStackEntry {
    NiRefObject* object;
    uintptr_t metadata;

    ~ObjectStackEntry()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
            current->DeleteThis();
    }
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void CombatBehaviorStack_Deallocate_CombatBehaviorCircle();
};

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorCircle()
{
    uint32_t offset = uiSize - sizeof(ObjectStackEntry);
    ObjectStackEntry* entry = reinterpret_cast<ObjectStackEntry*>(pBuffer + offset);
    entry->~ObjectStackEntry();
    uiSize -= sizeof(ObjectStackEntry);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorCircle

// @f4 0x140858af0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextChargingMovement {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(void* self);
extern "C" void CombatBehaviorContextChargingMovement_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorContextChargingMovement(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x70;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextChargingMovement_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextChargingMovement

// @f4 0x140858b30  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFallback {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorStack {
    char* pBuffer;      // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;    // 0C  byte offset past the top entry
    void Deallocate();
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x18-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<ObjectStackEntry*>(pBuffer + (uiSize - 0x18))->~ObjectStackEntry();
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFallback

// @f4 0x140858b60  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlipDynamicObject {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x140863590 destroys one.
struct StackElement {
    char bytes[0x40];

    void CombatBehaviorFlipDynamicObject_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x40))->CombatBehaviorFlipDynamicObject_dtor();
    uiSize -= 0x40;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlipDynamicObject

// @f4 0x140858bc0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorReposition {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x1408633d0 destroys one.
struct StackElement {
    char bytes[0x20];

    void CombatBehaviorAdvance_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x20))->CombatBehaviorAdvance_dtor();
    uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorReposition

// @f4 0x140858c10  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSideswipe {
// src: reasoned name. A 0x38-byte element of a byte stack; 0x140863640 destroys one.
struct StackElement {
    char bytes[0x38];

    void CombatBehaviorSideswipe_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x38-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x38))->CombatBehaviorSideswipe_dtor();
    uiSize -= 0x38;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSideswipe

// @f4 0x140858c40  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSprintAway {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x140863720 destroys one.
struct StackElement {
    char bytes[0x18];

    void CombatBehaviorSprintAway_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x18))->CombatBehaviorSprintAway_dtor();
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSprintAway

// @f4 0x140858c70  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSurround {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorStack {
    char* pBuffer;      // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;    // 0C  byte offset past the top entry
    void Deallocate();
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<ObjectStackEntry*>(pBuffer + (uiSize - 0x8))->~ObjectStackEntry();
    uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSurround

// @f4 0x140858ca0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWithdraw {
// src: reasoned name. A 0x30-byte element of a byte stack; 0x140863820 destroys one.
struct StackElement {
    char bytes[0x30];

    void CombatBehaviorWithdraw_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x30-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x30))->CombatBehaviorWithdraw_dtor();
    uiSize -= 0x30;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWithdraw

// @f4 0x140858cd0  game/ai/combat/CombatBehaviorTree.inl:169
namespace ns_CombatBehaviorTree_ExecuteFunction_float {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const void* const CombatBehaviorTreeNodeExecuteFunction_vftable_float[];

struct Object
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct MemberFuncData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void CombatBehaviorTreeNode_ctor(Object* node);

Object* CombatBehaviorTree_ExecuteFunction_CombatBehaviorContextChargingMovement(MemberFuncData* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Object* node = (Object*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = CombatBehaviorTreeNodeExecuteFunction_vftable_float;
        node->unk28 = arFunction->unk00;
        node->unk30 = arFunction->unk08;
        node->unk38 = arFunction->unk10;

        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_ExecuteFunction_float

// @f4 0x140858d60  game/ai/combat/CombatBehaviorTree.inl:169
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern const void* const CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorMemberFunc[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
    void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
    void CombatBehaviorTreeNode_ctor(void* p);
}

struct NewObj {
    const void* vtbl;
    uint64_t pad08[4];
    uint64_t a;
    uint64_t b;
};


struct Src {
    uint64_t a;
    uint64_t b;

    // src: reasoned name
    void* CreateClone();
};


// Allocates a 0x38-byte object, runs base ctor, sets vtable, and copies pair fields.
void* Src::CreateClone()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NewObj* obj = (NewObj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (obj) {
        CombatBehaviorTreeNode_ctor(obj);
        obj->vtbl = CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorMemberFunc;
        obj->a = a;
        obj->b = b;
        return obj;
    }
    return NULL;
}

// @f4 0x140858df0  bscore/bstarrayalg.h:197
namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor {
struct SearchEntry
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct BSFastNavmeshEdgeHandle
{
    uint64_t key;
    uint16_t subKey;
    uint8_t unknown00A[0x6];
    uint32_t value;
};

int Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor(SearchArray* arArray, BSFastNavmeshEdgeHandle* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    uint32_t index = aiStartIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->entries[index].key == arValue->key &&
            arArray->entries[index].subKey == arValue->subKey &&
            arArray->entries[index].value == arValue->value)
            result = index;
    }
    return result;
}
}   // namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor

// @f4 0x140858e50  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_6fd958b2 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t value;
    uint8_t unknown00A[0xE];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_lambda_6fd958b2(Container* arArray, uint16_t* arValue, unsigned int aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    unsigned int index = aiStartIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->entries[index].value == *arValue)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_lambda_6fd958b2

// @f4 0x140858ea0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ad3dc945 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_ad3dc945(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_ad3dc945

// @f4 0x140858ef0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_28c965f9 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_28c965f9

// @f4 0x140858f40  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_f63dd479 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_f63dd479

// @f4 0x140858f90  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_CombatBehaviorChargingMovement {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, BSTTuple<uint32_t, bool>>, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator, BSTTuple<float, BSTTuple<uint32_t, bool>>>(BSTArray<BSTTuple<float, BSTTuple<uint32_t, bool>>, BSScrapArrayAllocator>& array, BSTTuple<float, BSTTuple<uint32_t, bool>>& key, TupleUtils::FirstObjectSortingFunctor<float, BSTTuple<uint32_t, bool>>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, BSTTuple<uint32_t, bool>>& item = static_cast<BSTTuple<float, BSTTuple<uint32_t, bool>>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_CombatBehaviorChargingMovement

// @f4 0x140859010  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_CombatBehaviorChargingMovement_2 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140859010
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<unsigned int, bool> SearchValue;
typedef BSTTuple<float, SearchValue> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, SearchValue>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, SearchValue>&, bool&);


}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_CombatBehaviorChargingMovement_2

// @f4 0x1408590d0  shared/tesforms/world/BGSLoadedReferenceCollection.h:58
namespace ns_LoadedReferenceMap_ForEach_lambda_38c8ef60 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_38c8ef60(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_38c8ef60((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_38c8ef60

// @f4 0x140859110  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d6403082 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_d6403082ec5ce8cffc88897a6d88ebe1_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestd6403082ec5ce8cffc88897a6d88ebe1 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_d6403082ec5ce8cffc88897a6d88ebe1_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d6403082(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_d6403082<ShapeTestd6403082ec5ce8cffc88897a6d88ebe1>(ShapeTestd6403082ec5ce8cffc88897a6d88ebe1& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d6403082

// @f4 0x1408591e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d7f30910 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_d7f309108005e42297cc784045c26c59_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTestd7f309108005e42297cc784045c26c59 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_d7f309108005e42297cc784045c26c59_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d7f30910(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_d7f30910<ShapeTestd7f309108005e42297cc784045c26c59>(ShapeTestd7f309108005e42297cc784045c26c59& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d7f30910

// @f4 0x1408592b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_uchar_bool {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_BSTTuple_uchar(void* tbl);
}

struct Entry {
    uint32_t key;
    uint32_t val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_BSTTuple_uchar(this);
            } while (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};


struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // src: reasoned name
    void ScatterTable_CopyTo(DstWrap* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable::ScatterTable_CopyTo(DstWrap* aFunctor)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_uchar_bool

// @f4 0x1408593d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_38c8ef60 {
// BSTScatterTableBase_ForEachImpl_lambda_38c8ef60: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (CombatBehaviorChargingMovement_lambda_38c8ef60_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t CombatBehaviorChargingMovement_lambda_38c8ef60_operator_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_38c8ef60(const EntryVisitor& aFunctor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = aFunctor.CombatBehaviorChargingMovement_lambda_38c8ef60_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_38c8ef60

// @f4 0x1408594a0  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x1408595d0  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;

class CombatPathBuilderStandard {
public:
    static unsigned int GetClassType() {
        if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::kPreserveCase, 0);
            return CombatPathBuilderStandard_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderStandard_GetClassType_uiclassType;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> FindTargetRequest;

// src: PC_PDB_2019 0x1408595d0
template <>
unsigned int GetBuilderType<const FindTargetRequest>(const FindTargetRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderStandard::GetClassType();
    return CombatPathBuilderStandard::GetClassType();
}
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140859630  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingSearchPolicyWithdraw {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

namespace BSCRC32 {
enum ForceCaseMode { kPreserveCase };
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict text, ForceCaseMode mode, unsigned int seed);
}

extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;

class CombatPathBuilderOpen {
public:
    static unsigned int GetClassType() {
        if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
            CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
            unsigned int crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::kPreserveCase, 0);
            return CombatPathBuilderOpen_GetClassType_uiclassType = crc;
        }
        return CombatPathBuilderOpen_GetClassType_uiclassType;
    }
};

namespace CombatPathBuilderUtilities {
template <class Request> unsigned int GetBuilderType(Request* request);

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> DistractRequest;

// src: PC_PDB_2019 0x140859630
template <>
unsigned int GetBuilderType<const DistractRequest>(const DistractRequest* request) {
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(request) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderOpen::GetClassType();
    return CombatPathBuilderOpen::GetClassType();
}
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingSearchPolicyWithdraw

// @f4 0x140859690  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyCharge {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t pathBuilderId;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&pathBuilderId, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = pathBuilderId;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyCharge

// @f4 0x1408596e0  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* marker, const char* name, uint32_t flags, uint32_t color);

uint32_t CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyWithdraw()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t marker;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&marker, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = marker;
        return marker;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyWithdraw

// @f4 0x1408597b0  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCharge {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatNavmeshSearch {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCharge(CombatNavmeshSearch* policy)
{
    uint32_t id;
    if (!(CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyCharge", 0, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = id;
    }
    policy->SetTypeId(CombatPathingGoalPolicyCharge_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyCharge

// @f4 0x140859820  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyWithdraw {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. A combat pathing goal policy (virtual slot 8 takes its type id).
class CombatNavmeshSearch {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void SetTypeId(uint32_t id);  // 08 (reasoned name)
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyWithdraw(CombatNavmeshSearch* policy)
{
    uint32_t id;
    if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicyWithdraw", 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = id;
    }
    policy->SetTypeId(CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyWithdraw

// @f4 0x140859be0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextChargingMovement {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextChargingMovement()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextChargingMovement

// @f4 0x140859c00  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextChargingMovement {
struct RecordLayout
{
    const void* dispatch;
    const void* recordType;
    const void* fieldLayout;
    uint32_t payloadBytes;
};

RecordLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();

uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextChargingMovement()
{
    const uint32_t payload = BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement()->payloadBytes;
    const uint32_t alignedPayload = (payload + 3u) & ~3u;
    return alignedPayload + 0x70;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextChargingMovement

// @f4 0x140859dc0  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x54];
    Object4* m58;
    Object5* m60;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x58];
    void* m58;
};

struct Object6
{
    void* m0;
    void* m8;
};

struct Object7
{
    uint8_t pad0[0x48];
    void* m48;
};

extern "C" Object7* BSTObjectArena_Allocate_CombatBehaviorChargingMovement(void*, void*);
extern "C" unsigned char BSTBTreePolicy_GetAtImpl_CombatNavmeshSearchNode(void*, void*, void*);
extern "C" void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(void*, void*, void*);

int AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper(Object* aiKey, void* afCost, float arHelper, Object6* arpRetNode, Object2* apArg5)
{
    int value7;
    if ((BSTBTreePolicy_GetAtImpl_CombatNavmeshSearchNode(&aiKey->m50, &afCost, apArg5)) != 0)
    {
        if (arHelper >= apArg5->m0->m0)
        {
            value7 = 2;
        }
        else
        {
            Object3* value3 = apArg5->m0;
            if (value3->m58 != 0)
            {
                value3->m58->m0 = value3->m60;
            }
            if (value3->m60 != 0)
            {
                value3->m60->m58 = value3->m58;
            }
            value3->m58 = 0;
            value3->m60 = 0;
            apArg5->m0->m0 = arHelper;
            value7 = 1;
        }
    }
    else
    {
        Object7* combatBehaviorChargingMovement = BSTObjectArena_Allocate_CombatBehaviorChargingMovement(arpRetNode->m0, arpRetNode->m8);
        (&apArg5->m0)[0] = (Object3*)combatBehaviorChargingMovement;
        combatBehaviorChargingMovement->m48 = afCost;
        apArg5->m0->m0 = arHelper;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&aiKey->m50, &afCost, apArg5);
        value7 = 0;
    }
    return value7;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper

// @f4 0x140859e90  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper {
// src: PC_PDB_2019 0x140859e90

struct SearchNode;
struct NodeMap;
bool BSTBTreePolicy_GetAtImpl_CombatNavmeshSearchNode(NodeMap*,const uint64_t&,SearchNode*&);
extern "C" void* BSTObjectArena_Reserve_CombatNavmeshSearchNode(void* allocator);
bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(NodeMap*,const uint64_t&,SearchNode* const&);

union NodeCost { NodeCost() : raw(0) {}
    void* raw;
    float value;
};

struct SearchNode {
    SearchNode() : parentLink(0), mapKey(0), queueLink(0), prevLink(0), next(0) {}
    NodeCost key;               // 0x00
    uint8_t gap0[0x20];        // 0x08 .. 0x27
    void* parentLink;             // 0x28
    uint8_t gap1[0x18];        // 0x30 .. 0x47
    uint64_t mapKey;             // 0x48
    void* queueLink;             // 0x50
    SearchNode** prevLink;       // 0x58
    SearchNode* next;            // 0x60
};

struct NodeMap { unsigned char data[1]; };

struct SearchState {
    uint8_t gap[0x50];
    NodeMap list;
};

int AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper(SearchState* owner, uint64_t aiKey, float afCost, void** arHelper, SearchNode*& arpRetNode)
{
    int status;
    NodeMap* list = &owner->list;

    if (BSTBTreePolicy_GetAtImpl_CombatNavmeshSearchNode(list, aiKey, arpRetNode))
    {
        SearchNode* node = arpRetNode;
        if (afCost >= node->key.value)
            status = 2;
        else {

        if (node->prevLink)
            *node->prevLink = node->next;
        if (node->next)
            node->next->prevLink = node->prevLink;
        node->prevLink = 0;
        node->next = 0;
        arpRetNode->key.value = afCost;
        status = 1;
        }
    } else {

    arpRetNode = new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(*arHelper)) SearchNode;
    arpRetNode->mapKey = aiKey;
    arpRetNode->key.value = afCost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(list, aiKey, arpRetNode);
    status=0;
    }
    return status;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper

// @f4 0x140859f80  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_CombatNavmeshSearchNode {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                          uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// CombatNavmeshSearchNode  // src: PDB 1.10.155
struct CombatNavmeshSearchNode {
    BSNavmesh* pNavMesh;        // 0x00
    uint16_t usTriangle;   // 0x08
    uint8_t reserved0[6];  // 0x0a
    float x;               // 0x10
    float y;               // 0x14
    float z;               // 0x18
    uint8_t reserved1[4];  // 0x1c
    float fDistance;       // 0x20
    uint16_t usUserData;   // 0x24
    uint8_t ucGoalIndex;   // 0x26
    uint8_t Flags;         // 0x27
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;        // 0x00
    uint16_t usTriangle;   // 0x08
    uint8_t reserved0[6];  // 0x0a
    uint32_t iEdgeIndex;   // 0x10
    uint8_t reserved1[4];  // 0x14
};

// AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>  // src: PDB 1.10.155
struct AStarNode {
    uint8_t reserved0[8];                  // 0x00
    CombatNavmeshSearchNode NodeData;      // 0x08
    BSFastNavmeshEdgeHandle ParentLink;    // 0x30
    uint8_t reserved1[8];                  // 0x48
    AStarNode* pParentAStarNode;           // 0x50
};

// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SearchNodeArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EdgeHandleArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The by-value allocator callback stored on the stack.  // src: PDB 1.10.155
struct AllocatorFunctorStorage {
    const unsigned char* vftable;
    void* allocator;
};

// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
extern void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(SearchNodeArray* array, const CombatNavmeshSearchNode* value);
// Reverse<CombatNavmeshSearchNode,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern void Reverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator(SearchNodeArray* array);
// Reverse<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern void Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(EdgeHandleArray* array);

// AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3>::GetPathToNode<BSTArrayHeapAllocator>  // src: PDB 1.10.155
void AStarSearch_GetPathToNode_CombatNavmeshSearchNode(void* apThis, const AStarNode* apFinalNode,
                   SearchNodeArray* arReturnArray, EdgeHandleArray* arReturnLinkArray)
{
    if (apFinalNode != nullptr)
    {
        const AStarNode* node = apFinalNode;

        if (arReturnArray->allocator.data != nullptr)
            arReturnArray->base.size = 0;
        if (arReturnLinkArray->allocator.data != nullptr)
            arReturnLinkArray->base.size = 0;

        uint32_t iSize = arReturnArray->base.size;
        uint32_t iAllocSize = arReturnArray->allocator.capacity;
        const unsigned char* allocatorVtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

        if (iSize + 32 > iAllocSize)
        {
            AllocatorFunctorStorage arFunctor;
            arFunctor.vftable = allocatorVtable;
            arFunctor.allocator = arReturnArray;
            BSTArrayBase_SetAllocSize(&arReturnArray->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          iAllocSize, iSize + 32, 0x28);
        }

        uint32_t linkSize = arReturnLinkArray->base.size;
        uint32_t linkAllocSize = arReturnLinkArray->allocator.capacity;
        if (linkSize + 32 > linkAllocSize)
        {
            AllocatorFunctorStorage arFunctor;
            arFunctor.vftable = allocatorVtable;
            arFunctor.allocator = arReturnLinkArray;
            BSTArrayBase_SetAllocSize(&arReturnLinkArray->base,
                          *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                          linkAllocSize, linkSize + 32, 0x18);
        }

        AStarNode* const* parent = &node->pParentAStarNode;
        if (*parent != nullptr)
        {
            const unsigned char* baseVtable = BSTArrayBase_IAllocatorFunctor_vftable;
            do
            {
                AllocatorFunctorStorage nodeFunctor;
                nodeFunctor.vftable = allocatorVtable;
                nodeFunctor.allocator = arReturnArray;
                uint32_t index = arReturnArray->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&nodeFunctor),
                    arReturnArray->allocator.capacity, 0x28);
                nodeFunctor.vftable = baseVtable;
                if (index != 0xFFFFFFFFu)
                {
                    CombatNavmeshSearchNode* element =
                        reinterpret_cast<CombatNavmeshSearchNode*>(arReturnArray->allocator.data) + index;
                    if (element != nullptr)
                    {
                        element->pNavMesh = node->NodeData.pNavMesh;
                        element->usTriangle = node->NodeData.usTriangle;
                        element->x = node->NodeData.x;
                        element->y = node->NodeData.y;
                        element->z = node->NodeData.z;
                        element->fDistance = node->NodeData.fDistance;
                        element->usUserData = node->NodeData.usUserData;
                        element->ucGoalIndex = node->NodeData.ucGoalIndex;
                        element->Flags = node->NodeData.Flags;
                    }
                }

                AllocatorFunctorStorage linkFunctor;
                linkFunctor.vftable = allocatorVtable;
                linkFunctor.allocator = arReturnLinkArray;
                uint32_t linkIndex = arReturnLinkArray->base.AddUninitialized(
                    *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&linkFunctor),
                    arReturnLinkArray->allocator.capacity, 0x18);
                linkFunctor.vftable = baseVtable;
                if (linkIndex != 0xFFFFFFFFu)
                {
                    BSFastNavmeshEdgeHandle* link =
                        reinterpret_cast<BSFastNavmeshEdgeHandle*>(arReturnLinkArray->allocator.data) + linkIndex;
                    if (link != nullptr)
                    {
                        link->pNavMesh = node->ParentLink.pNavMesh;
                        link->usTriangle = node->ParentLink.usTriangle;
                        link->iEdgeIndex = node->ParentLink.iEdgeIndex;
                    }
                }

                node = *parent;
                parent = &node->pParentAStarNode;
            } while (*parent != nullptr);
        }

        BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(arReturnArray, &node->NodeData);
        Reverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator(arReturnArray);
        Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(arReturnLinkArray);
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_CombatNavmeshSearchNode

// @f4 0x14085a180  game/ai/combat/CombatPathBuilder.h:326
namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyCharge {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. A combat pathing search policy (virtual slot 9 takes its type id).
class CombatNavmeshSearch {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void GetGoalPolicy();
    virtual void SetTypeId(uint32_t id);  // 09 (reasoned name)
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyCharge(CombatNavmeshSearch* policy)
{
    uint32_t id;
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = id;
    }
    policy->SetTypeId(CombatPathingSearchPolicyCharge_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyCharge

// @f4 0x14085a1f0  game/ai/combat/CombatPathBuilder.h:326
namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyWithdraw {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. A combat pathing search policy (virtual slot 9 takes its type id).
class CombatNavmeshSearch {
public:
    virtual void Unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual void GetGoalPolicy();
    virtual void SetTypeId(uint32_t id);  // 09 (reasoned name)
};

// src: STRING "CombatPathingSearchPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Gives the policy the
// id of its type.
void CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyWithdraw(CombatNavmeshSearch* policy)
{
    uint32_t id;
    if (!(CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
        id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyWithdraw", 0, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = id;
    }
    policy->SetTypeId(CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyWithdraw

// @f4 0x14085a260  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_CombatNavmeshSearchNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_CombatNavmeshSearchNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_CombatNavmeshSearchNode(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (arKey <= apNode->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key == arKey) {
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight_CombatNavmeshSearchNode(apNode, last, count);
    putEntry(apNode, last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_CombatNavmeshSearchNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_CombatNavmeshSearchNode(apNode, last, 41);
      putEntry(apNode, last, accum);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), apNode->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               apNode->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_CombatNavmeshSearchNode(right, 0, apNode, 43, distance - 1);
        putEntry(right, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_CombatNavmeshSearchNode(right, index, apNode, 42 + index, 42 - index);
    }
    apNode->count = 42;
    right->count = 42;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement

// @f4 0x14085a590  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(Pool* pool, Block** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    Block* base = *arpNode;
    Result accum;
    accum.third = 0;
    int count = 0;
    Item pvhid;
    pvhid.value = arPreviousValue;
    pvhid.count = 1;
    bool found = BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(pool, base, &count, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = accum.first;
        block->word8 = accum.second;
        block->word548 = accum.third;
        *arpNode = block;
    }
    pool->total += pvhid.count;
    return found;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2

// @f4 0x14085a680  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode {
// BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_ParentSpaceNode copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(this, &current, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode

// @f4 0x14085a730  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSFastNavmeshEdgeHandle_ArrayEqualFunctor {
struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

struct Container {
    BSFastNavmeshEdgeHandle* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool IsInArray_BSFastNavmeshEdgeHandle_ArrayEqualFunctor(Container* arArray, const BSFastNavmeshEdgeHandle* arValue)
{
    uint32_t count = arArray->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            BSFastNavmeshEdgeHandle* elem = reinterpret_cast<BSFastNavmeshEdgeHandle*>(
                reinterpret_cast<uint8_t*>(arArray->data) + offset);
            if (elem->pNavMesh == arValue->pNavMesh &&
                elem->usTriangle == arValue->usTriangle &&
                elem->iEdgeIndex == arValue->iEdgeIndex) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSFastNavmeshEdgeHandle_ArrayEqualFunctor

// @f4 0x14085a7a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSFastNavmeshEdgeHandle {
struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

struct Container {
    BSFastNavmeshEdgeHandle* data;
    uint32_t unk08;
    uint32_t pad0c;
    uint32_t count;
};

extern "C" bool IsInArray_BSFastNavmeshEdgeHandle(Container* arArray, const BSFastNavmeshEdgeHandle* arValue)
{
    uint32_t count = arArray->count;
    int32_t found = -1;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (found != -1) {
                break;
            }
            BSFastNavmeshEdgeHandle* elem = reinterpret_cast<BSFastNavmeshEdgeHandle*>(
                reinterpret_cast<uint8_t*>(arArray->data) + offset);
            if (elem->pNavMesh == arValue->pNavMesh &&
                elem->usTriangle == arValue->usTriangle &&
                elem->iEdgeIndex == arValue->iEdgeIndex) {
                found = static_cast<int32_t>(i);
            }
            ++i;
            offset += 0x18;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSFastNavmeshEdgeHandle

// @f4 0x14085a810  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_CombatObjectBase_512(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x14085a8a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTTuple_uchar {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_BSTTuple_uchar(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_BSTTuple_uchar(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTTuple_uchar

// @f4 0x14085a960  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatAimController_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatAimController_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatAimController_NiPointer

// @f4 0x14085a9a0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatChargingSearchData {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();     // vtable slot 1
  volatile long m_uiRefCount;    // offset 8
};

// src: PDB 1.10.155
struct CombatChargingSearchData : NiRefObject
{
};

// src: PDB 1.10.155
struct NiPointer_CombatChargingSearchData
{
  CombatChargingSearchData* m_pObject;
};

struct BGSLoadGameBuffer;

CombatChargingSearchData* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* apLoadGameBuffer);

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load<CombatChargingSearchData>  // src: PDB 1.10.155
void CombatObjectT_Load_CombatChargingSearchData(BGSLoadGameBuffer* apLoadGameBuffer,
                   NiPointer_CombatChargingSearchData* arspCombatObject)
{
  CombatChargingSearchData* combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
  CombatChargingSearchData* m_pObject = arspCombatObject->m_pObject;

  if (m_pObject != combatObjectSaveLoadManager)
  {
    if (combatObjectSaveLoadManager != nullptr)
      _InterlockedIncrement(&combatObjectSaveLoadManager->m_uiRefCount);
    arspCombatObject->m_pObject = combatObjectSaveLoadManager;
    if (m_pObject != nullptr && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
      m_pObject->DeleteThis();
  }
}
}   // namespace ns_CombatObjectT_Load_CombatChargingSearchData

// @f4 0x14085a9e0  game/ai/combat/CombatObject.h:47
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatDisableActionController(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// @f4 0x14085aa20  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatDisableAimController {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatDisableAimController(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatDisableAimController

// @f4 0x14085aa60  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatPath {
struct LoadStream;

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long referenceCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadStream* stream);

void CombatObjectT_Load_CombatPath(LoadStream* apLoadGameBuffer, NiRefObject*& arspCombatObject)
{
    NiRefObject* replacement = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* previous = arspCombatObject;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        arspCombatObject = replacement;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            previous->DeleteThis();
    }
}
}   // namespace ns_CombatObjectT_Load_CombatPath

// @f4 0x14085aaa0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetLocation {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatTargetLocation(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatTargetLocation

// @f4 0x14085aae0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetLocationSearch {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatTargetLocationSearch(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatTargetLocationSearch

// @f4 0x14085ab20  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetLocationSearchResult_NiPointer {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatTargetLocationSearchResult_NiPointer(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatTargetLocationSearchResult_NiPointer

// @f4 0x14085ab60  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetSelectorPreferred {
CountedRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatTargetSelectorPreferred(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatTargetSelectorPreferred

// @f4 0x14085aba0  game/ai/combat/CombatObject.h:52
namespace ns_CombatObjectT_LoadPointer_CombatMovementRequest {
// An intrusive reference-counted object whose disposal is chosen by the vtable.
struct NiRefObject
{
    virtual void retain() = 0;
    virtual void dispose() = 0;

    volatile long refCount;
};

NiRefObject* CombatObjectT_LoadPointer(void* arg, NiRefObject** slot);

extern "C" long _InterlockedIncrement(volatile long* Addend);
extern "C" long _InterlockedDecrement(volatile long* Addend);

// Replaces the reference-counted pointer held in *slot, disposing the old value when its last reference goes away.
void CombatObjectT_LoadPointer_CombatMovementRequest(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
    NiRefObject* newPtr = CombatObjectT_LoadPointer(apLoadGameBuffer, arspCombatObject);
    NiRefObject* oldPtr = *arspCombatObject;
    if (oldPtr != newPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        *arspCombatObject = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->dispose();
        }
    }
}
}   // namespace ns_CombatObjectT_LoadPointer_CombatMovementRequest

// @f4 0x14085ac10  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_CombatDelegateBase {
class CombatDelegateBase {
public:
    bool operator==(const CombatPtr& other) const {
        return Object.pPointer == other.pPointer && Object.uiOffset == other.uiOffset;
    }

    CombatPtr Object;       // inferred name
    void (*pCallback)();    // inferred callback type and name
};

template<class T, class Value>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const Value& value) const { return item == value; }
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    template<class T> T* GetData() {
        return static_cast<T*>((uiCapacity >> 31) ? static_cast<void*>(&kData) : kData.pHeapBuffer);
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // stores the array elements while they fit locally
    } kData;
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData<T>(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData<T>() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData<T>() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData<T>());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData<T>())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData<T>(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }

};

// src: PC_PDB_2019 0x14085ac10
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<CombatDelegateBase, ArrayEqualFunctor<CombatDelegateBase, CombatPtr>,
    BSTSmallArrayHeapAllocator<48>, CombatPtr>(BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48> >&,
    const CombatPtr&, const ArrayEqualFunctor<CombatDelegateBase, CombatPtr>&);
}   // namespace ns_RemoveAllEqual_CombatDelegateBase

// @f4 0x14085adb0  bscore/bstarrayalg.inl:415
namespace ns_Reverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator {
struct Element
{
    uint8_t unknown000[0x28];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator(Object* arArray)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        Element result;
        for (uint32_t low = 0, high = count - 1; low < high; ++low, --high)
        {
            BSTArrayInternal_SwapElements(&arArray->elements[low], &arArray->elements[high], &result, sizeof(Element));
        }
    }
}
}   // namespace ns_Reverse_CombatNavmeshSearchNode_BSTArrayHeapAllocator

// @f4 0x14085ae10  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_CombatNavmeshSearchNode {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14085ae10
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** arFunctor)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **arFunctor = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_CombatNavmeshSearchNode

// @f4 0x14085aeb0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_CombatNavmeshSearchNode {
bool BSPathManagerUtils_QIsTaskletThread();
int64_t BSPrecisionTimer_GetTimer();

struct Unk
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(Unk* self);
bool AStarSearch_BuildPathStep_CombatNavmeshSearchNode(Unk* self);
void AStarSearch_GetPathToNode_CombatNavmeshSearchNode(Unk* self, void* item, void* arg1, void* arg2);

bool AStarSearch_Search_CombatNavmeshSearchNode(Unk* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    self->unk160 = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && BSPrecisionTimer_GetTimer() - self->unk128 > self->unk130))
            goto timeout;
    } while (!AStarSearch_BuildPathStep_CombatNavmeshSearchNode(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (abReturnBestPathIfFailed) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        AStarSearch_GetPathToNode_CombatNavmeshSearchNode(self, item, aReturnArray, aReturnLinkArray);
    return result;
}
}   // namespace ns_AStarSearch_Search_CombatNavmeshSearchNode

// @f4 0x14085af90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatDelegateBase(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatDelegateBase(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor

// @f4 0x14085b100  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement

// @f4 0x14085b410  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement {
struct PagedTree;
struct TreeKey;
struct TreeValue;
struct TreeInsertContext;

bool BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode(PagedTree*, const TreeKey*, const TreeValue*, TreeInsertContext*, bool);

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement(PagedTree* tree, const TreeKey* arKey, const TreeValue* arValue,
    TreeInsertContext* arPreviousValue)
{
    return BSTBTreePolicy_InsertEntryAtRoot_CombatNavmeshSearchNode(tree, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement

// @f4 0x14085b430  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatDelegateBase(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatDelegateBase(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmallArray_CombatBehaviorChargingMovement

// @f4 0x14085b4c0  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_2(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(void* self);
}

struct EntryOwner
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_2(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(self);
        result = BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x14085b560  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTTuple_uchar(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTTuple_uchar(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement

// @f4 0x14085b5f0  bscore/bstarrayalg.inl:336
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_BSTTuple_float_uint_bool(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_bool(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_uint_bool(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTTuple_float_uint_bool(entries, entry);
    if (index != -1)
        BSTArray_Insert_bool(entries, index, entry);
    return index;
}

// @f4 0x14085b630  game/ai/combat/CombatBehaviorStack.inl:150
namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorThread_ObjectPtr {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

extern "C" void CombatBehaviorStack_StoreData_CombatBehaviorThread_ObjectPtr(CombatBehaviorStack* self, const void* arData)
{
    uint32_t oldSize = self->uiSize;
    uint32_t newSize = oldSize + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t prev = self->uiSize;
    self->uiSize = newSize;
    uint8_t* dest = self->pBuffer + prev;
    const uint64_t* s = static_cast<const uint64_t*>(arData);
    *reinterpret_cast<uint64_t*>(dest) = s[0];
    *reinterpret_cast<uint64_t*>(dest + 8) = s[1];
}
}   // namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorThread_ObjectPtr

// @f4 0x14085b750  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_2;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_2;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement

// @f4 0x14085b810  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_4;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_2;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_4;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_2;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2

// @f4 0x14085b8d0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x14085b990  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2 {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_3;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_2;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_3;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_2;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2

// @f4 0x14085ba50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085bb10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_2;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_2;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085bbd0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085bc90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_2;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_2;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085bd50  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatChargingSearchData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatChargingSearchData;
extern char AutoRegisterCombatObject_CombatChargingSearchData_vftable;
extern unsigned int CombatChargingSearchData_GetClassType_uiclassType;
extern unsigned int CombatChargingSearchData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatChargingSearchData_ctor(Registrant* object)
{
    if ((CombatChargingSearchData_GetClassType_local_static_guard & 1) == 0) {
        CombatChargingSearchData_GetClassType_local_static_guard |= 1;
        CombatChargingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatChargingSearch");
    }
    unsigned int handle;
    unsigned int id = CombatChargingSearchData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatChargingSearchData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatChargingSearchData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatChargingSearchData_ctor

// @f4 0x14085be40  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyCharge {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_2;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_3;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_4;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_5;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_6;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyCharge(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_2;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_3;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_4;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_5;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_6;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyCharge

// @f4 0x14085bed0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyWithdraw {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_7;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_8;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_9;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_10;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_11;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_12;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyWithdraw(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_7;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_8;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_9;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_10;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_11;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_12;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyWithdraw

// @f4 0x14085bf60
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge {
struct PathFactory
{
    const void* vtable;
};

struct ChargePathFactories
{
    PathFactory path;
    PathFactory coveredPath;
    PathFactory sharedPath;
    PathFactory sharedCoveredPath;
};

extern const void* AutoRegisterCombatPathingRequestGenericPath_vftable[];
extern const void* AutoRegisterCombatPathingRequestGenericPath_vftable_2[];
extern const void* AutoRegisterCombatPathingRequestGenericPath_vftable_3[];
extern const void* AutoRegisterCombatPathingRequestGenericPath_vftable_4[];

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(PathFactory* factory);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(PathFactory* factory);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement(PathFactory* factory);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement(PathFactory* factory);

ChargePathFactories* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge(ChargePathFactories* factories)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(&factories->path);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(&factories->coveredPath);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement(&factories->sharedPath);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement(&factories->sharedCoveredPath);

    factories->path.vtable = AutoRegisterCombatPathingRequestGenericPath_vftable;
    factories->coveredPath.vtable = AutoRegisterCombatPathingRequestGenericPath_vftable_2;
    factories->sharedPath.vtable = AutoRegisterCombatPathingRequestGenericPath_vftable_3;
    factories->sharedCoveredPath.vtable = AutoRegisterCombatPathingRequestGenericPath_vftable_4;
    return factories;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyCharge

// @f4 0x14085bfe0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_5;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_6;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_7;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_8;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_5;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_6;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_7;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_8;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c060  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement

// @f4 0x14085c0b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2

// @f4 0x14085c100  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c150  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x14085c1a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c1f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c240  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c290  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c2e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyCharge;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c330  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingGoalPolicyWithdraw[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingGoalPolicyWithdraw(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingGoalPolicyWithdraw(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingGoalPolicyWithdraw;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c380  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatChargingSearchData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChargingSearchData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatChargingSearchData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatChargingSearchData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatChargingSearchData

// @f4 0x14085c3d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement

// @f4 0x14085c420  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_2

// @f4 0x14085c470  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_3

// @f4 0x14085c4c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargingMovement_4

// @f4 0x14085c510  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargingMovement {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargingMovement

// @f4 0x14085c560  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2

// @f4 0x14085c5b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c600  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMovement {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x14085c650  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyCharge;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyCharge;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14085c6a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatPathingGoalPolicyWithdraw(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatPathingGoalPolicyWithdraw(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c6f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatChargingSearchData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatChargingSearchData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatChargingSearchData

// @f4 0x14085c740  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyCharge

// @f4 0x14085c800  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw {
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyWithdraw

// @f4 0x14085c8c0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge {
extern const uint8_t AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyCharge;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyCharge;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyCharge

// @f4 0x14085c980  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw {
extern const uint8_t AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyWithdraw;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyWithdraw;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyWithdraw

// @f4 0x14085cb20  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_ctor

// @f4 0x14085cc20  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_ctor {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_ctor

// @f4 0x14085cc50  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_ctor

// @f4 0x14085cd10  bscore/BSTScatterTable.h:1679
void BSTScatterTableBase_ctor_BSTTuple_uchar(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_BSTTuple_unsigned_char_bool_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSTTuple_uchar(apThis);
	return apThis;
}

// @f4 0x14085ce40  bscore/bsthashmap.h:457
namespace ns_BSTHashMap_ctor_uchar {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor_BSTTuple_uchar(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_uchar_bool(void* detail, Context* context);

Object* BSTHashMap_ctor_uchar(Object* object, Source* aRhs)
{
    SourceDetail* detail = &aRhs->unknown008;
    BSTScatterTableBase_ctor_BSTTuple_uchar(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_uchar_bool(detail, &context);
    return object;
}
}   // namespace ns_BSTHashMap_ctor_uchar

// @f4 0x14085cec0  bscore/bsthashmap.inl:16
namespace ns_BSTHashMapBase_ctor_BSTTuple_uchar {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor_BSTTuple_uchar(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_uchar_bool(void* detail, Context* context);

Object* BSTHashMapBase_ctor_BSTTuple_uchar(Object* object, Source* aRhs)
{
    SourceDetail* detail = &aRhs->unknown008;
    BSTScatterTableBase_ctor_BSTTuple_uchar(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_uchar_bool(detail, &context);
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTTuple_uchar

// @f4 0x14085cf40  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_uchar {
void BSTScatterTableBase_ctor_BSTTuple_uchar(void* apThis);

void* BSTScatterTable_ctor_uchar(void* apThis)
{
	BSTScatterTableBase_ctor_BSTTuple_uchar(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_uchar

// @f4 0x14085cfa0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSTTuple_uchar {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_BSTTuple_uchar(HashTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_BSTTuple_uchar);
    HashEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSTTuple_uchar

// @f4 0x14085d200  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatDelegateBase_2_ctor {
// BSTSmallArray_CombatDelegateBase_2_ctor: initialises an entry: marks its handle as unset (0x80000000) and initialises
// the element count of its array.

void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct HandleEntry
{
    HandleEntry* BSTSmallArray_CombatDelegateBase_2_ctor();

    unsigned int handle;
    unsigned char pad04[0x34];
    BSTArrayBase base;
};

HandleEntry* HandleEntry::BSTSmallArray_CombatDelegateBase_2_ctor()
{
    handle = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTSmallArray_CombatDelegateBase_2_ctor

// @f4 0x14085d480  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorChargePast {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargePast();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargePast;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatNonSupportContactEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorChargePast

// @f4 0x14085d500  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorContextChargingMovement_CombatActorHitEvent {
// src: PC_PDB_2019 0x14085d500 (CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const>
// constructor, Game/AI/Combat/CombatBehaviorChargingMovement.cpp)

class CombatDelegateBase;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    template <class Behavior, class Event>
    friend class CombatBehaviorEventSink;
};

struct CombatGroup
{
    char pad00[0x68];
    CombatEventSource* pEventSource;  // 68
};

class CombatBehaviorThread
{
public:
    char pad000[0x158];
    CombatGroup* pCombatGroup;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the running combat behavior thread

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor_CombatBehaviorThread(CombatBehaviorThread* thread, void* object);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, Event&);  // 10
};

extern unsigned int CombatEventT_CombatActorHitEvent_uiEventID;  // CombatActorHitEvent's combat event ID

class CombatActorHitEvent;

template <class Behavior, class Event>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr& arPtr, const Event& arEvent);
};

// The context's own state comes first (16 bytes, fields not read here, names unknown); the event sink base sits after it.
class CombatBehaviorContextChargingMovementState
{
public:
    void* pUnknown00;       // 00
    uint64_t uiUnknown08;   // 08
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextChargingMovementState,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>
{
};

template <class Behavior, class Event>
CombatBehaviorEventSink<Behavior, Event>::CombatBehaviorEventSink()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatDelegate<Event> delegate;
    delegate.Ptr.CombatPtr_ctor_CombatBehaviorThread(thread, static_cast<Behavior*>(this));
    delegate.pFunction = &EvalBehaviorFunction;
    thread->pCombatGroup->pEventSource->Register(CombatEventT_CombatActorHitEvent_uiEventID, delegate);
}

template CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>::CombatBehaviorEventSink();
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorContextChargingMovement_CombatActorHitEvent

// @f4 0x14085d580  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatMeleeAttackEvent {
// The thread-local block pointer lives at TLS offset 0x8f0.  src: reasoned name from the
// TLS-relative access and the registry walk in the callees.
extern "C" __declspec(thread) struct ThreadState* CombatBehaviorController_pCurrentThread;

extern "C" uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

struct ThreadStateRegistry {
    char pad[0x68];
    void* handler;                       // 0x68
};

struct ThreadState {
    int32_t baseCount;                   // 0x00
    char pad[0x158 - 4];
    ThreadStateRegistry* registry;       // 0x158
};

struct CallbackContext {
    ThreadState* state;                  // 0x00
    int32_t delta;                       // 0x08
    void* callback;                      // 0x10
};

extern "C" CallbackContext* CombatPtr_ctor_CombatBehaviorThread(CallbackContext* out, ThreadState* state, intptr_t value);
extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_CombatMeleeAttackEvent();
extern "C" void CombatEventSource_Register(void* target, uint32_t id, CallbackContext* context);

// CombatBehaviorEventSink_ctor_CombatBehaviorContextChargingMovement: registers a callback context for the supplied argument.
void* CombatBehaviorEventSink_ctor_CombatBehaviorContextChargingMovement(char* arg)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CallbackContext delegate;
    char* adjusted = arg ? (arg - 0x11) : nullptr;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, state, (intptr_t)adjusted);
    delegate.callback = (void*)&CombatBehaviorEventSink_EvalBehaviorFunction_CombatMeleeAttackEvent;
    CombatEventSource_Register(state->registry->handler, CombatEventT_CombatMeleeAttackEvent_uiEventID, &delegate);
    return arg;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatMeleeAttackEvent

// @f4 0x14085d600  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject {
struct WorkQueue;
struct WorkContext;
struct WorkGroup
{
    uint8_t groupState[0x68];
    WorkQueue* queue;
};
struct WorkContext
{
    uint32_t firstIndex;
    uint8_t schedulerState[0x154];
    WorkGroup* group;
};
struct WorkRange
{
    WorkContext* context;
    uint32_t index;
};

typedef void (*WorkCallback)(WorkRange* range);
struct WorkRequest
{
    WorkRange range;
    WorkCallback callback;
};

extern __declspec(thread) WorkContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;
WorkRange* CombatPtr_ctor_CombatBehaviorThread(WorkRange* range, WorkContext* context, uintptr_t index);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorFlipDynamicObject(WorkRange* range);
void CombatEventSource_Register(WorkQueue* queue, uint32_t category, WorkRequest* request);

uintptr_t CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject(uintptr_t handle)
{
    WorkContext* context = CombatBehaviorController_pCurrentThread;
    WorkRequest delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate.range, context, handle ? handle - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorFlipDynamicObject;
    CombatEventSource_Register(context->group->queue, CombatEventT_CombatNonSupportContactEvent_uiEventID, &delegate);
    return handle;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorFlipDynamicObject

// @f4 0x14085d680  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSideswipe();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSideswipe;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatNonSupportContactEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe

// @f4 0x14085d700  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSprintAway();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSprintAway;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatNonSupportContactEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway

// @f4 0x14085d780  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatNonSupportContactEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw

// @f4 0x14085db40  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc;

struct CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc_Struct
{
    uint64_t unk00[5];
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

extern "C" CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc_Struct* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc(CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc_Struct* self, uint64_t* arCondition, uint8_t abFail)
{
    CombatBehaviorTreeNode_ctor(self);
    self->unk00[0] = (uint64_t)&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc;
    self->unk28 = arCondition[0];
    self->unk30 = arCondition[1];
    self->unk38 = abFail;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc

// @f4 0x14085db90  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_float_CombatBehaviorMemberFunc1 {
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 4 words copied into the object.
struct CopiedWords4 {
    void* words[4];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    void* copied3;  // 40
    bool flag;  // 48
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBehaviorContextChargingMovement@@P81@EBAM_N@Z_N@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 4 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords4* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
    object->copied0 = arCondition->words[0];
    object->copied1 = arCondition->words[1];
    object->copied2 = arCondition->words[2];
    object->copied3 = arCondition->words[3];
    object->flag = abFail;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_float_CombatBehaviorMemberFunc1

// @f4 0x14085dbf0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorChargingMovement {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node). The context class has two bases, which gives
// its member-function pointers their 16-byte form.
class ContextBaseA
{
public:
    void* a;
};

class ContextBaseB
{
public:
    void* b;
};

class CombatBehaviorContextChargingMovement : public ContextBaseA, public ContextBaseB
{
};

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, float (CombatBehaviorContextChargingMovement::*)()> > > >
    ChargingExpression;

template <>
CombatBehaviorTreeConditionalNode<ChargingExpression>::CombatBehaviorTreeConditionalNode(const ChargingExpression& expression, bool negate)
    : expression(expression), negate(negate)
{
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorChargingMovement

// @f4 0x14085dc50  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorChargingMovement_2 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;

struct CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement_Src
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

extern "C" CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement_Struct* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement(CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement_Struct* self, CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_CombatBehaviorContextChargingMovement_Src* arCondition, uint8_t abFail)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float;
    self->unk28 = arCondition->unk00;
    self->unk30 = arCondition->unk08;
    self->unk38 = arCondition->unk10;
    self->unk40 = abFail;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorChargingMovement_2

// @f4 0x14085dcb0
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextChargingMovement {
extern char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextChargingMovement;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextChargingMovement(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextChargingMovement;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextChargingMovement

// @f4 0x14085dce0  game/ai/combat/CombatBehaviorTreeNode.h:209
namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_float {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeExecuteFunction_vftable_float;

struct CombatBehaviorTreeNodeExecuteFunction_ctor_float_Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct CombatBehaviorTreeNodeExecuteFunction_ctor_float_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" CombatBehaviorTreeNodeExecuteFunction_ctor_float_Struct* CombatBehaviorTreeNodeExecuteFunction_ctor_float(CombatBehaviorTreeNodeExecuteFunction_ctor_float_Struct* self, CombatBehaviorTreeNodeExecuteFunction_ctor_float_Source* arFunc)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeExecuteFunction_vftable_float;
    self->unk28 = arFunc->unk00;
    self->unk30 = arFunc->unk08;
    self->unk38 = arFunc->unk10;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_float

// @f4 0x14085dd30  game/ai/combat/CombatBehaviorTreeNode.h:209
namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorMemberFunc {
// Giant template vtable via the DAT address form (claim 155/161 rule).
extern char CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorMemberFunc;

extern void CombatBehaviorTreeNode_ctor(void*, void*);

// Param2: two copied qwords at +0x00/+0x08.
struct P2_178 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
};

// Stand-in (Q5 flagged until include/ has the class).
struct Cls {
    void* vtbl;             // +0x00
    char pad1[0x20];        // Q4 debt (0x08-0x27)
    uint64_t f28;           // +0x28
    uint64_t f30;           // +0x30

    Cls* CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorMemberFunc(P2_178* p2);
};

Cls* Cls::CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorMemberFunc(P2_178* arFunc)
{
    CombatBehaviorTreeNode_ctor(this, arFunc);
    vtbl = &CombatBehaviorTreeNodeExecuteFunction_vftable_CombatBehaviorMemberFunc;
    f28 = arFunc->a;
    f30 = arFunc->b;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_ctor_CombatBehaviorMemberFunc

// @f4 0x14085dd70  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorDynamicSelector {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorDynamicSelector[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float(CombatBehaviorTreeNodeObject1_CombatBehaviorDynamicSelector_ConditionalChildSelector_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorDynamicSelector;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorDynamicSelector

// @f4 0x14085ddb0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_vftable[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_ctor(Object* apThis, Arg1* arData1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_vftable;
	apThis->u28 = (unsigned char)arData1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorChargePast_bool_ctor

// @f4 0x14085ddf0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float(CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_ctor

// @f4 0x14085de30  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardFlag {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardFlag;

struct CombatBehaviorTreeNodeObject2 {
    void* vtable;
    uint64_t unk08[4];
    void* unk28;
    uint8_t unk30;
};

extern "C" CombatBehaviorTreeNodeObject2* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardFlag(CombatBehaviorTreeNodeObject2* self, void** arData1, uint8_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSetBlackboardFlag;
    self->unk28 = *arData1;
    self->unk30 = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSetBlackboardFlag

// @f4 0x14085de80  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorWithdraw {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorWithdraw;

struct CombatBehaviorTreeNodeObject2 {
    void* vtable;
    uint64_t unk08[4];
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" CombatBehaviorTreeNodeObject2* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorWithdraw(CombatBehaviorTreeNodeObject2* self, uint32_t* arData1, uint32_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorWithdraw;
    self->unk28 = *arData1;
    self->unk2c = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorWithdraw

// @f4 0x14085ded0  game/ai/combat/CombatBehaviorTreeNode.h:135
namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAnimate {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAnimate[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAnimate(Object* apThis, Arg1* arData1, Arg2* arData2, Arg3* arData3)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAnimate;
	apThis->u28 = arData1->u0;
	apThis->u2c = arData2->u0;
	apThis->u30 = (unsigned char)arData3->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAnimate

// @f4 0x14085df30  game/ai/combat/CombatBehaviorTreeNode.h:135
namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorWithdraw {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int u28;
	unsigned int u2c;
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorWithdraw[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorWithdraw(Object* apThis, Arg1* arData1, Arg2* arData2, Arg3* arData3)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorWithdraw;
	apThis->u28 = arData1->u0;
	apThis->u2c = arData2->u0;
	apThis->u30 = (unsigned char)arData3->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorWithdraw

// @f4 0x14085df90
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorChildSelector_RandomChanceChildSelector;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorChildSelector_RandomChanceChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14085dfc0
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_NextChildSelector {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_NextChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14085dff0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_ctor

// @f4 0x14085e020
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_ctor

// @f4 0x14085e050
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_ctor

// @f4 0x14085e080
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_ctor {
struct ChargePastBehaviorNode
{
    const void* vtable;
};

extern const void* CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_vftable;
ChargePastBehaviorNode* CombatBehaviorTreeNode_ctor(ChargePastBehaviorNode* node);

ChargePastBehaviorNode* CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_ctor(ChargePastBehaviorNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_vftable;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChargePast_ctor

// @f4 0x14085e0b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorCircle_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorCircle_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorCircle_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_ctor

// @f4 0x14085e0e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorFallback_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorFallback_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorFallback_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_ctor

// @f4 0x14085e110
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlipDynamicObject_ctor

// @f4 0x14085e140
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_ctor

// @f4 0x14085e170
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_ctor

// @f4 0x14085e1a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorReposition_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorReposition_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorReposition_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_ctor

// @f4 0x14085e1d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorSequence_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_ctor

// @f4 0x14085e200
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSideswipe_ctor

// @f4 0x14085e230
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSprintAway_ctor

// @f4 0x14085e260
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorSurround_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorSurround_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorSurround_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_ctor

// @f4 0x14085e290
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_ctor

// @f4 0x14085e2c0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChildSelector_RandomChanceChildSelector;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChildSelector_RandomChanceChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14085e2f0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicSelector {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorDynamicSelector;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorDynamicSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicSelector

// @f4 0x14085e320
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_NextChildSelector {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFallbackSelector_NextChildSelector;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_NextChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14085e350
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_ctor

// @f4 0x14085e380
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_ctor

// @f4 0x14085e3b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_ctor

// @f4 0x14085e3e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_ctor

// @f4 0x14085e410
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_ctor {
struct ChargePastNode
{
    const void* dispatch;
};

extern const void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_vftable[];
void CombatBehaviorTreeNode_ctor(ChargePastNode* node);

ChargePastNode* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_ctor(ChargePastNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_vftable;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_ctor

// @f4 0x14085e440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_ctor

// @f4 0x14085e470
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_ctor

// @f4 0x14085e4a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_ctor

// @f4 0x14085e4d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_ctor

// @f4 0x14085e500
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_ctor

// @f4 0x14085e530
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_ctor {
extern const unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_vftable[];

extern "C" void CombatBehaviorTreeNode_ctor(void* self);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat> constructor // src: PDB 1.10.155
void** CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_ctor(void** self) {
    CombatBehaviorTreeNode_ctor(self);
    *self = (void*)CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_ctor

// @f4 0x14085e560
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_ctor

// @f4 0x14085e590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_ctor

// @f4 0x14085e5c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_ctor

// @f4 0x14085e5f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_ctor

// @f4 0x14085e620
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_ctor

// @f4 0x14085e650
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_ctor

// @f4 0x14085e680
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_ctor

// @f4 0x14085e6b0  game/ai/combat/CombatBehaviorTreeNode.h:268
namespace ns_CombatBehaviorTreeValueNode_unsigned_int_ctor {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeValueNode_unsigned_int_vftable;

struct CombatBehaviorTreeValueNode {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" CombatBehaviorTreeValueNode* CombatBehaviorTreeValueNode_unsigned_int_ctor(CombatBehaviorTreeValueNode* self, void* apNode)
{
    CombatBehaviorTreeNode_ctor(self);
    self->unk28 = apNode;
    self->vtable = &CombatBehaviorTreeValueNode_unsigned_int_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeValueNode_unsigned_int_ctor

// @f4 0x14085e6f0  game/ai/combat/CombatBehaviorTreeNode.h:268
namespace ns_CombatBehaviorTreeValueNode_float_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern void* CombatBehaviorTreeValueNode_float_vftable[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNode_float_ctor(Object* apThis, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNode_float_vftable;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNode_float_ctor

// @f4 0x14085e730  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_unsigned_int_int_ctor(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
	apThis->u30 = arValue->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_ctor

// @f4 0x14085e780  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorMemberFunc1(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement;
	apThis->u30 = arValue->u0;
	apThis->u38 = arValue->u8;
	apThis->u40 = arValue->u10;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorMemberFunc1_CombatBehaviorContextChargingMovement

// @f4 0x14085e7e0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextChargingMovement_bool {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextChargingMovement_bool[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P81@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextChargingMovement_bool;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextChargingMovement_bool

// @f4 0x14085e830  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorMemberFunc {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextChargingMovement@@P8CombatBehaviorContextCloseMovement@@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_uint_CombatBehaviorMemberFunc

// @f4 0x14085e880  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_float_CombatBehaviorFunc1 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorFunc1[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_float_CombatBehaviorFunc1;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_float_CombatBehaviorFunc1

// @f4 0x14085e8d0  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatActorHitEvent_ctor {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void CombatPtr_ctor_CombatBehaviorThread(Object* object, uint64_t context, uint64_t source);

Object* CombatDelegate_void_cdecl_CombatActorHitEvent_ctor(Object* object, uint64_t apThread, uint64_t apObject, uint64_t apFunction)
{
    CombatPtr_ctor_CombatBehaviorThread(object, apThread, apObject);
    object->unknown010 = apFunction;
    return object;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatActorHitEvent_ctor

// @f4 0x14085e900  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatMeleeAttackEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatMeleeAttackEvent_ctor(TargetObject* self, void* apThread, void* apObject, void* apFunction) {
    void* arg_r9 = apFunction;

    CombatPtr_ctor_CombatBehaviorThread(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatMeleeAttackEvent_ctor

// @f4 0x14085e930  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatNonSupportContactEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatNonSupportContactEvent_ctor(TargetObject* self, void* apThread, void* apObject, void* apFunction) {
    void* arg_r9 = apFunction;

    CombatPtr_ctor_CombatBehaviorThread(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatNonSupportContactEvent_ctor

// @f4 0x14085e980  game/ai/combat/CombatDefs.h:162
namespace ns_CombatHandlePtr_Actor_ctor_CombatHandlePtrProxy {
struct Source
{
    void* first;        // 0x00
    uint32_t count;     // 0x08
};

struct Result
{
    void* a;            // 0x00
    void* b;            // 0x08
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* count, Result* result) throw();

Result* CombatHandlePtr_Actor_ctor_CombatHandlePtrProxy(Result* result, Source* arProxy)
{
    result->a = 0;
    if (arProxy->count != 0) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&arProxy->count, result);
        result->b = result->a;
    } else {
        result->b = arProxy->first;
    }
    return result;
}
}   // namespace ns_CombatHandlePtr_Actor_ctor_CombatHandlePtrProxy

// @f4 0x14085e9d0  game/ai/combat/CombatDefs.h:161
namespace ns_CombatHandlePtr_Actor_ctor_BSPointerHandle {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned __int64, Object*);

Object* CombatHandlePtr_Actor_ctor_BSPointerHandle(Object* apThis, unsigned __int64 ahObject)
{
	apThis->u0 = 0;
	BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahObject, apThis);
	apThis->u8 = apThis->u0;
	return apThis;
}
}   // namespace ns_CombatHandlePtr_Actor_ctor_BSPointerHandle

// @f4 0x14085ea20  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
class CombatPathBuilder;
class CombatPathingRequest;
class CombatNavmeshSearch;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class CombatPathingRequest {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool v8(CombatNavmeshSearch* apSearch);

    void SetSpeed(float afSpeed) {
        speed = afSpeed;
    }

    uint64_t unk08[15];
    uint16_t unk80;
    uint8_t unk82;
    uint8_t flags;
    uint32_t unk84;
    uint64_t unk88;
    float speed;
};

class CombatPath {
public:
    enum SPEED {
        SPEED_CHARGE = 5
    };
    static float GetNormalizedSpeed(SPEED aeSpeed);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void v0();

    uint64_t unk08[45];
    CombatPathingRequest* request;
    uint64_t unk178[10];
    int32_t state;
    uint32_t unk1CC;
};

extern char BSTScatterTableKernel_deadbeef_BSTTuple_uchar;

class CombatPathingGoalPolicyFindTargetLocation {
public:
    void Setup(CombatNavmeshSearch* apSearch);
};

class CombatTargetLocationSearch;
class CombatChargingSearchData;
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    CombatPathingGoalPolicyCharge() : search(0), unk28(0), unk30(0) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        CombatPathingGoalPolicyFindTargetLocation::Setup(apSearch);
        search->request->flags &= 0xf3;
        CombatPathingRequest* pRequest = search->request;
        pRequest->SetSpeed(CombatPath::GetNormalizedSpeed(CombatPath::SPEED_CHARGE));
    }

    CombatNavmeshSearch* search;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    CombatTargetLocationSearch* unk28;
    CombatChargingSearchData* unk30;
};

class CombatPathingSearchPolicyCharge {
public:
    CombatPathingSearchPolicyCharge() : search(0), unk08(0), flags(0x10000), flagByte(0), unk18(0), unk20(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* search;
    CombatPathingRequest* unk08;
    int32_t flags;
    uint8_t flagByte;
    CombatTargetLocationSearch* unk18;
    CombatChargingSearchData* unk20;
};

struct TunnelScatterTable {
    TunnelScatterTable() : size(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_BSTTuple_uchar), entries(0) {}

    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    char* sentinel;
    uint64_t allocator;
    void* entries;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    CombatPathingSearchPolicyTunnel() : tunnelCost(0.0f), hasTunnel(false) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        BasePolicy::Setup(apSearch);
        const CombatPathingRequest* pRequest = this->search->request;
        tunnelCost = CombatTunnelPathController::CalculateTunnelCost(*pRequest);
        hasTunnel = false;
    }

    uint64_t unk28;
    TunnelScatterTable tunnelTable;
    float tunnelCost;
    bool hasTunnel;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void v0();
};

// src: PC_PDB_2019 0x14085ea20
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!request->v8(this)) {
        state = 2;
    }
    CombatPathingGoalPolicyCharge::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>::Setup(this);
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x14085ec00  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
struct Object;
struct Object2;
struct CombatPathingRequest;
struct CombatPathBuilder;
struct BSPathingSolution;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x160];
    CombatPathBuilder* m168;
    CombatPathingRequest* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    Object* m1d0;
    int m1d8;
    int m1dc;
    int m1e0;
    int m1e4;
    int m1e8;
    int m1ec;
    uint8_t pad1f0[0x8];
    unsigned char m1f8;
};

struct Object2
{
    Object6* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    int m18;
    uint8_t pad1c[0x4];
    float m20;
    unsigned char m24;
};

struct CombatPathingRequest
{
    virtual void vf0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual unsigned char SetupSearch(void*);
    uint8_t pad8[0x8];
    int Start_Location_Location_x;
    int Start_Location_Location_y;
    int Start_Location_Location_z;
    uint8_t pad1c[0x3c];
    int Goal_Location_Location_x;
    int Goal_Location_Location_y;
    int Goal_Location_Location_z;
};

struct CombatPathBuilder
{
    uint8_t pad0[0x10];
    BSPathingSolution* spSolution;
};

struct BSPathingSolution
{
    char pad0[0xad];
    unsigned char bRequestGoalUnused;
};

struct Object6
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyWithdraw[];
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void*);
extern "C" void CombatNavmeshSearch_ctor(void*);
extern "C" void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Object2*, Object*);

void* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(Object* apBuilder)
{
    CombatNavmeshSearch_ctor(apBuilder);
    Object2* tunnel = (Object2*)&apBuilder->m1f8;
    (&apBuilder->m1d0)[0] = 0;
    (&tunnel->m0)[0] = 0;
    (&tunnel->m8)[0] = 0;
    (&tunnel->m14)[0] = 0;
    (&tunnel->m18)[0] = 0;
    (&tunnel->m20)[0] = 0.0f;
    (&tunnel->m24)[0] = 0;
    tunnel->m10 = 0x10000;
    CombatPathingRequest* request = apBuilder->m170;
    apBuilder->m0 = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyWithdraw;
    if (!request->SetupSearch((apBuilder)))
    {
        apBuilder->m1c8 = 2;
    }
    apBuilder->m1d0 = apBuilder;
    CombatPathingRequest* request2 = apBuilder->m1d0->m170;
    Object* self2 = apBuilder;
    apBuilder->m1d8 = request2->Start_Location_Location_x;
    apBuilder->m1dc = request2->Start_Location_Location_y;
    apBuilder->m1e0 = request2->Start_Location_Location_z;
    apBuilder->m1e4 = request2->Goal_Location_Location_x;
    apBuilder->m1e8 = request2->Goal_Location_Location_y;
    apBuilder->m1ec = request2->Goal_Location_Location_z;
    apBuilder->m168->spSolution->bRequestGoalUnused = 1;
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(tunnel, self2);
    auto t1 = tunnel->m0->m170;
    float tunnelCost = CombatTunnelPathController_CalculateTunnelCost(t1);
    Object* result;
    result = apBuilder;
    (&tunnel->m24)[0] = 0;
    (&tunnel->m20)[0] = tunnelCost;
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14085edc0  game/ai/combat/CombatTunnelPath.inl:96
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCharge;

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyCharge(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCharge;
    return object;
}

// @f4 0x14085edf0  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyWithdraw {
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyWithdraw;

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyWithdraw(VtableObject* object)
{
    CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(object);
    object->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyWithdraw;
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyWithdraw

// @f4 0x14085ee50  game/ai/combat/CombatPathBuilder.h:175
extern char CombatPathBuilderT_vftable_CombatPathingGoalPolicyWithdraw;

void CombatPathBuilderOpen_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyWithdraw(VtableObject* object)
{
    CombatPathBuilderOpen_ctor(object);
    object->vtable = &CombatPathBuilderT_vftable_CombatPathingGoalPolicyWithdraw;
    return object;
}

// @f4 0x14085ee80  game/ai/combat/CombatPathBuilder.h:175
extern char CombatPathBuilderT_vftable_CombatPathingGoalPolicyCharge;

void CombatPathBuilderStandard_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatPathBuilderT_ctor_CombatPathingGoalPolicyCharge(VtableObject* object)
{
    CombatPathBuilderStandard_ctor(object);
    object->vtable = &CombatPathBuilderT_vftable_CombatPathingGoalPolicyCharge;
    return object;
}

// @f4 0x14085ef10
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement {
uint64_t CombatPathingSearchPolicyCharge_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(uint64_t self, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value61;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value151 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value151)->value);
    }
    const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value271;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value351;
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg2 + 0x18);
    *reinterpret_cast<uint16_t*>(self + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(value431));
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value511;
    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value571;
    const uint32_t value631 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(self + 0x28) = value631;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    *reinterpret_cast<uint64_t*>(self + 0x30) = value691;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    if (!(value771 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value771)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x30) = value771;
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    *reinterpret_cast<uint64_t*>(self + 0x38) = value941;
    const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    if (!(value1021 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1021)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x38) = value1021;
    CombatPathingSearchPolicyCharge_ctor((self + 0x40), (arg2 + 0x40));
    return self;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement

// @f4 0x14085efa0  game/ai/combat/CombatPath.h:476
namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement_2 {
struct RefCounted {
    virtual void Destroy(int flags);
    long refs;
};

struct Record {
    uint64_t reserved;
    uint64_t first;
    uint64_t second;
    uint16_t small;
    char pad0[6];
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad1[4];
    RefCounted* ownerA;
    RefCounted* ownerB;
    char tail[8];
};

struct CombatPathingGoalPolicyCharge {
    uint64_t first;
    uint64_t second;
    uint16_t small;
    char pad0[6];
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad1[4];
    RefCounted* ownerA;
    RefCounted* ownerB;
};

void CombatPathingSearchPolicyCharge_ctor(void* tail, void* extra);

Record* CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement_2(Record* dst, const CombatPathingGoalPolicyCharge* arGoalPolicy, void* arSearchPolicy)
{
    dst->reserved = 0;
    dst->first = arGoalPolicy->first;
    dst->second = arGoalPolicy->second;
    dst->small = arGoalPolicy->small;
    dst->a = arGoalPolicy->a;
    dst->b = arGoalPolicy->b;
    dst->c = arGoalPolicy->c;
    dst->ownerA = arGoalPolicy->ownerA;
    RefCounted* a = arGoalPolicy->ownerA;
    if (a) {
        _InterlockedIncrement(&a->refs);
    }
    dst->ownerA = a;
    dst->ownerB = arGoalPolicy->ownerB;
    RefCounted* b = arGoalPolicy->ownerB;
    if (b) {
        _InterlockedIncrement(&b->refs);
    }
    dst->ownerB = b;
    CombatPathingSearchPolicyCharge_ctor(dst->tail, arSearchPolicy);
    return dst;
}
}   // namespace ns_CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement_2

// @f4 0x14085f170  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement {
extern "C" {
    extern void* CombatPathDestinationRef_vftable[];
    extern void* CombatPathDestinationActor_vftable[];
    extern void* CombatPathT_vftable_7[];
    extern void* CombatPathT_vftable_8[];
    void __fastcall CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* p, void* a2);
}

struct Pair {
    uint32_t x;
    uint32_t y;
};

struct SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct SrcBase {
    void* vtbl;
    SrcSub inner;
    uint32_t f;
    Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct Tail {
    uint8_t data[0x10];
    Tail(void* a2) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, a2); }
};

struct Base {
    void* vtbl;
    uint8_t baseData[0xc8];
    Ifc ifc;
    Base(void* a1, void* a4) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(this, a1, a4); }
};

struct Obj : public Base {
    Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    Obj(void* a1, void* a2, const SrcBase* a3, void* a4);
};

Obj::Obj(void* apActor, void* arRequest, const SrcBase* arDestination, void* aParameters)
    : Base(apActor, aParameters)
    , tail(arRequest)
{
    const SrcSub* src = arDestination ? &arDestination->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = CombatPathDestinationRef_vftable;
    ifc.f = arDestination->f;
    ifc.g = arDestination->g;
    ifc.vtbl = CombatPathDestinationActor_vftable;
    ifc.h = arDestination->h;
    vtbl = CombatPathT_vftable_7;
    ifc.vtbl = CombatPathT_vftable_8;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement

// @f4 0x14085f240  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_2 {

extern NiPoint3 NiPoint3_ZERO;
extern const float CombatPath_DEFAULT_RADIUS;
struct PathRequestTable;
extern PathRequestTable BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
extern const void* CombatPathT_vftable_7[];
extern const void* CombatPathT_vftable_8[];

struct CombatPathDestinationPart
{
    const void* const* vtable;
    float pointX;
    float pointY;
    float pointZ;
    uint32_t unk14;
    uint64_t unk18;
    float unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2C;
    float unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;

    void Init()
    {
        pointX = NiPoint3_ZERO.x;
        pointY = NiPoint3_ZERO.y;
        pointZ = NiPoint3_ZERO.z;
        unk18 = 0;
        float* slot = &unk20;
        *slot = CombatPath_DEFAULT_RADIUS;
        unk28 = 0;
        unk2C = -FLT_MAX;
        unk30 = -FLT_MAX;
        unk38 = 0;
    }
};

struct CombatPathRequestPart
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint8_t unk54;
    uint8_t unk55;
    uint16_t unk56;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7C;
    PathRequestTable* unk80;
    uint64_t unk88;
    uint64_t unk90;

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        unk30 = 0;
        unk38 = 0;
        unk40 = 0;
        unk48 = 0;
        uint32_t* flags = &unk50;
        *flags = 0x10000;
        unk54 = 0;
        unk58 = 0;
        unk60 = 0;
        unk74 = 0;
        unk78 = 0;
        unk7C = 0;
        unk90 = 0;
        unk80 = &BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
    }
};

// Charge path: shared covered path at 0, actor destination at +0xD0, generic charge request at +0x110.  src: RTTI
struct CombatChargePath
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint32_t unkB8;
    uint32_t unkBC;
    float unkC0;
    float unkC4;
    uint64_t unkC8;
    CombatPathDestinationPart destination;
    CombatPathRequestPart request;

    CombatChargePath* CombatPathT_ctor_CombatBehaviorChargingMovement_2();
};

void CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatChargePath* path);

CombatChargePath* CombatChargePath::CombatPathT_ctor_CombatBehaviorChargingMovement_2()
{
    CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(this);
    request.Init();
    destination.Init();
    vtable = CombatPathT_vftable_7;
    destination.vtable = CombatPathT_vftable_8;
    return this;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_2

// @f4 0x14085f350  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_3 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatNavmeshSearch;
class CombatPathingSearchPolicyWithdraw {
public:
    CombatNavmeshSearch* a;
    CombatPathingRequest* b;
    void* c;
    void* d;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_3

// @f4 0x14085f450  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_4 {
template<class T> class CombatSharedPathT { public: CombatSharedPathT(); char pad[0xd0]; };
extern "C" float NiPoint3_ZERO; extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z; extern "C" float CombatPath_DEFAULT_RADIUS;
extern "C" char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];
template<class A,class R,class D> class CombatPathT {
public:
  CombatPathT();
  A base;
  long long f_d0; long long f_d8; char p1[0x20];
  long long f_100; long long f_108; unsigned int f_110; unsigned char f_114; unsigned int f_118; char p2[4];
  float f_120; float f_124; float f_128; long long f_130; float f_138;
};
template<> CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>,CombatPathDestinationLocation>::CombatPathT()
{
  f_d0=0; f_d8=0; f_100=0; f_108=0; f_114=0; f_118=0;
  f_110=0x10000;
  f_120=NiPoint3_ZERO; f_124=NiPoint3_ZERO_y; f_128=NiPoint3_ZERO_z; f_130=0;
  float* p138 = &f_138;
  *p138 = CombatPath_DEFAULT_RADIUS;
  *(void**)this = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_4

// @f4 0x14085f4f0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_5 {
extern "C" {
    extern void* CombatPathDestinationRef_vftable[];
    extern void* CombatPathDestinationActor_vftable[];
    extern void* CombatPathT_vftable_5[];
    extern void* CombatPathT_vftable_6[];
    void __fastcall CombatSharedPathT_CombatPath_ctor_Actor(void* p, void* a1, void* a4);
    void __fastcall CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* p, void* a2);
}

struct Pair {
    uint32_t x;
    uint32_t y;
};

struct SrcSub {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad0c;
    uint64_t d;
    uint32_t e;
};

struct SrcBase {
    void* vtbl;
    SrcSub inner;
    uint32_t f;
    Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct Ifc {
    void* vtbl;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t pad14;
    uint64_t d;
    uint32_t e;
    uint32_t pad24;
    uint32_t f;
    Pair g;
    uint32_t pad34;
    uint32_t h;
};

struct Tail {
    uint8_t data[0x10];
    Tail(void* a2) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, a2); }
};

struct Base {
    void* vtbl;
    uint8_t baseData[0x90];
    Ifc ifc;
    Base(void* a1, void* a4) { CombatSharedPathT_CombatPath_ctor_Actor(this, a1, a4); }
};

struct Obj : public Base {
    Tail tail;

    // Initializes base state, member tail, interface fields, and derived vtables.
    // src: reasoned name
    Obj(void* a1, void* a2, const SrcBase* a3, void* a4);
};

Obj::Obj(void* apActor, void* arRequest, const SrcBase* arDestination, void* aParameters)
    : Base(apActor, aParameters)
    , tail(arRequest)
{
    const SrcSub* src = arDestination ? &arDestination->inner : 0;
    ifc.a = src->a;
    ifc.b = src->b;
    ifc.c = src->c;
    ifc.d = src->d;
    ifc.e = src->e;
    ifc.vtbl = CombatPathDestinationRef_vftable;
    ifc.f = arDestination->f;
    ifc.g = arDestination->g;
    ifc.vtbl = CombatPathDestinationActor_vftable;
    ifc.h = arDestination->h;
    vtbl = CombatPathT_vftable_5;
    ifc.vtbl = CombatPathT_vftable_6;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_5

// @f4 0x14085f5c0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_6 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatCoveredPath : public CombatPath {
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    char padCovered[0x38];
};

template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathingRequest;
class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : spRequest_pPtr(0) {}
    CombatPathingRequest* spRequest_pPtr;
};

extern "C" char BSTScatterTableKernel_deadbeef_BSTTuple_uchar[];
class CombatNavmeshSearch;
class BSNavmesh;
class CombatPathingGoalPolicyCharge {
public:
    CombatPathingGoalPolicyCharge() : pSearch(0), Goal_pNavMesh(0), Goal_Location_y(0), Goal_Location_z(0), m24(0), spTargetLocationSearch_m_pObject(BSTScatterTableKernel_deadbeef_BSTTuple_uchar), m38(0) {}
    CombatNavmeshSearch* pSearch;
    BSNavmesh* Goal_pNavMesh;
    char pad10[0xc];
    uint32_t Goal_Location_y;
    uint32_t Goal_Location_z;
    uint32_t m24;
    const char* spTargetLocationSearch_m_pObject;
    char pad30[8];
    void* m38;
};
class CombatPathingSearchPolicyCharge {};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : spRequest_pPtr(0), unk08(0), unk30(0), unk38(0), unk40(0), unk48(0) {}
    void* spRequest_pPtr;
    void* unk08;
    char pad10[0x20];
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    struct Flags_ { uint32_t v; bool b; Flags_() : v(0x10000), b(false) {} } flags;
    Goal goal;
    Search search;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
    CombatPathDestinationRef() : hRef_iBits(0) {}
    virtual ~CombatPathDestinationRef();
    int hRef_iBits;
    Range2_b range6c;
};

class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    CombatPathDestinationActor() : fHeight(0) {}
    virtual ~CombatPathDestinationActor();
    int fHeight;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14085f5c0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_6

// @f4 0x14085f6d0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_7 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatNavmeshSearch;
class CombatPathingRequest;
class CombatPathingSearchPolicyWithdraw {
public:
    CombatNavmeshSearch* a;
    CombatPathingRequest* b;
    void* c;
    void* d;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_7

// @f4 0x14085f7d0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_8 {
extern "C" long NiRefObject_ms_uiObjects;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" float CombatPath_DEFAULT_RADIUS;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};


template <class T>
class CombatSharedPathT : public T {
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    char padShared[0x58];
};

class CombatPathingRequest;
class CombatPathRequestStandard {
public:
    CombatPathRequestStandard() : spRequest_pPtr(0) {}
    CombatPathingRequest* spRequest_pPtr;
};

class CombatPathingGoalPolicyWithdraw {
public:
    char pad0[0x20];
};
class CombatPathingSearchPolicyWithdraw {
public:
    CombatPathingSearchPolicyWithdraw() : m0(0) {}
    uint32_t m0;
};
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathRequestGeneric() : spRequest_pPtr(0), unk08(0), unkA(0), unkB(0) { flags.v = 0x10000; }
    void* spRequest_pPtr;
    void* unk08;
    Goal goal;
    void* unkA;
    void* unkB;
    struct Flags_ { uint32_t v; bool b; Flags_() : b(false) {} } flags;
    Search search;
};

struct Radius_ { float r; Radius_() : r(CombatPath_DEFAULT_RADIUS) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(NiPoint3_ZERO), radius(CombatPath_DEFAULT_RADIUS) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};


template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14085f7d0
template <>
CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_8

// @f4 0x14085f870  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_9 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_9

// @f4 0x14085f940  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_10 {
extern char BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
extern char CombatPathT_vftable_3;
extern char CombatPathT_vftable_4;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

void CombatCoveredPath_ctor(void* object);

struct BGSWorldLocation
{
    float Point_x;
    float Point_y;
    float Point_z;
};

struct CombatPathState
{
    void* coveredPathVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* destinationVtable;
    BGSWorldLocation origin;
    uint32_t unk8c;
    void* unk90;
    float speed;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t minValue;
    uint32_t maxValue;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint32_t unk108;
    uint8_t unk10c;
    uint8_t unk10d;
    uint8_t unk10e;
    uint8_t unk10f;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    void* targetData;
    uint64_t unk140;
    uint64_t unk148;
};

CombatPathState* CombatPathT_ctor_CombatBehaviorChargingMovement_10(CombatPathState* state)
{
    CombatCoveredPath_ctor(state);

    state->unkb8 = 0;
    (&state->unkc0)[0] = 0;
    state->unke8 = 0;
    state->unkf0 = 0;
    state->unkf8 = 0;
    state->unk100 = 0;
    state->unk108 = 0x10000;
    state->unk10c = 0;
    state->unk110 = 0;
    state->unk118 = 0;
    state->unk12c = 0;
    state->unk130 = 0;
    state->unk134 = 0;
    state->unk148 = 0;

    state->targetData = &BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
    void* coveredVtable = &CombatPathT_vftable_3;

    state->origin.Point_x = NiPoint3_ZERO;
    state->origin.Point_y = NiPoint3_ZERO_y;
    state->origin.Point_z = NiPoint3_ZERO_z;
    state->unk90 = 0;
    state->speed = CombatPath_DEFAULT_RADIUS;
    (&state->unka0)[0] = 0;
    state->minValue = 0xff7fffff;
    state->maxValue = 0xff7fffff;
    (&state->unkb0)[0] = 0;

    state->coveredPathVtable = coveredVtable;
    state->destinationVtable = &CombatPathT_vftable_4;
    return state;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_10

// @f4 0x14085fa40  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_11 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};


// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};


// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_11

// @f4 0x14085fb40  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_12 {
// Stand-in for the CombatPath base (src: RTTI); its constructor is CombatCoveredPath_ctor.
class CombatPathBase_CombatCoveredPath_ctor
{
public:
    CombatPathBase_CombatCoveredPath_ctor();
    virtual ~CombatPathBase_CombatCoveredPath_ctor();

    char pad08[0x78 - 0x8];
};

class CombatCoveredPath;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;
class CombatPathDestinationLocation;
template <class Goal, class Search> class CombatPathRequestGeneric;

extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const float CombatPath_DEFAULT_RADIUS;

struct PathFields
{
    PathFields() throw()
    {
        field78 = 0;
        field80 = 0;
        fielda8 = 0;
        fieldb0 = 0;
        fieldbc = 0;
        fieldc0 = 0;
        fieldb8 = 0x10000;
        fieldc8 = NiPoint3_ZERO;
        fieldcc = NiPoint3_ZERO_y;
        fieldd0 = NiPoint3_ZERO_z;
        fieldd8 = 0;
        fielde0 = CombatPath_DEFAULT_RADIUS;
    }

    void* field78;          // 0x78
    void* field80;          // 0x80
    char pad88[0xa8 - 0x88];
    void* fielda8;          // 0xa8
    void* fieldb0;          // 0xb0
    uint32_t fieldb8;       // 0xb8
    uint8_t fieldbc;        // 0xbc
    uint32_t fieldc0;       // 0xc0
    char padc4[4];
    float fieldc8;          // 0xc8
    float fieldcc;          // 0xcc
    float fieldd0;          // 0xd0
    char padd4[4];
    void* fieldd8;          // 0xd8
    float fielde0;          // 0xe0
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatCoveredPath_ctor, public PathFields
{
public:
    CombatPathT() throw();
    virtual ~CombatPathT();
};

template <>
CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT() throw()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_12

// @f4 0x14085fbe0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_13 {
// src: RTTI (all class names below)

class CombatPath;
void* CombatPath_ctor(CombatPath* path, void* owner, void* pathingData) throw();

class __declspec(novtable) CombatPath
{
public:
    CombatPath(void* owner, void* pathingData) { CombatPath_ctor(this, owner, pathingData); }
    virtual ~CombatPath();

    char data[0x38];
};

template <class GoalPolicy, class SearchPolicy> class CombatPathRequestGeneric;
void* CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, void* goal) throw();

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric(void* goal) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, goal); }

    char data[0x30];
};


template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData);
    virtual ~CombatPathT();
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::CombatPathT(void* owner, void* goal, const Destination* destination, void* pathingData)
    : Path(owner, pathingData), Request(goal), Destination(*destination)
{
}

template CombatPathT<CombatPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>,
                     CombatPathDestinationActor>::CombatPathT(void*, void*, const CombatPathDestinationActor*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_13

// @f4 0x14085fc90  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_14 {
// src: PC_PDB_2019 0x14085fc90
extern "C" char NiRefObject_vftable[];   // NiRefObject vtable
extern "C" char CombatPath_vftable[];   // CombatPath vtable
extern "C" char CombatPathT_vftable[];   // CombatPathT vtable (CombatPath subobject)
extern "C" char CombatPathT_vftable_2[];   // CombatPathT vtable (CombatPathDestinationActor subobject)

extern "C" long NiRefObject_ms_uiObjects;
extern "C" char BSTScatterTableKernel_deadbeef_BSTTuple_uchar[];
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" float CombatPath_DEFAULT_RADIUS;

#pragma pack(push, 1)

struct NiRefObject {
    void* vfptr;    // 0x00
    uint32_t ref;   // 0x08
    uint32_t pad0c;
    NiRefObject() {
        void** vt = &this->vfptr;
        *vt = NiRefObject_vftable;
        ref = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vt = &this->vfptr;
        *vt = CombatPath_vftable;
    }
};

struct CombatPath : NiRefObject {
    uint32_t hActor_iBits;
    uint32_t eState;
    uint32_t eLastState;
    uint32_t eSpeed;
    uint32_t RetryTimer_fStartTime;
    uint32_t RetryTimer_fTargetTime;
    uint32_t WaitTimer_fStartTime;
    uint32_t WaitTimer_fTargetTime;
    uint64_t spPathController_m_pObject;
    uint32_t Flags_Flags;
    uint32_t f3c;
    CombatPath() {
        hActor_iBits = 0;
        RetryTimer_fStartTime = 0xff7fffffu;
        RetryTimer_fTargetTime = 0xff7fffffu;
        spPathController_m_pObject = 0;
        WaitTimer_fStartTime = 0xff7fffffu;
        WaitTimer_fTargetTime = 0xff7fffffu;
        Flags_Flags = 0;
    }
};

struct CombatPathDestinationActor {
    void* vfptr;    // 0x00 in the base, 0x40 in the derived object
    float Destination_Point_x;
    float Destination_Point_y;
    float Destination_Point_z;
    uint32_t f54;
    uint64_t Destination_pSpace;
    float fRadius;
    uint32_t f64;
    uint32_t hRef_iBits;
    uint32_t UpdateRefTimer_fStartTime;
    uint32_t UpdateRefTimer_fTargetTime;
    uint32_t f74;
    uint32_t fHeight;
    uint32_t f7c;
};

struct CombatPathRequestGeneric {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint8_t f54;
    uint8_t f55;
    uint8_t f56;
    uint8_t f57;
    uint64_t f58;
    uint64_t f60;
    uint64_t f68;
    uint32_t f70;
    uint64_t f74;
    uint32_t f7c;
    void* f80;
    uint64_t f88;
    uint64_t f90;
    CombatPathRequestGeneric() {
        f00 = 0;
        f08 = 0;
        f30 = 0;
        f38 = 0;
        f40 = 0;
        f48 = 0;
        f50 = 0x10000;
        f54 = 0;
        f58 = 0;
        f60 = 0;
        f74 = 0;
        f7c = 0;
        f90 = 0;
        f80 = BSTScatterTableKernel_deadbeef_BSTTuple_uchar;
    }
};

inline void initDestinationFields(CombatPathDestinationActor* self) {
    self->Destination_Point_x = NiPoint3_ZERO;
    self->Destination_Point_y = NiPoint3_ZERO_y;
    self->Destination_Point_z = NiPoint3_ZERO_z;
    self->Destination_pSpace = 0;
    float* pf = &self->fRadius;
    *pf = CombatPath_DEFAULT_RADIUS;
    self->hRef_iBits = 0;
    self->UpdateRefTimer_fStartTime = 0xff7fffffu;
    self->UpdateRefTimer_fTargetTime = 0xff7fffffu;
    self->fHeight = 0;
}

struct CombatPathT : CombatPath, CombatPathDestinationActor, CombatPathRequestGeneric {
    CombatPathT();
};

CombatPathT::CombatPathT() {
    initDestinationFields(this);
    this->CombatPath::vfptr = CombatPathT_vftable;
    static_cast<CombatPathDestinationActor*>(this)->vfptr = CombatPathT_vftable_2;
}

#pragma pack(pop)
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_14

// @f4 0x14085fdb0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_15 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatPathRequestFlight_ctor(void* request) throw();
void CombatPathingGoalPolicySearch_ctor(void* data, const void* other) throw();
void CombatPathingGoalPolicyFindAttackLocation_ctor(void* data, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorMisc(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorSearch(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(void* request, const void* other) throw();
void CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* request, const void* other) throw();
void CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* data, const void* other) throw();
void BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationRefs_ctor_CombatPathUtilities(void* destination, const void* other) throw();
void CombatPathDestinationFollowActor_ctor_CombatPathUtilities(void* destination, const void* other) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathingRequest;
class CombatPathRequestFlight {
public:
    CombatPathingRequest* request;
    CombatPathRequestFlight() { CombatPathRequestFlight_ctor(this); }
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { CombatPathingGoalPolicySearch_ctor(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { CombatPathingGoalPolicyFindAttackLocation_ctor(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { CombatPathingGoalPolicyFollow_ctor_CombatPathUtilities(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyWithdraw)
class CombatNavmeshSearch;
class CombatPathingSearchPolicyWithdraw {
public:
    CombatNavmeshSearch* a;
    CombatPathingRequest* b;
    void* c;
    void* d;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorMisc(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorSearch(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorChargingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorCloseMovement(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { CombatPathRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(this, &other); }
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { BSTArray_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { CombatPathDestinationRefs_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { CombatPathDestinationFollowActor_ctor_CombatPathUtilities(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>*, const CombatPathDestinationLocation*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_15

// @f4 0x14085fe90  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_16 {
extern long NiRefObject_ms_uiObjects;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3() {}
};

extern NiPoint3 NiPoint3_ZERO;
extern float CombatPath_DEFAULT_RADIUS;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct PathState
{
    uint32_t value;

    PathState() : value(0) {}
};

class CombatPathController;
class CombatPath : public CombatObject
{
public:
    CombatPath()
    {
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        spPathController_m_pObject = 0;
        Flags_Flags = 0;
    }

    PathState unk10;
    uint32_t eState;
    uint64_t unk18;
    float bounds[4];
    CombatPathController* spPathController_m_pObject;
    uint32_t Flags_Flags;
};

template <class Request>
class CombatPathRequest
{
public:
    CombatPathRequest() : unk40(0), unk48(0), unk70(0), unk78(0), unk80(0), unk82(1), unk84(0), unk88(0) {}

    void* unk40;
    void* unk48;
    uint64_t unk50[4];
    void* unk70;
    void* unk78;
    uint16_t unk80;
    uint16_t unk82;
    bool unk84;
    uint32_t unk88;
};

class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyWithdraw;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> >
{
public:
    CombatPathRequestGeneric() {}
};

class CombatPathDestination
{
};

class TESForm;
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation() { location.x = NiPoint3_ZERO.x; location.y = NiPoint3_ZERO.y; location.z = NiPoint3_ZERO.z; Destination_pSpace = 0; fRadius = CombatPath_DEFAULT_RADIUS; }

    NiPoint3 location;
    TESForm* Destination_pSpace;
    float fRadius;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
};

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestGeneric<...Withdraw>, CombatPathDestinationLocation> vtable)
template <>
CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorChargingMovement_16

// @f4 0x14085ff60  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement {
// Intrusively reference-counted object (count at +8).
class RefCounted
{
public:
    virtual ~RefCounted();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }

    uint32_t refCount;          // 0x08
};

template <class T>
class SmartPointer
{
public:
    SmartPointer(const SmartPointer& other) : pointer(other.pointer)
    {
        T* object = other.pointer;
        if (object)
            object->IncRef();
        pointer = object;
    }

    T* pointer;
};

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest_ctor_
{
public:
    CombatPathingRequest_ctor_() throw();
    virtual ~CombatPathingRequest_ctor_();

    char pad008[0x168 - 0x8];
};

// src: RTTI (class name)
class CombatNavmeshSearch;
class BSNavmesh;
class CombatPathingGoalPolicyCharge
{
public:
    CombatNavmeshSearch* target;                                       // 0x00
    BSNavmesh* location;                                     // 0x08
    uint16_t flags;                                     // 0x10
    __declspec(align(8)) uint32_t value18;              // 0x18
    uint32_t value1C;                                   // 0x1C
    uint32_t value20;                                   // 0x20
    SmartPointer<RefCounted> first;     // 0x28
    SmartPointer<RefCounted> second;    // 0x30
};

// Stand-in for the search policy's copy constructor (CombatPathingSearchPolicyCharge_ctor).
class SearchPolicy_CombatPathingSearchPolicyCharge_ctor
{
public:
    SearchPolicy_CombatPathingSearchPolicyCharge_ctor(const SearchPolicy_CombatPathingSearchPolicyCharge_ctor& other) throw();

    char data[0x8];
};

// src: RTTI (class name)
class CombatPathingSearchPolicyCharge : public SearchPolicy_CombatPathingSearchPolicyCharge_ctor
{
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_ctor_
{
public:
    CombatPathingRequestGeneric(const GoalPolicy& goal, const SearchPolicy& search);
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x1A0
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestGeneric(
    const CombatPathingGoalPolicyCharge& goal, const CombatPathingSearchPolicyCharge& search)
    : goalPolicy(goal), searchPolicy(search)
{
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement

// @f4 0x140860030  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2 {
// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest_ctor_
{
public:
    CombatPathingRequest_ctor_() throw();
    virtual ~CombatPathingRequest_ctor_();

    char pad008[0x168 - 0x8];
};

extern char BSTScatterTableKernel_deadbeef_BSTTuple_uchar[];

class CombatNavmeshSearch;
class CombatTargetLocationSearch;
class CombatChargingSearchData;
class CombatPathingGoalPolicyCharge
{
public:
    CombatPathingGoalPolicyCharge() : target(0), first(0), second(0) {}

    CombatNavmeshSearch* target;               // 0x00
    char pad08[0x28 - 0x08];
    CombatTargetLocationSearch* first;                // 0x28
    CombatChargingSearchData* second;               // 0x30
};

#pragma pack(push, 4)
class CombatPathingRequest;
class CombatPathingSearchPolicyCharge
{
public:
    CombatPathingSearchPolicyCharge()
        : a(0), b(0), flags(0x10000), flag(0), c(0), d(0), tail(), g(0)
    {
    }

    CombatNavmeshSearch* a;                    // 0x00
    CombatPathingRequest* b;                    // 0x08
    uint32_t flags;             // 0x10
    uint8_t flag;               // 0x14
    CombatTargetLocationSearch* c;                    // 0x18
    CombatChargingSearchData* d;                    // 0x20
    char pad28[0x34 - 0x28];
    struct Tail
    {
        Tail() : e(0), f(0), table(BSTScatterTableKernel_deadbeef_BSTTuple_uchar) {}
        uint64_t e;                 // 0x34
        uint32_t f;                 // 0x3c
        void* table;                // 0x40
    } tail;
    char pad48[0x50 - 0x48];
    void* g;                    // 0x50
};
#pragma pack(pop)

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_ctor_
{
public:
    CombatPathingRequestGeneric();
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x1A0
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestGeneric()
{
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2

// @f4 0x1408600c0  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_3 {
struct Object;
struct CombatPathingGoalPolicyWithdraw;
struct CombatPathingSearchPolicyWithdraw;

struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned __int64 u1a8;
};

struct CombatPathingGoalPolicyWithdraw
{
	unsigned __int64 pSearch;
	unsigned int u8;
	unsigned int StartLocation_y;
	unsigned int StartLocation_z;
	unsigned int GoalLocation_x;
	unsigned int GoalLocation_y;
	unsigned int GoalLocation_z;
	unsigned int fChargeDistance;
};

struct CombatPathingSearchPolicyWithdraw
{
	unsigned __int64 pSearch;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw[];
void CombatPathingRequest_ctor();

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_3(Object* apThis, CombatPathingGoalPolicyWithdraw* arGoalPolicy, CombatPathingSearchPolicyWithdraw* arSearchPolicy)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw;
	apThis->u168 = arGoalPolicy->pSearch;
	apThis->u170 = arGoalPolicy->u8;
	apThis->u174 = arGoalPolicy->StartLocation_y;
	apThis->u178 = arGoalPolicy->StartLocation_z;
	apThis->u17c = arGoalPolicy->GoalLocation_x;
	apThis->u180 = arGoalPolicy->GoalLocation_y;
	apThis->u184 = arGoalPolicy->GoalLocation_z;
	apThis->u188 = arGoalPolicy->fChargeDistance;
	apThis->u190 = arSearchPolicy->pSearch;
	apThis->u198 = arSearchPolicy->u8;
	apThis->u1a0 = arSearchPolicy->u10;
	apThis->u1a8 = arSearchPolicy->u18;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_3

// @f4 0x140860170  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_4 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x20];
	volatile unsigned __int64 u190;
	volatile unsigned __int64 u198;
	volatile unsigned int u1a0;
	volatile unsigned char u1a4;
	char pad1a5[0x3];
	volatile unsigned int u1a8;
};
extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw[];
void CombatPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_4(Object* apThis)
{
	CombatPathingRequest_ctor(apThis);
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw;
	apThis->u168 = 0;
	apThis->u190 = 0;
	apThis->u198 = 0;
	apThis->u1a4 = 0;
	apThis->u1a8 = 0;
	apThis->u1a0 = 0x10000;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_4

// @f4 0x140860220  game/ai/combat/CombatSharedPath.inl:61
namespace ns_CombatSharedPathT_CombatCoveredPath_ctor_Actor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct Wrap
{
    int64_t v;
};

struct Zeros
{
    Zeros() : f78(0), f80z(0), f88z(0), f90z(0), f98z(0) {}
    void* f78;
    void* f80z;
    void* f88z;
    void* f90z;
    void* f98z;
};

struct Range
{
    Range() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair
{
    Pair() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatPathBase_CombatCoveredPath_ctor_Actor
{
public:
    CombatPathBase_CombatCoveredPath_ctor_Actor(void* a) throw();
    virtual void v0();
    char pad08[0x78 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_CombatCoveredPath_ctor_Actor
{
public:
    CombatSharedPathT(void* a, Wrap c);
    virtual void v0();

    Zeros z78;
    LocalBSTArray<void*> array;  // 0xa0
    Pair fb8;
    Range rc0;
};

template <>
CombatSharedPathT<CombatCoveredPath>::CombatSharedPathT(void* a, Wrap c)
    : CombatPathBase_CombatCoveredPath_ctor_Actor(a), z78(), fb8()
{
    fb8.b = (int)(c.v >> 32);
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_ctor_Actor

// @f4 0x1408602c0  game/ai/combat/CombatSharedPath.inl:53
namespace ns_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement {
// The base constructor.  src: traced callee
extern "C" void CombatCoveredPath_ctor(void* self);
// The array constructors at +0xa0 and +0xb0.  src: traced callees
extern "C" void BSTArrayHeapAllocator_ctor(void* pArray);
extern "C" void BSTArrayBase_ctor(void* pArray);

// The derived vtable installed at +0x00.  src: RTTI
// (??_7?$CombatSharedPathT@VCombatCoveredPath@@@@6B@)
extern "C" char CombatSharedPathT_CombatCoveredPath_vftable[];

// The combat shared path.  src: RTTI (CombatSharedPathT<CombatCoveredPath>)
struct CombatSharedPath {
    void* m_pVtable;         // +0x00
    uint8_t m_pad08[0x70];   // +0x08
    void* m_pField78;        // +0x78
    void* m_pField80;        // +0x80
    void* m_pField88;        // +0x88
    void* m_pField90;        // +0x90
    void* m_pField98;        // +0x98
    uint8_t m_kArrayA0[0x10]; // +0xa0
    uint8_t m_kArrayB0[0x0c]; // +0xb0
    uint32_t m_uiBC;         // +0xbc
    float m_fC0;             // +0xc0
    float m_fC4;             // +0xc4
};

// Constructs the combat shared path.  src: RTTI
void* CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement(CombatSharedPath* self)
{
    CombatCoveredPath_ctor(self);

    int32_t iZero = 0;
    void** slot = &self->m_pVtable;
    *slot = CombatSharedPathT_CombatCoveredPath_vftable;
    self->m_pField78 = (void*)(intptr_t)iZero;
    self->m_pField80 = (void*)(intptr_t)iZero;
    self->m_pField88 = (void*)(intptr_t)iZero;
    self->m_pField90 = (void*)(intptr_t)iZero;
    self->m_pField98 = (void*)(intptr_t)iZero;

    char* sub = (char*)self + 0xa0;
    BSTArrayHeapAllocator_ctor(sub);
    BSTArrayBase_ctor(sub + 0x10);

    self->m_uiBC = (uint32_t)iZero;
    self->m_fC0 = -3.4028234663852886e38f;
    self->m_fC4 = -3.4028234663852886e38f;

    return self;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_ctor_CombatBehaviorChargingMovement

// @f4 0x140860350  game/ai/combat/CombatSharedPath.inl:61
namespace ns_CombatSharedPathT_CombatPath_ctor_Actor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

struct Wrap
{
    int64_t v;
};

struct Zeros
{
    Zeros() : f40(0), f48(0), f50(0), f58(0), f60(0) {}
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
};

struct Range
{
    Range() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair
{
    Pair() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatPath
{
};

class CombatPathBase_CombatPath_ctor
{
public:
    CombatPathBase_CombatPath_ctor(void* a) throw();
    virtual void v0();
    char pad08[0x40 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_CombatPath_ctor
{
public:
    CombatSharedPathT(void* a, Wrap c);
    virtual void v0();

    Zeros z40;
    LocalBSTArray<void*> array;  // 0x68
    Pair f80;
    Range r88;
};

template <>
CombatSharedPathT<CombatPath>::CombatSharedPathT(void* a, Wrap c)
    : CombatPathBase_CombatPath_ctor(a), z40(), f80()
{
    f80.b = (int)(c.v >> 32);
}
}   // namespace ns_CombatSharedPathT_CombatPath_ctor_Actor

// @f4 0x1408603e0  game/ai/combat/CombatSharedPath.inl:53
namespace ns_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement {
extern long NiRefObject_ms_uiObjects;

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

struct AITimer
{
    AITimer() throw() : a(-FLT_MAX), b(-FLT_MAX) {}
    float a;
    float b;
};
struct SmartPointer { SmartPointer() throw() : p(0) {} void* p; };
class CombatPath : public NiRefObject
{
public:
    CombatPath() : eState(0), flags38(0) {}
    virtual ~CombatPath() throw();
    uint32_t eState;          // 0x10
    uint8_t pad14[0xc];
    AITimer timer20;          // 0x20
    AITimer timer28;          // 0x28
    SmartPointer spData;  // 0x30 (zeroing smart pointer)
    uint32_t flags38;         // 0x38
    uint32_t pad3c;
};

struct Zeros
{
    Zeros() throw() : a(0), b(0), c(0), d(0), e(0) {}
    void* a; void* b; void* c; void* d; void* e;
};

template <class Path>
class CombatSharedPathT : public CombatPath
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT() throw();

    Zeros z40;                // 0x40
    LocalBSTArray<void*> PartnerArray;     // 0x68
    uint32_t eInternalState;            // 0x80
    uint32_t InternalFlags;             // 0x84
    AITimer UpdateTimer;      // 0x88
};

// src: PC_PDB_2019 0x1408603e0
template <>
CombatSharedPathT<CombatPath>::CombatSharedPathT()
    : InternalFlags(0)
{
}
}   // namespace ns_CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement

// @f4 0x140860490
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCloseMovement {
struct PairHolder
{
    uint8_t first[0x10];
    uint8_t second[0x10];
};

void BSTArrayHeapAllocator_ctor(PairHolder* holder);
void BSTArrayBase_ctor(uint8_t* second);

// Initialises both halves of the pair and returns it.
PairHolder* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCloseMovement(PairHolder* holder)
{
    BSTArrayHeapAllocator_ctor(holder);
    BSTArrayBase_ctor(holder->second);
    return holder;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextCloseMovement

// @f4 0x140860690  game/ai/combat/CombatSharedPath.inl:37
namespace ns_AcquirePartnerLock_ctor {
// Actor; only the process data pointer at 0x328 is read here.
class CombatController;
struct Actor
{
    uint8_t unknown000[0x328];
    CombatController* process;  // 0x328
};

// Reference handle (BSPointerHandle).
struct RefHandle
{
    uint32_t value;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(RefHandle* handle, Actor** reference);

// A resolved handle: the looked-up reference and the actor it names.
struct ActorSlot
{
    Actor* reference;
    Actor* actor;  // 0x08

    void Resolve(const RefHandle& source)
    {
        RefHandle handle = source;
        reference = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &reference);
        actor = reference;
    }
};

struct AcquirePartnerLock
{
    uint64_t pSpinLock1;
    uint64_t pSpinLock2;
    ActorSlot source;  // 0x10
    ActorSlot target;  // 0x20

    AcquirePartnerLock* AcquirePartnerLock_ctor(const RefHandle& sourceHandle, const RefHandle& targetHandle, bool start);
};

void AcquirePartnerLock_Lock(AcquirePartnerLock* pair);
void AcquirePartnerLock_Clear(AcquirePartnerLock* pair);

// Constructor: resolves both handles; starts when asked and both actors are processed, otherwise resets.
AcquirePartnerLock* AcquirePartnerLock::AcquirePartnerLock_ctor(const RefHandle& ahActor, const RefHandle& ahPartner, bool abLock)
{
    pSpinLock1 = 0;
    pSpinLock2 = 0;
    source.Resolve(ahActor);
    target.Resolve(ahPartner);
    if (source.actor && target.actor && source.actor->process && target.actor->process)
    {
        if (abLock)
            AcquirePartnerLock_Lock(this);
    }
    else
    {
        AcquirePartnerLock_Clear(this);
    }
    return this;
}
}   // namespace ns_AcquirePartnerLock_ctor

// @f4 0x140860840  game/ai/combat/CombatBehaviorChargingMovement.h:244
namespace ns_CombatBehaviorChargePast_ctor {
// src: RTTI CombatBehaviorChargePast; reasoned initialisation.
struct ActionPart { uint8_t unk00; };
void CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(ActionPart* part);

struct CombatBehaviorChargePast {
    uint8_t unk00;
    ActionPart part;
    uint8_t unk02[0x1e];
    volatile uint64_t first;   // 0x20
    volatile uint64_t second;  // 0x28
    uint8_t bSide;             // 0x30
    volatile uint8_t flag;     // 0x31
    volatile uint8_t set;      // 0x32
};

CombatBehaviorChargePast* CombatBehaviorChargePast_ctor(CombatBehaviorChargePast* self, bool abFront)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorChargePast(&self->part);
    uint64_t z = 0;
    self->first = z;
    self->second = z;
    self->flag = (uint8_t)abFront;
    self->set = 1;
    return self;
}
}   // namespace ns_CombatBehaviorChargePast_ctor

// @f4 0x1408608d0
namespace ns_CombatBehaviorFlipDynamicObject_ctor {

class CombatBehaviorContextChargingMovement
{
public:
    unsigned char m_pad_0000[1];
};

class CombatNonSupportContactEvent
{
public:
    unsigned char m_pad_0000[8];
};

class CombatPath
{
public:
    unsigned char m_pad_0000[8];
};

class CombatAimController
{
public:
    unsigned char m_pad_0000[8];
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0)
    {
    }

    T* m_pObject;                                           // +0x00
};

// An AI timer keeps the current and the maximum elapsed time (both start invalid).
class AITimer
{
public:
    AITimer() : m_fTimer(-3.402823466e38f), m_fTimerMax(-3.402823466e38f)
    {
    }

    float m_fTimer;                                         // +0x00
    float m_fTimerMax;                                      // +0x04
};

class AITimeStamp
{
public:
    AITimeStamp() : m_fTimeStamp(-3.402823466e38f)
    {
    }

    float m_fTimeStamp;                                     // +0x00
};

class BSPointerHandle
{
public:
    BSPointerHandle() : m_uiHandle(0)
    {
    }

    unsigned int m_uiHandle;                                // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    CombatBehaviorContextAction()
    {
    }

    unsigned char m_pad_0000[1];
};

template <class T, class TEvent>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();
};

class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
                                        public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent const>
{
public:
    CombatBehaviorFlipDynamicObject();

    NiPointer<CombatPath> spPath;                           // +0x08
    NiPointer<CombatAimController> spAimController;         // +0x10
    AITimer fFlipTimer;                                     // +0x18
    AITimeStamp AllowRecheckPath;                           // +0x20
    BSPointerHandle hRefToFlip;                             // +0x24
};

// src: PC_PDB_2019 0x1408608d0
CombatBehaviorFlipDynamicObject::CombatBehaviorFlipDynamicObject()
    : spPath()
    , spAimController()
    , fFlipTimer()
    , AllowRecheckPath()
    , hRefToFlip()
{
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_ctor

// @f4 0x140860970  game/ai/combat/CombatBehaviorChargingMovement.h:184
namespace ns_CombatBehaviorSideswipe_ctor {
// src: reasoned name. The part built at +1.
struct LeadPart {
    char unk[7];
};

void CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(LeadPart* part);  // builds the part

// src: reasoned name. A byte, a part and zeroed words.
struct CombatBehaviorSideswipe {
    char unk00;        // 00
    LeadPart part;     // 01
    void* words[5];    // 08
    uint32_t uiConsecutiveSideswipePathFailures;    // 30
};

// src: reasoned name. Builds the part and clears the words.
CombatBehaviorSideswipe* CombatBehaviorSideswipe_ctor(CombatBehaviorSideswipe* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorSideswipe(&object->part);
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
    object->words[4] = 0;
    object->uiConsecutiveSideswipePathFailures = 0;
    return object;
}
}   // namespace ns_CombatBehaviorSideswipe_ctor

// @f4 0x1408609b0
namespace ns_CombatBehaviorSprintAway_ctor {
void CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and two cleared pointers.
class CombatPath;
class CombatAimController;
struct CombatBehaviorSprintAway {
    char unk00[8];
    CombatPath* spPath;   // 08
    CombatAimController* spAimController;  // 10
};

// src: reasoned name (a constructor, written out). Sets up the part, clears both pointers and returns the object.
CombatBehaviorSprintAway* CombatBehaviorSprintAway_ctor(CombatBehaviorSprintAway* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway(reinterpret_cast<char*>(object) + 1);
    object->spPath = 0;
    object->spAimController = 0;
    return object;
}
}   // namespace ns_CombatBehaviorSprintAway_ctor

// @f4 0x1408609f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:236
namespace ns_CombatBehaviorTreeChargingCloseMovement_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingCloseMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeChargingCloseMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingCloseMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "ChargingCloseMovement": constructor of CombatBehaviorTreeChargingCloseMovement
CombatBehaviorTreeChargingCloseMovement* ConstructCombatBehaviorTreeChargingCloseMovement(CombatBehaviorTreeChargingCloseMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "ChargingCloseMovement");
    tree->vtable = CombatBehaviorTreeChargingCloseMovement_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeChargingCloseMovement_ctor

// @f4 0x140860a20  game/ai/combat/CombatBehaviorChargingMovement.cpp:147
namespace ns_CombatBehaviorTreeChargingMovement_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeChargingMovement (src: RTTI)
extern const void* const CombatBehaviorTreeChargingMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "ChargingMovement": constructor of CombatBehaviorTreeChargingMovement
CombatBehaviorTreeChargingMovement* ConstructCombatBehaviorTreeChargingMovement(CombatBehaviorTreeChargingMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "ChargingMovement");
    tree->vtable = CombatBehaviorTreeChargingMovement_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeChargingMovement_ctor

// @f4 0x140860a50
namespace ns_CombatBehaviorTreeCreateContextNodeBase_ctor {
extern char CombatBehaviorTreeCreateContextNodeBase_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNodeBase_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNodeBase_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_ctor

// @f4 0x140860a80  game/ai/combat/CombatBehaviorTreeNode.h:241
namespace ns_CombatBehaviorTreeWrapperNode_ctor {
// src: RTTI (??_7CombatBehaviorTreeWrapperNode@@6B@)
extern "C" uint8_t CombatBehaviorTreeWrapperNode_vftable[];

// src: reasoned name — constructor of the wrapped node's base.
extern "C" void CombatBehaviorTreeNode_ctor(void* self) throw();

// src: RTTI (CombatBehaviorTreeWrapperNode)
class CombatBehaviorTreeNode;
struct CombatBehaviorTreeWrapperNode
{
    void* m_vtable;                      // 0x00
    uint8_t pad[0x28 - 0x08];
    void* m_wrapped;                     // 0x28
};

CombatBehaviorTreeWrapperNode* CombatBehaviorTreeWrapperNode_ctor(CombatBehaviorTreeWrapperNode* self, CombatBehaviorTreeNode* apNode)
{
    CombatBehaviorTreeNode_ctor(self);
    self->m_wrapped = apNode;
    self->m_vtable = CombatBehaviorTreeWrapperNode_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_ctor
