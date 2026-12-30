// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CombatMember.h"
#include "shared/CountedList.h"
#include "shared/DeletableObject.h"
#include "shared/EntryManager.h"
#include "shared/KeyObject.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/VtableObject.h"
#include "shared/CombatObjectBase.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "types/CombatEventSource.h"
#include "types/CombatController.h"
#include "types/ScrapHeap.h"
#include "types/CombatSuppressiveFireRequest.h"
#include "types/CombatState.h"
#include "types/CombatGroup.h"
#include "enums/BSContainer.h"

// @f4 0x1409b5490  game/ai/combat/CombatTacticalUtilities.cpp:182
uint64_t CombatObjectT_LoadGame_CombatSharedObject();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t CombatFlagsT_int_LoadGame(uint64_t, uint64_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);

uint64_t CombatSuppressiveFireBehavior_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatSharedObject();
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x1c);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x20);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x2c, 4, 4);
    CombatFlagsT_int_LoadGame(self + 0x30, apLoadGameBuffer);
    return AITimer_LoadGame(self + 0x24, apLoadGameBuffer);
}

// @f4 0x1409b5510  game/ai/combat/CombatTacticalUtilities.cpp:69
namespace ns_CombatSuppressiveFireBehavior_GetObjectType {
extern uint32_t CombatSuppressiveFireBehavior_GetClassType_local_static_guard;
extern const char str_CombatSuppressiveFireBehavior[];
extern uint32_t CombatSuppressiveFireBehavior_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatSuppressiveFireBehavior_GetObjectType()
{
    if ((CombatSuppressiveFireBehavior_GetClassType_local_static_guard & 1) == 0) {
        CombatSuppressiveFireBehavior_GetClassType_local_static_guard |= 1;
        CombatSuppressiveFireBehavior_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatSuppressiveFireBehavior);
    }
    return CombatSuppressiveFireBehavior_GetClassType_uiclassType;
}
}   // namespace ns_CombatSuppressiveFireBehavior_GetObjectType

// @f4 0x1409b5a70  game/ai/combat/CombatTacticalUtilities.cpp:274
namespace ns_CombatSuppressiveFireRequest_CreateSuppressiveFireBehavior {

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);


template <class T>
class CombatFlagsT
{
public:
	T value;
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
	enum TYPE
	{
		kNone = 0
	};
	CombatSuppressiveFireBehavior(Actor* a_suppressor, Actor* a_actor, const NiPoint3& a_threat, TYPE a_type, CombatFlagsT<int> a_flags) throw();
};


class CombatSuppressiveFireRequest
{
public:
	NiPointer<CombatSuppressiveFireBehavior> const& CreateSuppressiveFireBehavior(Actor* apSuppressor);

	void*                                    SuppressorArray_pBuffer;           // 00
	void*                                    unk08;           // 08
	void*                                    unk10;           // 10
	Actor*                                   pActor;          // 18
	float                                    ActorLocation_x;           // 20
	float                                    ActorLocation_y;           // 24
	float                                    ActorLocation_z;           // 28
	NiPoint3                                 threatLocation;  // 2C
	float                                    fActorThreatAngle;           // 38
	float                                    unk3c;           // 3C
	NiPointer<CombatSuppressiveFireBehavior> spBehavior;      // 40
	CombatSuppressiveFireBehavior::TYPE      eType;           // 48
	CombatFlagsT<int>                        flags;           // 4C
};

// src: PC_PDB_2019 0x1409b5a70
NiPointer<CombatSuppressiveFireBehavior> const& CombatSuppressiveFireRequest::CreateSuppressiveFireBehavior(Actor* apSuppressor)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
	CombatSuppressiveFireBehavior* behavior = new (memory) CombatSuppressiveFireBehavior(apSuppressor, pActor, threatLocation, eType, flags);
	spBehavior = behavior;
	return spBehavior;
}
}   // namespace ns_CombatSuppressiveFireRequest_CreateSuppressiveFireBehavior

// @f4 0x1409b5b20  game/ai/combat/CombatTacticalUtilities.cpp:283
namespace ns_CombatTacticalUtilities_IsSuppressing {
// src: PC_PDB_2019 0x1409b5b20
class CombatSuppressiveFireBehavior {
public:
    char state[8];
    unsigned participants;
    char targets[16];
    unsigned first, second;
};
class CombatBlackboard {
public:
    template<class T> bool Get(const CombatBlackboardKey<T>& key, T& value) const;
};
extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> CombatSuppressiveFireBehaviorKey;
struct CombatController { char state[0x58]; CombatBlackboard* blackboard; };
class Actor { public: char state[0x328]; CombatController* combatController; };
class CombatTacticalUtilities {
public:
    static bool IsSuppressing(Actor*);
};
bool CombatTacticalUtilities::IsSuppressing(Actor* actor) {
    CombatSuppressiveFireBehavior* behavior = 0;
    return actor->combatController &&
        actor->combatController->blackboard->Get(CombatSuppressiveFireBehaviorKey, behavior) &&
        behavior && behavior->first && behavior->participants >= (behavior->first == behavior->second ? 1u : 2u);
}
}   // namespace ns_CombatTacticalUtilities_IsSuppressing

// @f4 0x1409b5b90  game/ai/combat/CombatTacticalUtilities.cpp:292
namespace ns_CombatTacticalUtilities_CanRequestSuppressiveFire {
struct CombatGroup
{
    uint8_t unknown000[0x30];
    uint32_t MemberArray_iSize;
};

struct CombatController
{
    uint8_t unknown000[0x38];
    uint32_t uiRegisteredEvents;
    CombatGroup* pCombatGroup;
};

struct Actor
{
    uint8_t unknown000[0x328];
    CombatController* pCombatController;
};

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

bool CombatTacticalUtilities_CanRequestSuppressiveFire(Actor* apActor)
{
    CombatController* middle = apActor->pCombatController;
    return middle != nullptr &&
           (middle->pCombatGroup->MemberArray_iSize > 1 ||
            (middle->uiRegisteredEvents & (1 << CombatEventT_CombatSuppressiveFireRequest_uiEventID)) > 0);
}
}   // namespace ns_CombatTacticalUtilities_CanRequestSuppressiveFire

// @f4 0x1409b5bd0  game/ai/combat/CombatTacticalUtilities.cpp:302
namespace ns_CombatTacticalUtilities_CheckSuppressiveFireAvailable {
extern "C" void CombatController_NotifyGroupMembers_CombatSuppressiveFireRequest(void* a, void* b, uint32_t c);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct CombatSuppressiveFireRequest {
    uint8_t unk00[0x18];
    Actor* pActor;
    uint8_t unk20[0x2c];
    uint32_t Flags;
};

extern "C" bool CombatTacticalUtilities_CheckSuppressiveFireAvailable(CombatSuppressiveFireRequest& arRequest)
{
    arRequest.Flags |= 0x80000000U;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arRequest.pActor) + 0x328);
    CombatController_NotifyGroupMembers_CombatSuppressiveFireRequest(p, &arRequest, 0);
    bool result = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(&arRequest) + 0x10) > 0;
    if (*reinterpret_cast<void**>(&arRequest) != nullptr) {
        BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(&arRequest));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(&arRequest) + 0x10) = 0;
    }
    arRequest.Flags &= 0x7FFFFFFFU;
    return result;
}
}   // namespace ns_CombatTacticalUtilities_CheckSuppressiveFireAvailable

// @f4 0x1409b5c40  game/ai/combat/CombatTacticalUtilities.cpp:342
namespace ns_CombatTacticalUtilities_RequestSuppressiveFireBehavior {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x2d0 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  unsigned uiFlags;   // 2d0
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    unsigned bits = handle.value;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle &handle) throw() {
    ActorManager::GetSmartPointer(handle, held);
    actor = held.ptr;
  }
};

class CombatDialogueManager {
public:
  bool StartDialogue(Actor *apSpeaker, TESObjectREFR *apTarget, int aiDialogueType,
                     int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const throw();
};
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

class CombatSuppressiveFireBehavior {
public:
  char behaviorState[0x1c];
  ActorHandle hTarget;        // 1c
  ActorHandle hLastTarget;    // 20
  char pad24[0x2c - 0x24];
  int eDialogueType;          // 2c
  unsigned uiFlags;           // 30
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
class CombatSuppressiveFireRequest {
public:
  char requestState[0x18];
  Actor *pActor;              // 18
};

class CombatTacticalUtilities {
protected:
  static CombatSuppressiveFireBehavior *FindSuppressor(CombatSuppressiveFireRequest &arRequest) throw();
public:
  static CombatSuppressiveFireBehavior *RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest);
};

// src: PC_PDB_2019 0x1409b5c40
CombatSuppressiveFireBehavior *CombatTacticalUtilities::RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest) {
  CombatSuppressiveFireBehavior *pSuppressor = FindSuppressor(arRequest);
  if (pSuppressor) {
    pSuppressor->uiFlags |= 8;
    if (pSuppressor->hTarget.value != pSuppressor->hLastTarget.value && !pSuppressor->TestFlag(1) &&
        !arRequest.pActor->TestFlag(14)) {
      bool bStarted;
      {
        const int eType = pSuppressor->eDialogueType;
        const int edialogueTopicArray[5] = {0x2a, 0x2a, 0x2a, 0x29, 0x2a};
        ActorHandle hTarget(pSuppressor->hTarget.value);
        ActorRef sptarget(hTarget);
        bStarted = BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(arRequest.pActor, sptarget.actor, 3,
                                                edialogueTopicArray[eType], false, -1.0f);
      }
      if (bStarted)
        pSuppressor->uiFlags |= 4;
      else
        pSuppressor->uiFlags &= ~4u;
    }
  }
  return pSuppressor;
}
}   // namespace ns_CombatTacticalUtilities_RequestSuppressiveFireBehavior

// @f4 0x1409b5d90  game/ai/combat/CombatTacticalUtilities.cpp:370
namespace ns_CombatTacticalUtilities_FindAlternateTarget {
struct ScratchContext
{
    void* arg1;
    void* arg2;
    void* arg3;
    float* floatSlot;
    void** resultSlot;
};

struct ScratchManager
{
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x290];
};

struct GlobalState
{
    uint8_t unk000[0x2a0];
    ScratchManager scratch;
};

extern GlobalState* pLoadedReferenceCollection;

void BSReadWriteLock_LockForRead(ScratchManager* manager, void* arg2, void* arg3);
void BSTScatterTableBase_ForEachImpl_lambda_cb2e72ea(void* worker, ScratchContext** context);
void BSReadWriteLock_UnlockRead(ScratchManager* manager);

void* CombatTacticalUtilities_FindAlternateTarget(void* arActor, void* arTarget, void* arRange)
{
    ScratchManager* manager = &pLoadedReferenceCollection->scratch;
    float falternateTargetDPSMax = 0.0f;
    void* presult = 0;
    ScratchContext context = { arActor, arTarget, arRange, &falternateTargetDPSMax, &presult };

    BSReadWriteLock_LockForRead(manager, arTarget, arRange);

    ScratchContext* contextPtr = &context;
    BSTScatterTableBase_ForEachImpl_lambda_cb2e72ea(&manager->unk10, &contextPtr);

    if (manager)
        BSReadWriteLock_UnlockRead(manager);

    return presult;
}
}   // namespace ns_CombatTacticalUtilities_FindAlternateTarget

// @f4 0x1409b5e20  game/ai/combat/CombatTacticalUtilities.cpp:399
namespace ns_CombatTacticalUtilities_CheckAlternateTarget {
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS();

extern "C" bool CombatTacticalUtilities_CheckAlternateTarget()
{
    float val = CombatTacticalUtilities_CalculateAlternateTargetDPS();
    return (val > 0.0f);
}
}   // namespace ns_CombatTacticalUtilities_CheckAlternateTarget

// @f4 0x1409b6460  game/ai/combat/CombatTacticalUtilities.cpp:517



struct Checker;

struct Options
{
    uint32_t bits;
    bool Test() const { return (bits & 1) != 0; }
    bool Has1() const { return (bits >> 1) & 1; }
    bool Has2() const { return (bits >> 2) & 1; }
    bool Has3() const { return (bits >> 3) & 1; }
};

bool CombatController_IsFleeing(CombatController* holder);
bool CombatTacticalUtilities_CheckPartnerMovement(Checker* self, Actor* object);
bool CombatUtilities_IsActorUsingMelee(Actor* object);
bool CombatUtilities_IsActorUsingRanged(Actor* object);

bool CombatTacticalUtilities_CheckPartner(Checker* self, Actor& object, Options flags)
{
    bool result = true;
    if (result && flags.Has1())
    {
        if (object.pCombatController->pCombatState->bTarget360LOS != 0)
            result = false;
    }
    if ((!flags.Has2() || CombatUtilities_IsActorUsingRanged(&object)) && (!flags.Has3() || CombatUtilities_IsActorUsingMelee(&object)) && (!flags.Test() || CombatTacticalUtilities_CheckPartnerMovement(self, &object)))
    {
        if (CombatController_IsFleeing(object.pCombatController))
            result = false;
        return result;
    }
    return false;
}

// @f4 0x1409b6650  game/ai/combat/CombatTacticalUtilities.cpp:321
namespace ns_CombatTacticalUtilities_FindSuppressor {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        return this->size == 0 ? 0 : GetData() + this->size;
    }
};

template <class T>
class BSTArrayIterator
{
public:
    T* pCurrent;

    template <class A>
    explicit BSTArrayIterator(A& arArray)
    {
        pCurrent = arArray.size == 0 ? 0 : arArray.GetData();
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class Actor;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;


class CombatController : public CombatEventSource
{
public:
    template <class T>
    void NotifyGroupMembers(const T& arEvent, Actor* apIgnoreMember) throw();
};

class Actor
{
public:
    char pad0000[0x328];
    CombatController* pCombatController;
};

struct CombatControllerScoreFunctor
{
    bool operator()(const BSTTuple<float, CombatController*>& a, const BSTTuple<float, CombatController*>& b) const;
};

typedef BSTTuple<float, CombatController*> CombatControllerScore;
typedef BSTArray<CombatControllerScore, BSTArrayHeapAllocator> CombatControllerScoreArray;

class CombatSuppressiveFireRequest
{
public:
    CombatControllerScoreArray SuppressorArray;
    Actor* pActor;
    char pad0020[0x40 - 0x20];
    CombatSuppressiveFireBehavior* spBehavior;
    int eType;
    unsigned int Flags;
};

extern unsigned int ArrayPartitionRecursive_CombatController(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern void ArrayQuickSortRecursive_CombatController(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor,
    unsigned int auiLow,
    unsigned int auiHigh) throw();
extern bool CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(CombatEventSource* self, CombatSuppressiveFireRequest& arEvent) throw();

struct CombatLockRelease
{
    BSSpinLock* pLock;

    explicit CombatLockRelease(BSSpinLock& arLock) throw()
    {
        pLock = arLock.owningThread == GetCurrentThreadId() ? &arLock : 0;
        if (pLock)
            pLock->Unlock();
    }

    ~CombatLockRelease() throw()
    {
        if (pLock)
            pLock->Lock();
    }
};

static inline void SortControllers(
    CombatControllerScoreArray& arArray,
    const CombatControllerScoreFunctor& arFunctor) throw()
{
    if (arArray.size > 1)
    {
        unsigned int uiLast = arArray.size - 1;
        if (uiLast > 0)
        {
            unsigned int uiPivot = ArrayPartitionRecursive_CombatController(arArray, arFunctor, 0, uiLast);
            if (uiPivot)
                ArrayQuickSortRecursive_CombatController(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_CombatController(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

class CombatTacticalUtilities
{
protected:
    static CombatSuppressiveFireBehavior* FindSuppressor(CombatSuppressiveFireRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b6650
CombatSuppressiveFireBehavior* CombatTacticalUtilities::FindSuppressor(CombatSuppressiveFireRequest& arRequest)
{
    CombatLockRelease kRelease(arRequest.pActor->pCombatController->Lock);
    arRequest.pActor->pCombatController->NotifyGroupMembers(arRequest, 0);
    arRequest.Flags |= 0x20000000;
    SortControllers(arRequest.SuppressorArray, CombatControllerScoreFunctor());
    BSTArrayIterator<CombatControllerScore> it(arRequest.SuppressorArray);
    CombatControllerScore* pEnd = arRequest.SuppressorArray.end();
    for (; it.pCurrent != pEnd; ++it.pCurrent)
    {
        CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(it.pCurrent->second, arRequest);
        if (arRequest.spBehavior)
            break;
    }
    return arRequest.spBehavior;
}
}   // namespace ns_CombatTacticalUtilities_FindSuppressor

// @f4 0x1409b67d0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatTacticalUtilities_lambda_38b77bb3_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatTacticalUtilities_lambda_38b77bb3_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatTacticalUtilities_lambda_38b77bb3_operator_call

// @f4 0x1409b6840  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatTacticalUtilities_lambda_c074e161_operator_call {
struct Condition
{
    uint16_t operation;
    uint8_t valueType;
    uint8_t flags;
};

typedef uint8_t (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionVisitor
{
    const Condition* input;
    uint32_t CombatTacticalUtilities_lambda_c074e161_operator_call(const Condition* condition);
};

uint32_t ConditionVisitor::CombatTacticalUtilities_lambda_c074e161_operator_call(const Condition* arShape)
{
    if (!(arShape->flags & 0x80))
    {
        const Condition* operand = input;
        const uint8_t result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->valueType][operand->valueType](arShape, operand);
        if (result == (arShape->flags & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_c074e161_operator_call

// @f4 0x1409b68b0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatTacticalUtilities_lambda_c7828306_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatTacticalUtilities_lambda_c7828306_operator_call(CollisionPairQuery* query, CollisionShapeHeader* arShape)
{
    if (arShape->flags & 0x80) {
        if (Handle(arShape, query->other) != (arShape->flags & 1)) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_c7828306_operator_call

// @f4 0x1409b6980  game/ai/combat/CombatTacticalUtilities.cpp:330
namespace ns_CombatTacticalUtilities_lambda_594372bb_operator_call {
class WalkContext;

// src: reasoned name. What the walk fills: its found entry at +0x40.
struct WalkState {
    char unk00[0x40];
    void* found;  // 40
};

// src: reasoned name. A visitor holding the walk state.
struct WalkVisitor {
    WalkState* state;  // 00
};

// src: reasoned name. The item visited: its node at +8.
struct WalkItem {
    void* unk00;  // 00
    void* node;   // 08
};

void CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(void* node, WalkState* state);  // walks the node

// src: reasoned name (one instance of a visitor template). Walks the item's node and asks for the next item while
// nothing has been found.
bool CombatTacticalUtilities_lambda_594372bb_operator_call(WalkVisitor* visitor, WalkItem* arSuppressorData)
{
    CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(arSuppressorData->node, visitor->state);
    return visitor->state->found == 0;
}
}   // namespace ns_CombatTacticalUtilities_lambda_594372bb_operator_call

// @f4 0x1409b69e0  game/ai/combat/CombatTacticalUtilities.cpp:377
namespace ns_CombatTacticalUtilities_lambda_9172fddc_operator_call {
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS(void* a, void* b, void* c, void* d);

struct CombatTacticalUtilities_lambda_9172fddc_operator_call_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int CombatTacticalUtilities_lambda_9172fddc_operator_call(CombatTacticalUtilities_lambda_9172fddc_operator_call_Struct* self, void* arObject)
{
    float result = CombatTacticalUtilities_CalculateAlternateTargetDPS(self->unk00, self->unk08, arObject, self->unk10);
    float* threshold = self->unk18;
    if (result > *threshold) {
        *threshold = result;
        *self->unk20 = arObject;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_9172fddc_operator_call

// @f4 0x1409b6c60  game/ai/combat/CombatTacticalUtilities.cpp:505
namespace ns_CombatTacticalUtilities_lambda_295c099c_operator_call {
struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

struct Holder
{
    Array* array;
};

int CombatTacticalUtilities_lambda_295c099c_operator_call(Holder* holder, const uint32_t* arPartnerData)
{
    Array* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
        new ((uint32_t*)array->data + index) uint32_t(*arPartnerData);
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_295c099c_operator_call

// @f4 0x1409b6ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTacticalUtilities_lambda_2b722ae7_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTacticalUtilities_lambda_2b722ae7_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTacticalUtilities_lambda_2b722ae7_operator_call

// @f4 0x1409b6d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTacticalUtilities_lambda_19def373_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatTacticalUtilities_lambda_19def373_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatTacticalUtilities_lambda_19def373_operator_call

// @f4 0x1409b6df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTacticalUtilities_lambda_927639c2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatTacticalUtilities_lambda_927639c2_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTacticalUtilities_lambda_927639c2_operator_call

// @f4 0x1409b6e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTacticalUtilities_lambda_927639c2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatTacticalUtilities_lambda_927639c2_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTacticalUtilities_lambda_927639c2_helper_func_cdecl

// @f4 0x1409b6e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTacticalUtilities_lambda_fb0aa32f_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatTacticalUtilities_lambda_fb0aa32f_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatTacticalUtilities_lambda_fb0aa32f_operator_call

// @f4 0x1409b6eb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTacticalUtilities_lambda_fb0aa32f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1409b6f20  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_CombatTacticalUtilities_lambda_cb2e72ea_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" float CombatTacticalUtilities_CalculateAlternateTargetDPS(void* a, void* b, void* c, void* d);

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    float* unk18;
    void** unk20;
};

extern "C" int CombatTacticalUtilities_lambda_cb2e72ea_operator_call(Cls* self, void* a, void* ahRef)
{
    void* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    void* rbx = spref;
    if (rbx != nullptr) {
        Cls* inner = *reinterpret_cast<Cls**>(self);
        float f = CombatTacticalUtilities_CalculateAlternateTargetDPS(inner->unk00, inner->unk08, rbx, inner->unk10);
        float* pf = inner->unk18;
        if (f > *pf) {
            *pf = f;
            void** slot = inner->unk20;
            *slot = rbx;
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_cb2e72ea_operator_call

// @f4 0x1409b6fe0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_Actor {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Makes sure there is room for count more 0x4-byte
// items, asking 0x141b10f40 for the larger capacity only when needed.
void AllocateSufficient_Actor(HeapArrayForResize* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&(*arArray), allocator, capacity, needed, 0x4);
    }
}
}   // namespace ns_AllocateSufficient_Actor

// @f4 0x1409b7020  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_CombatController {
// src: PC_PDB_2019 0x1409b7020


template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct CombatControllerScoreFunctor {
	int operator()(const BSTTuple<float, CombatController*>& arLeft, const BSTTuple<float, CombatController*>& arRight) const
	{
		if (arLeft.first > arRight.first)
			return -1;
		return arLeft.first < arRight.first;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<float, CombatController*>, CombatControllerScoreFunctor, BSTArrayHeapAllocator>(BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator>&, const CombatControllerScoreFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_CombatController

// @f4 0x1409b71d0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_CombatController {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive_CombatController(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_CombatController(SortedArray10* arArray, SortCompare10* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_CombatController(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0) {
            ArrayQuickSortRecursive_CombatController(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_CombatController

// @f4 0x1409b7260  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPointerHandle_Actor_BSUntypedPointerHandle {
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1409b7260
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPointerHandle_Actor_BSUntypedPointerHandle

// @f4 0x1409b7320  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BSPointerHandle_Actor_CombatTacticalUtilities {
// src: PC_PDB_2019 0x1409b7320


template <unsigned int T_BITS, unsigned int T_FLAGS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};


template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad14;
};

template <class T, class T_ALLOC>
class BSTArray : public T_ALLOC, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->pData)[auiIndex];
    }
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct SecondObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            int iRet = 0;
            if (arA.Second > arB.Second)
                iRet = 1;
            else if (arA.Second < arB.Second)
                iRet = -1;
            return iRet;
        }
    };

    template <class T1, class T2>
    struct SecondObjectReverseSortingFunctor : public SecondObjectSortingFunctor<T1, T2>
    {
        int operator()(const BSTTuple<T1, T2>& arA, const BSTTuple<T1, T2>& arB) const
        {
            return -SecondObjectSortingFunctor<T1, T2>::operator()(arA, arB);
        }
    };
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTTuple<ActorHandle, float> ActorFloatTuple;
typedef TupleUtils::SecondObjectReverseSortingFunctor<ActorHandle, float> ActorFloatReverseFunctor;

template <class T, class T_FUNCTOR, class T_ALLOC, class T_KEY>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, T_ALLOC>& arArray,
    const T_KEY& arValue,
    const T_FUNCTOR& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    ActorFloatTuple,
    ActorFloatReverseFunctor,
    BSScrapArrayAllocator,
    ActorFloatTuple>(
    const BSTArray<ActorFloatTuple, BSScrapArrayAllocator>& arArray,
    const ActorFloatTuple& arValue,
    const ActorFloatReverseFunctor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0)
    {
        uiFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu)
        {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp > 0)
            {
                iLow = iMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = iMid - 1;
            }
            else
            {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu)
            uiFound = static_cast<unsigned int>(iLow);
    }

    return uiFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BSPointerHandle_Actor_CombatTacticalUtilities

// @f4 0x1409b73b0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BSPointerHandle_Actor_CombatTacticalUtilities_2 {
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

namespace TupleUtils
{
    template <class A, class B>
    struct SecondObjectReverseSortingFunctor
    {
        int operator()(const BSTTuple<A, B>& a, const BSTTuple<A, B>& b) const
        {
            int r = 0;
            if (a.Second > b.Second)
                r = 1;
            else if (b.Second > a.Second)
                r = -1;
            return -r;
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
            { found = mid; foundExact = true; }
    }
    return low;
}

// src: PC_PDB_2019 0x1409b73b0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>>(const BSTArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>, BSScrapArrayAllocator>& arArray, const BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arKey, const TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BSPointerHandle_Actor_CombatTacticalUtilities_2

// @f4 0x1409b7460  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_295c099c {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A handle to an actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
class Unknown_Handle {
public:
    uint32_t uiHandle;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.
class Unknown_HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Handle* slot = static_cast<Unknown_Handle*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// An actor and a value.  src: PC_PDB_2019 (BSTTuple<BSPointerHandle<Actor>,float>)
struct Unknown_Tuple {
    Unknown_Handle first;
    float second;
};

// The lambda visited on every pair: copies its actor handle into an array.
struct Unknown_Lambda {
    Unknown_HandleArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown_Tuple& item) const
    {
        pArray->Add(item.first);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Tuple* item) : item(item) {}
    Unknown_Tuple*& Get() { return item; }
    Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Tuple* item;
};

// A BSScrapArray<BSTTuple<BSPointerHandle<Actor>, float> >.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Tuple*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Tuple*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x1409b7460
    BSContainer::ForEachResult BSTArray_ForEach_lambda_295c099c(const Unknown_Lambda& functor);
};

BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_295c099c(const Unknown_Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown_Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_295c099c

// @f4 0x1409b7520  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_CombatController {
struct Entry
{
    void* key;                  // 0x00
    void* object;               // 0x08
};

struct ItemArray
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Context
{
    char pad00[0x40];
    void* pending;              // 0x40
};

void CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(void* object, Context* context);

// Visits each entry's object until the context has no pending item; returns 1 when all were visited.
int BSTArray_ForEach_CombatController(ItemArray* list, Context** functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities_2(it->object, *functor);
        result = (*functor)->pending == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CombatController

// @f4 0x1409b75d0  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_be87cff8 {
// addr: 0x1409b75d0
// src: RTTI, PC_PDB_2019 0x1409b75d0

class TESFileArray;
class TESForm {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot76();
    virtual void Slot77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool checkEssential) const throw();
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class BSHandleRefObject {
public:
    virtual void Method0();
    virtual void DeleteThis() throw();
    long refCount;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    bool IsInActiveCombat() const throw();
};
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t& handle, Actor*& actor) throw();
struct MemberLookup { Actor* raw; Actor* member; };
struct ActorHandle {
    uint32_t handle;
    Actor* get() const throw()
    {
        MemberLookup lookup;
        lookup.raw = 0;
        uint32_t copy = handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(copy, lookup.raw);
        lookup.member = lookup.raw;
        return lookup.member;
    }
};
class CombatCluster;
struct CombatMember {
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    CombatCluster* spCluster;
};
struct MemberArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    MemberArray TargetArray;
    MemberArray MemberArrayData;
    int CombatGroup_ForEachActiveMemberT_lambda_be87cff8(const void* functor, Actor* ignore) const;
};
int CombatTacticalUtilities_lambda_be87cff8_operator_call(const void* functor, Actor* actor) throw();

int CombatGroup::CombatGroup_ForEachActiveMemberT_lambda_be87cff8(const void* arFunctor, Actor* apIgnoreMember) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArrayData.base.size && result == 1; ++i) {
        Actor* spmember = ((CombatMember*)MemberArrayData.allocator.data)[i].hActor.get();
        if (spmember) {
            if (spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != apIgnoreMember)
                result = CombatTacticalUtilities_lambda_be87cff8_operator_call(arFunctor, spmember);
            BSHandleRefObject* ref = spmember;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_be87cff8

// @f4 0x1409b77e0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_9172fddc {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_cb2e72ea(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_cb2e72ea(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_9172fddc

// @f4 0x1409b7820  game/ai/combat/CombatBlackboard.inl:58
namespace ns_CombatBlackboard_Get_CombatSuppressiveFireBehavior {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arData) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b7820
template <>
bool CombatBlackboard::Get<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior*& arData) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uiOffset = 0xffffffff;
    if (Map.m_table.GetAt(&arKey, uiOffset) && !(uiOffset & 0xf0000000))
        arData = *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset);
    const bool bresult = !(uiOffset & 0xf0000000);
    lock.Release();
    return bresult;
}
}   // namespace ns_CombatBlackboard_Get_CombatSuppressiveFireBehavior

// @f4 0x1409b7970  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed) throw();

struct HandlerEntry {
    uint32_t key;
    void* handler;
    HandlerEntry* next;
};

struct CombatEventSource {
    char pad00[0xc];
    uint32_t Map_uiSize;
    char pad10[8];
    HandlerEntry* Map_pTerminator;
    char pad20[8];
    HandlerEntry* Map_pTable;
    BSSpinLock lock;

    bool Get(const uint32_t& key, void*& handler)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        HandlerEntry* result = 0;
        if (Map_pTable) {
            HandlerEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        bool found = result != 0;
        if (found) {
            handler = result->handler;
        }
        return found;
    }
    bool IsRegistered(void* arg);
};

bool IsInArray_CombatDelegateBase(void* handler, void* arg) throw();

// Looks up the handler registered for the current key under the table's lock and passes it the argument.
bool CombatEventSource::IsRegistered(void* arDelegate)
{
    BSAutoLock guard(&lock);
    bool handled = false;
    uint32_t key = CombatEventT_CombatSuppressiveFireRequest_uiEventID;
    void* handler;
    if (Get(key, handler)) {
        handled = IsInArray_CombatDelegateBase(handler, arDelegate);
    }
    return handled;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatSuppressiveFireRequest_CombatTacticalUtilities

// @f4 0x1409b7b50  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatTacticalUtilities {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_CombatTacticalUtilities(ResultSource* apLoadGameBuffer, ResultValue** arpCombatObject)
{
    *arpCombatObject = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatObjectT_Load_CombatTacticalUtilities

// @f4 0x1409b7b70  game/ai/combat/CombatBlackboard.inl:414
namespace ns_CombatBlackboardUtilities_LoadObject_CombatSuppressiveFireBehavior {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatBlackboardUtilities_LoadObject_CombatSuppressiveFireBehavior(ResultSource* apLoadGameBuffer, ResultValue** arObject)
{
    *arObject = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_CombatSuppressiveFireBehavior

// @f4 0x1409b7bb0  game/ai/combat/CombatController.h:225
namespace ns_CombatController_NotifyGroupMembers_CombatSuppressiveFireRequest {
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct UnlockGuard {
    explicit UnlockGuard(BSSpinLock* l)
        : target(l->owningThread == GetCurrentThreadId() ? l : 0) {
        if (target) {
            target->Unlock();
        }
    }
    ~UnlockGuard() {
        if (target) {
            target->Lock();
        }
    }
    BSSpinLock* target;
};

struct CombatController {
    uint8_t unk00[0x30];
    BSSpinLock lock;
    uint8_t unk38[8];
    CombatGroup* pCombatGroup;
};

extern "C" void CombatGroup_NotifyMembers_CombatSuppressiveFireRequest(void* p, void* a, void* b);

void CombatController_NotifyGroupMembers_CombatSuppressiveFireRequest(CombatController* self, void* arEvent, void* apIgnoreMember) {
    UnlockGuard guard(&self->lock);
    CombatGroup_NotifyMembers_CombatSuppressiveFireRequest(self->pCombatGroup, arEvent, apIgnoreMember);
}
}   // namespace ns_CombatController_NotifyGroupMembers_CombatSuppressiveFireRequest

// @f4 0x1409b8020  game/ai/combat/CombatGroup.h:582
namespace ns_CombatGroup_NotifyMembers_CombatSuppressiveFireRequest {
struct NiPointerActor;

extern "C" {
void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointerActor* outActor);
void CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities(void* controller, const void* event);
}

struct Actor;

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct NiRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    NiRefObject refObject;
    char pad1[0x2F8];
    CombatController* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x1409b8020
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                CombatEventSource_NotifyInternal_CombatSuppressiveFireRequest_CombatTacticalUtilities(pCombatController, &arEvent);
            NiRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace ns_CombatGroup_NotifyMembers_CombatSuppressiveFireRequest

// @f4 0x1409b80e0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_CombatController {
uint32_t ArrayPartitionRecursive_CombatController(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_CombatController(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_CombatController(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_CombatController(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_CombatController(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_CombatController(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_CombatController

// @f4 0x1409b8160  game/ai/combat/CombatBlackboard.inl:126
namespace ns_CombatBlackboard_Remove_CombatSuppressiveFireBehavior {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b8160
template <>
void CombatBlackboard::Remove<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Remove_CombatSuppressiveFireBehavior

// @f4 0x1409b82e0  game/ai/combat/CombatBlackboard.inl:38
namespace ns_CombatBlackboard_Set_CombatSuppressiveFireBehavior {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b82e0
template <>
void CombatBlackboard::Set<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior* const& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace ns_CombatBlackboard_Set_CombatSuppressiveFireBehavior

// @f4 0x1409b84d0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_SecondObjectReverseSortingFunctor {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_SecondObjectReverseSortingFunctor(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_Actor(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_SecondObjectReverseSortingFunctor(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_SecondObjectReverseSortingFunctor(arArray, arValue);
    if (index != -1)
        BSTArray_Insert_Actor(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_SecondObjectReverseSortingFunctor

// @f4 0x1409b8510  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatSuppressiveFireBehavior_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatSuppressiveFireBehavior;
extern char AutoRegisterCombatObject_CombatSuppressiveFireBehavior_vftable;
extern unsigned int CombatSuppressiveFireBehavior_GetClassType_uiclassType;
extern unsigned int CombatSuppressiveFireBehavior_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatSuppressiveFireBehavior_ctor(Registrant* object)
{
    if ((CombatSuppressiveFireBehavior_GetClassType_local_static_guard & 1) == 0) {
        CombatSuppressiveFireBehavior_GetClassType_local_static_guard |= 1;
        CombatSuppressiveFireBehavior_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatSuppressiveFireBehavior");
    }
    unsigned int handle;
    unsigned int id = CombatSuppressiveFireBehavior_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatSuppressiveFireBehavior;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatSuppressiveFireBehavior_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatSuppressiveFireBehavior_ctor

// @f4 0x1409b8600  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatSuppressiveFireBehavior {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatSuppressiveFireBehavior;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase > {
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
class AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatSuppressiveFireBehavior

// @f4 0x1409b8650  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatSuppressiveFireBehavior {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatSuppressiveFireBehavior;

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
AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatSuppressiveFireBehavior

// @f4 0x1409b86a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_BGSExplosion_float_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_BGSExplosion_float_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_BGSExplosion_float_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSExplosion_float_ctor

// @f4 0x1409b86d0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_Actor_float {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_Actor_float();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_Actor_float()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_Actor_float

// @f4 0x1409b8700  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_ctor

// @f4 0x1409b8720  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_ctor

// @f4 0x1409b8750  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Actor_float {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_Actor_float();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_Actor_float()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_Actor_float

// @f4 0x1409b8810  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_CombatSuppressiveFireBehavior_ctor {
extern void* CombatBlackboardKey_CombatSuppressiveFireBehavior_vftable[];  // the vtable of CombatBlackboardKey<CombatSuppressiveFireBehavior*> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>), seen as its vtable.
struct CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // registers the key

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* CombatBlackboardKey_CombatSuppressiveFireBehavior_ctor(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_CombatSuppressiveFireBehavior_vftable;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_CombatSuppressiveFireBehavior_ctor

// @f4 0x1409b8880  game/ai/combat/CombatBlackboard.h:54
namespace ns_CombatBlackboardMember_ctor_CombatSuppressiveFireBehavior {
extern char CombatBlackboardMember_vftable_CombatSuppressiveFireBehavior;

void CombatBlackboardMemberBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBlackboardMember_ctor_CombatSuppressiveFireBehavior(VtableObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_vftable_CombatSuppressiveFireBehavior;
    return object;
}
}   // namespace ns_CombatBlackboardMember_ctor_CombatSuppressiveFireBehavior

// @f4 0x1409b88f0  game/ai/combat/CombatEvent.h:103
namespace ns_CombatAutoUnlockSpinlock_ctor {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

struct CombatAutoUnlockSpinlock
{
    BSSpinLock* pSpinLock;
    CombatAutoUnlockSpinlock* CombatAutoUnlockSpinlock_ctor(BSSpinLock* l);
};

CombatAutoUnlockSpinlock* CombatAutoUnlockSpinlock::CombatAutoUnlockSpinlock_ctor(BSSpinLock* arSpinLock)
{
    BSSpinLock* p = (arSpinLock->owningThread == GetCurrentThreadId()) ? arSpinLock : 0;
    pSpinLock = p;
    if (p)
    {
        uint32_t expected = p->lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            p->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p->lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&p->lockCount);
        }
    }
    return this;
}
}   // namespace ns_CombatAutoUnlockSpinlock_ctor

// @f4 0x1409b89c0
namespace ns_BSScrapArray_BSTTuple_BGSExplosion_float_dtor {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_BGSExplosion_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSExplosionFloatArrayScrap::BSScrapArray_BSTTuple_BGSExplosion_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSExplosion_float_dtor

// @f4 0x1409b89f0
namespace ns_BSScrapArray_dtor_Actor {
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_Actor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap::BSScrapArray_dtor_Actor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_Actor

// @f4 0x1409b8a20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_dtor

// @f4 0x1409b8a50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_Actor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_Actor_float();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_Actor_float()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_Actor

// @f4 0x1409b8c60
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatSuppressiveFireBehavior {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatSuppressiveFireBehavior(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatSuppressiveFireBehavior

// @f4 0x1409b8cb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatSuppressiveFireBehavior {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatSuppressiveFireBehavior(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatSuppressiveFireBehavior

// @f4 0x1409b8d00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatSuppressiveFireBehavior {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatSuppressiveFireBehavior(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatSuppressiveFireBehavior

// @f4 0x1409b8d50

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatSuppressiveFireBehavior_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1409b8da0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardKey_CombatSuppressiveFireBehavior_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1409b8e00
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatSuppressiveFireBehavior {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBlackboardMemberBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBlackboardMember_scalar_deleting_dtor_CombatSuppressiveFireBehavior(void* apArg1, int apArg2)
{
    CombatBlackboardMemberBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_CombatSuppressiveFireBehavior

// @f4 0x1409b8e60
namespace ns_CombatSuppressiveFireBehavior_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class CombatSuppressiveFireBehavior
{
public:
    virtual ~CombatSuppressiveFireBehavior();
    CombatSuppressiveFireBehavior* CombatSuppressiveFireBehavior_scalar_deleting_dtor(uint32_t deletionFlags);
};

void CombatSuppressiveFireBehavior_ClearSuppressor(CombatSuppressiveFireBehavior* behavior);
void CombatObjectBase_dtor(CombatSuppressiveFireBehavior* behavior);

inline CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior()
{
    CombatSuppressiveFireBehavior_ClearSuppressor(this);
    CombatObjectBase_dtor(this);
}

CombatSuppressiveFireBehavior* CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior_scalar_deleting_dtor(
    uint32_t deletionFlags)
{
    this->CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatSuppressiveFireBehavior_scalar_deleting_dtor

// @f4 0x1409b8f10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_Clear

// @f4 0x1409b8f40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_Actor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_BSPointerHandle_Actor(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_BSPointerHandle_Actor(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_Actor

// @f4 0x1409b8f70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatSuppressiveFireBehavior_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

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

// Fires at where a target hides.  src: RTTI (vtable name); layout src: reasoned
class CombatSuppressiveFireBehavior : public CombatObjectBase {
public:
    CombatSuppressiveFireBehavior()
    {
    }
    ~CombatSuppressiveFireBehavior();

    uint8_t unknown10[0xc];
    Counter shots;
    Counter hits;
    AITimer time;
    uint32_t eType;
    Counter state;
    uint32_t unknown34;
};

// Allocates and constructs a new CombatSuppressiveFireBehavior.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x38, 0, false);  // sizeof(CombatSuppressiveFireBehavior)
    return memory ? new (memory) CombatSuppressiveFireBehavior : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatSuppressiveFireBehavior_CombatObjectBase_Create

// @f4 0x1409b8ff0  game/ai/combat/CombatBlackboard.h:58
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_CombatTacticalUtilities(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}

// @f4 0x1409b9000  game/ai/combat/CombatBlackboard.h:57
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts a null
// pointer in the slot when there is one (placement new).
void CombatBlackboardMember_CreateObject_CombatTacticalUtilities_2(void* owner, void** slot)
{
    new (slot) void*(0);
}

// @f4 0x1409b9010  bssystem/bstcreatefactory.h:111
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatSuppressiveFireBehavior_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatSuppressiveFireBehavior_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}

// @f4 0x1409b9030  game/ai/combat/CombatBlackboard.h:59
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject_CombatSuppressiveFireBehavior()
{
}

// @f4 0x1409b9040  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_BGSExplosion_float_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x1409b9050  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BSPointerHandle_Actor()
{
}

// @f4 0x1409b9060  game/ai/combat/CombatTacticalUtilities.h:66
namespace ns_CombatSuppressiveFireBehavior_GetClassType {
extern uint32_t CombatSuppressiveFireBehavior_GetClassType_local_static_guard;
extern const char str_CombatSuppressiveFireBehavior[];
extern uint32_t CombatSuppressiveFireBehavior_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatSuppressiveFireBehavior_GetClassType()
{
    if ((CombatSuppressiveFireBehavior_GetClassType_local_static_guard & 1) == 0) {
        CombatSuppressiveFireBehavior_GetClassType_local_static_guard |= 1;
        CombatSuppressiveFireBehavior_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatSuppressiveFireBehavior);
    }
    return CombatSuppressiveFireBehavior_GetClassType_uiclassType;
}
}   // namespace ns_CombatSuppressiveFireBehavior_GetClassType

// @f4 0x1409b90b0  game/ai/combat/CombatBlackboard.h:56
// src: reasoned — constant 8
int CombatBlackboardMember_GetObjectSize_CombatSuppressiveFireBehavior()
{
    return 8;
}

// @f4 0x1409b90c0  game/ai/Actor.h:798
namespace ns_Actor_GetSearchingInCombat {
struct Actor {
    char m_pad_0x0[0x2d0];
    unsigned m_uFlags;
    unsigned GetSearchingInCombat();
};

unsigned Actor::GetSearchingInCombat() { return (m_uFlags >> 14) & 1; }
}   // namespace ns_Actor_GetSearchingInCombat

// @f4 0x1409b90d0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_Actor {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert


// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat
{
    ActorHandle first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray
{
    bool BSTArray_Insert_Actor(uint32_t aiIndex, const HandleFloat& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray::BSTArray_Insert_Actor(uint32_t aiIndex, const HandleFloat& aValue)
{
    bool inserted = InsertUninit(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat));
    if (inserted)
        new (&static_cast<HandleFloat*>(data)[aiIndex]) HandleFloat(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_Actor

// @f4 0x1409b9150  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_Actor {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_Actor(ScrapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x8);
}
}   // namespace ns_BSTArray_InsertUninitialized_Actor

// @f4 0x1409b9190  game/ai/combat/CombatBlackboard.inl:488
void* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(void* object);  // what the object gives

// src: reasoned name (the first parameter is the unused owner). Stores what the object gives in the result.
void CombatBlackboardMember_LoadObject_CombatSuppressiveFireBehavior(void* owner, void* object, void** result)
{
    *result = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(object);
}

// @f4 0x1409b91b0  game/ai/combat/CombatBlackboard.inl:470
void CombatBlackboardUtilities_MergeObjects_CombatTacticalUtilities(void* first, void* second);  // the call

// src: reasoned name. Calls 0x1409b91c0 with what both handles hold (the owner is unused).
void CombatBlackboardMember_MergeObjects_CombatSuppressiveFireBehavior(void* owner, void* const* first, void* const* second)
{
    CombatBlackboardUtilities_MergeObjects_CombatTacticalUtilities(*first, *second);
}

// @f4 0x1409b91c0  game/ai/combat/CombatBlackboard.inl:417
// src: reasoned name (variadic callback stub that always fails)
bool AlwaysFalseVariadic(...)
{
    return false;
}

// @f4 0x1409b91e0  bscore/BSTArray.inl:367
// src: reasoned name. An object with a uint32_t field at +0x8.
struct FieldHolder_u32_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t BSTArray_QAllocSize_Actor(const FieldHolder_u32_8* holder)
{
    return holder->field;
}

// @f4 0x1409b91f0  game/ai/combat/CombatController.h:122
// src: reasoned name. An object with a void* field at +0x60.
struct FieldHolder_ptr_60 {
    char unk00[0x60];
    void* field;  // 60
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBehaviorController(const FieldHolder_ptr_60* holder)
{
    return holder->field;
}

// @f4 0x1409b9200  shared/tesforms/character/BGSAttractionRule.h:62
// src: reasoned name. An object with a uint8_t field at +0x2d.
struct FieldHolder_u8_2d {
    char unk00[0x2d];
    uint8_t field;  // 2d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t BGSAttractionRule_QCombatTarget(const FieldHolder_u8_2d* holder)
{
    return holder->field;
}

// @f4 0x1409b9210  game/ai/combat/CombatTacticalUtilities.h:43
bool CombatSuppressiveFireBehavior_QFlag(unsigned* flags, uint32_t mask)
{
    return (flags[12] & mask) != 0;
}

// @f4 0x1409b9220  game/ai/combat/CombatTacticalUtilities.h:51
namespace ns_CombatSuppressiveFireBehavior_QRequester {
// CombatSuppressiveFireBehavior_QRequester: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatSuppressiveFireBehavior {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t hRequester;  // 20

    Handle CombatSuppressiveFireBehavior_QRequester();
};

Handle CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior_QRequester()
{
    return Handle(hRequester);
}
}   // namespace ns_CombatSuppressiveFireBehavior_QRequester

// @f4 0x1409b9230  game/ai/combat/CombatTacticalUtilities.h:91
// src: reasoned name. An owner with an embedded member at +0x40.
struct MemberOwner40 {
    char unk00[0x40];
    char member[1];  // 40
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatSuppressiveFireRequest_QSuppressiveFireBehavior(MemberOwner40* owner)
{
    return owner->member;
}

// @f4 0x1409b9240  game/ai/combat/CombatTacticalUtilities.h:50
namespace ns_CombatSuppressiveFireBehavior_QSuppressor {
// CombatSuppressiveFireBehavior_QSuppressor: returns the 32-bit handle at +0x1C by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatSuppressiveFireBehavior {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t ThreatLocation_z;  // 18
    uint32_t hSuppressor;  // 1C

    Handle CombatSuppressiveFireBehavior_QSuppressor();
};

Handle CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior_QSuppressor()
{
    return Handle(hSuppressor);
}
}   // namespace ns_CombatSuppressiveFireBehavior_QSuppressor

// @f4 0x1409b9250  game/ai/combat/CombatTacticalUtilities.h:101
// Returns the object itself so callers can use the instance as the result.
struct PlacedObject;

PlacedObject* CombatSuppressiveFireRequest_QSuppressorArray(PlacedObject* object)
{
    return object;
}

// @f4 0x1409b9260  game/ai/combat/CombatTacticalUtilities.h:60
// src: reasoned name. An object with a uint32_t field at +0x2c.
struct FieldHolder_u32_2c {
    char unk00[0x2c];
    uint32_t field;  // 2c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatSuppressiveFireBehavior_QType(const FieldHolder_u32_2c* holder)
{
    return holder->field;
}

// @f4 0x1409b9270  game/ai/combat/CombatTacticalUtilities.h:57
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x1c];
    uint32_t first;  // 1c
    uint32_t second;  // 20
};

// src: reasoned name. Whether the two counts differ.
bool CombatSuppressiveFireBehavior_QUseDialogue(const Record* record)
{
    return record->first != record->second;
}

// @f4 0x1409b9280  game/ai/combat/CombatBlackboard.inl:479
void CombatObjectT_Save_CombatSharedObject(void* first, void* second);  // the call

// src: reasoned name. Calls 0x14108bd10 with the first argument and what the handle holds (the owner is unused).
void CombatBlackboardMember_SaveObject_CombatSuppressiveFireBehavior(void* owner, void* first, void* const* second)
{
    CombatObjectT_Save_CombatSharedObject(first, *second);
}

// @f4 0x1409b9290  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_Actor {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_Actor(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_Actor(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_SetAllocSize_Actor

// @f4 0x1409b92f0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_BSTTuple_float_CombatController_BSTArrayHeapAllocator_Swap

// @f4 0x1409b9330  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_CombatController_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_float_CombatController_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_CombatController_16_Swap

// @f4 0x142a73270  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities

// @f4 0x142a732a0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatTacticalUtilities()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a732b0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities);
}

// @f4 0x142a732c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities

// @f4 0x142a732d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities

// @f4 0x142a732e0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatTacticalUtilities {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

void init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatTacticalUtilities()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatSuppressiveFireRequest_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatTacticalUtilities

// @f4 0x142a73300  game/ai/combat/CombatTacticalUtilities.cpp:60
namespace ns_init_CombatSuppressiveFireBehaviorKey {
extern KeyObject CombatSuppressiveFireBehaviorKey;
extern char CombatBlackboardKey_CombatSuppressiveFireBehavior_vftable;
extern char str_SuppressiveFireBehavior;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatSuppressiveFireBehaviorKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatSuppressiveFireBehaviorKey() {
    CombatBlackboardMemberBase_ctor(&CombatSuppressiveFireBehaviorKey, &str_SuppressiveFireBehavior);
    CombatSuppressiveFireBehaviorKey.vtable = &CombatBlackboardKey_CombatSuppressiveFireBehavior_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatSuppressiveFireBehaviorKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatSuppressiveFireBehaviorKey);
}
}   // namespace ns_init_CombatSuppressiveFireBehaviorKey

// @f4 0x142a73380  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatTacticalUtilities {
extern float DEG_1_CombatTacticalUtilities;
extern float real_41700000;
extern float DEG_15_CombatTacticalUtilities;

void init_DEG_15_CombatTacticalUtilities()
{
	DEG_15_CombatTacticalUtilities = real_41700000 * DEG_1_CombatTacticalUtilities;
}
}   // namespace ns_init_DEG_15_CombatTacticalUtilities

// @f4 0x142a733a0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatTacticalUtilities {
extern float DEG_1_CombatTacticalUtilities;
extern float real_43340000;
extern float DEG_180_CombatTacticalUtilities;

void init_DEG_180_CombatTacticalUtilities()
{
	DEG_180_CombatTacticalUtilities = real_43340000 * DEG_1_CombatTacticalUtilities;
}
}   // namespace ns_init_DEG_180_CombatTacticalUtilities

// @f4 0x142a733c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatTacticalUtilities {
extern float DEG_TO_RAD_CombatTacticalUtilities;
extern float DEG_1_CombatTacticalUtilities;

void init_DEG_1_CombatTacticalUtilities()
{
    DEG_1_CombatTacticalUtilities = DEG_TO_RAD_CombatTacticalUtilities;
}
}   // namespace ns_init_DEG_1_CombatTacticalUtilities

// @f4 0x142a733e0  bscore/bscoremath.h:58
extern float DEG_1_CombatTacticalUtilities;
extern float real_43b40000;
extern float DEG_360_CombatTacticalUtilities;

void init_DEG_360_CombatTacticalUtilities()
{
	DEG_360_CombatTacticalUtilities = real_43b40000 * DEG_1_CombatTacticalUtilities;
}

// @f4 0x142a73400  bscore/bscoremath.h:49
namespace ns_init_DEG_45_CombatTacticalUtilities {
extern float DEG_1_CombatTacticalUtilities;
extern float real_42340000;
extern float DEG_45_CombatTacticalUtilities;

void init_DEG_45_CombatTacticalUtilities()
{
	DEG_45_CombatTacticalUtilities = real_42340000 * DEG_1_CombatTacticalUtilities;
}
}   // namespace ns_init_DEG_45_CombatTacticalUtilities

// @f4 0x142a73420  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatTacticalUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatTacticalUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatTacticalUtilities, 0);
}

// @f4 0x142a73430  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTacticalUtilities {
extern float fHk2BSScaleSC_CombatTacticalUtilities;
extern float fBS2HkScaleSC_CombatTacticalUtilities;

float init_bhkConvert_fBS2HkScaleSC_CombatTacticalUtilities()
{
    fBS2HkScaleSC_CombatTacticalUtilities = 1.0f / fHk2BSScaleSC_CombatTacticalUtilities;
    return 1.0f / fHk2BSScaleSC_CombatTacticalUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatTacticalUtilities

// @f4 0x142a73450  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTacticalUtilities {
extern float DEG_15_CombatTacticalUtilities;
extern float fMaxAngleToConsiderForwardC_CombatTacticalUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTacticalUtilities()
{
    fMaxAngleToConsiderForwardC_CombatTacticalUtilities = DEG_15_CombatTacticalUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatTacticalUtilities

// @f4 0x142a73470  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatTacticalUtilities {
extern float DEG_1_CombatTacticalUtilities;
extern float fSmallAngleS_CombatTacticalUtilities;

void init_Movement_Constants_fSmallAngleS_CombatTacticalUtilities()
{
    fSmallAngleS_CombatTacticalUtilities = DEG_1_CombatTacticalUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatTacticalUtilities

// @f4 0x142a73490  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTacticalUtilities {
extern float DEG_1_CombatTacticalUtilities;
extern float fSmallAngleSpeedS_CombatTacticalUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatTacticalUtilities()
{
    fSmallAngleSpeedS_CombatTacticalUtilities = DEG_1_CombatTacticalUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatTacticalUtilities

// @f4 0x142a734b0  game/ai/combat/CombatTacticalUtilities.cpp:65
namespace ns_init_registerCombatSuppressiveFireBehavior {
extern unsigned char registerCombatSuppressiveFireBehavior[];
void AutoRegisterCombatObject_CombatSuppressiveFireBehavior_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatSuppressiveFireBehavior();

void init_registerCombatSuppressiveFireBehavior()
{
    AutoRegisterCombatObject_CombatSuppressiveFireBehavior_ctor(registerCombatSuppressiveFireBehavior);
    atexit_atonexit(atexit_registerCombatSuppressiveFireBehavior);
}
}   // namespace ns_init_registerCombatSuppressiveFireBehavior

// @f4 0x142a734d0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatTacticalUtilities;
extern float vBS2HkScaleSC_CombatTacticalUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatTacticalUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatTacticalUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatTacticalUtilities()
{
	vBS2HkScaleSC_CombatTacticalUtilities = fBS2HkScaleSC_CombatTacticalUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatTacticalUtilities = fBS2HkScaleSC_CombatTacticalUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatTacticalUtilities = fBS2HkScaleSC_CombatTacticalUtilities;
}

// @f4 0x142a73500  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTacticalUtilities {
extern float fHk2BSScaleSC_CombatTacticalUtilities;
extern float vHk2BSScaleSC_CombatTacticalUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatTacticalUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatTacticalUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatTacticalUtilities()
{
	vHk2BSScaleSC_CombatTacticalUtilities = fHk2BSScaleSC_CombatTacticalUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatTacticalUtilities = fHk2BSScaleSC_CombatTacticalUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatTacticalUtilities = fHk2BSScaleSC_CombatTacticalUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatTacticalUtilities

// @f4 0x142bc5dc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(BSTSingletonSDMBase_pinstanceS_Pathing);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTacticalUtilities

// @f4 0x142bc5e20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatTacticalUtilities

// @f4 0x142bc5e30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatTacticalUtilities

// @f4 0x142bc5e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatTacticalUtilities

// @f4 0x142bc5e50
namespace ns_atexit_CombatSuppressiveFireBehaviorKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatSuppressiveFireBehaviorKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatSuppressiveFireBehaviorKey() { CombatBlackboardMemberBase_dtor(&CombatSuppressiveFireBehaviorKey); }
}   // namespace ns_atexit_CombatSuppressiveFireBehaviorKey

// @f4 0x142bc5e60
namespace ns_atexit_registerCombatSuppressiveFireBehavior {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatSuppressiveFireBehavior;

void atexit_registerCombatSuppressiveFireBehavior()
{
    registerCombatSuppressiveFireBehavior = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatSuppressiveFireBehavior
