// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSPathingStreamRead.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/CombatPathingGoalPolicySearchWander.h"
#include "shared/CombatPathBuilder.h"
#include "shared/AStarNode.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatCoveredPath.h"
#include "shared/OwnedObject.h"
#include "shared/Handler.h"
#include "types/BSPathingLOSMap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatSearchLocation.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BSPathingLOSGridMap.h"

// @f4 0x1411960d0  game/ai/combat/CombatBehaviorSearch.cpp:163
namespace ns_CombatBehaviorContextSearch_FindSearchLocation {
class CombatSearchLocation;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t pSinksA_pBuffer;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pPendingRegistersA_pBuffer;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t pPendingUnregistersA_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t pParentCell;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t data_pObjectReference;                     // e0
    uint64_t unke8;                     // e8
    uint64_t pLoadedData;                     // f0
    uint64_t pInventoryList;                     // f8
    uint64_t spExtraList_pPtr;                    // 100
    uint64_t unk108;                    // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x14102d2e0
    bool FindSearchLocation(Actor* apActor, uint32_t auiPriority, CombatSearchLocation& arSearchLocation,
        float afMinTime, float afMaxTime) const;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatGroup* pCombatGroup;          // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;
extern float fCombatSearchCheckInterruptDelayTime_uValue_str;
extern float fCombatSearchCheckInterruptUpdateTime_uValue_str;

// src: PC_PDB_2019 (AITimer)


// src: PC_PDB_2019 (CombatBehaviorContextSearch; 0x30 bytes)
class CombatBehaviorContextSearch
{
public:
    bool FindSearchLocation(CombatSearchLocation& arSearchLocation);

    uint64_t spCoverLocation;           // 00
    uint64_t unk8;                      // 08
    uint64_t unk10;                     // 10
    uint64_t InvestigateLocation_pSpace;                     // 18
    AITimer CheckInterruptTimer;        // 20
    AITimeStamp fCurrentSearchStartTimeStamp;   // 28
    uint32_t uiCurrentSearchPriority;   // 2c
};

// src: PC_PDB_2019 0x1411960d0
bool CombatBehaviorContextSearch::FindSearchLocation(CombatSearchLocation& arSearchLocation)
{
    bool bFound = false;
    if (AITimer_fTimer - CheckInterruptTimer.fStartTime >= CheckInterruptTimer.fTargetTime) {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup;
        float fMinTime;
        if (CheckInterruptTimer.fStartTime - fCombatSearchCheckInterruptDelayTime_uValue_str > fCurrentSearchStartTimeStamp.fTimeStamp)
            fMinTime = CheckInterruptTimer.fStartTime - fCombatSearchCheckInterruptDelayTime_uValue_str;
        else
            fMinTime = fCurrentSearchStartTimeStamp.fTimeStamp;
        bFound = pGroup->FindSearchLocation(spattacker.GetPointer(), uiCurrentSearchPriority, arSearchLocation,
            fMinTime, AITimer_fTimer - fCombatSearchCheckInterruptDelayTime_uValue_str);
        float fUpdateTime = fCombatSearchCheckInterruptUpdateTime_uValue_str;
        CheckInterruptTimer.fStartTime = AITimer_fTimer;
        CheckInterruptTimer.fTargetTime = fUpdateTime;
    }
    return bFound;
}
}   // namespace ns_CombatBehaviorContextSearch_FindSearchLocation

// @f4 0x1411963a0  game/ai/combat/CombatBehaviorSearch.cpp:379
namespace ns_CombatBehaviorSearch_Enter {
class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const NiPoint3 NiPoint3_ZERO;
class BGSWorldLocation {
public:
  BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
  NiPoint3 Point;
  TESForm *pSpace;
  float GetDistanceSquared(const BGSWorldLocation &) const;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  TESForm *GetSpace() const;
};
class TESRace {
public:
  char raceState[0x1a0];
  unsigned iFlags;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418 - sizeof(TESObjectREFR)];
  TESRace *pRace;
  ActorHandle GetActorHandle();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  explicit ActorRef(ActorHandle h) {
    ActorHandleManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorHandleManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else
      actor = source.direct;
  }
};
extern const float real_4c800000;
class CombatSearchLocation {
public:
  BGSWorldLocation WorldLoc;
  ActorHandle hActor;
  unsigned eType;
  float fTimeStamp, fRadius;
  unsigned Flags;
  CombatSearchLocation() : fTimeStamp(-FLT_MAX), Flags(0) {}
};
class CombatCluster;
struct CombatMember {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  unsigned Flags;
  CombatCluster* spCluster;
};
class BSPathingLOSGridMap {
public:
  char grid[0x80];
  long refs;
};
struct BSPathingLOSMap {
  char mapState[0x70];
  long refs;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  operator T *() const { return ptr; }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
};
struct CombatGroup {
  char groupState[0x20];
  CombatMember *members;
  unsigned memberCapacity, alignment, memberCount;
  char searchState[0xa0 - 0x34];
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spPathingLOSGridMap;
  char timers[0xbc - 0xa8];
  ActorHandle hSearchingMember;
  BGSWorldLocation SearchCenter;
  bool FindSearchLocation(Actor *, unsigned, CombatSearchLocation &, float,
                          float) const;
  void SetSearchingMember(Actor *);
};
struct CombatController {
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char inventoryState[0x68 - 0x48];
  ActorHandle hAttacker;
  char targetState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char executionState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
  void Restart();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
extern bool Actor_GetCurrentPathfindingGoal_NiPoint3(Actor *, NiPoint3 &);
extern char BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  BSTArray(const BSTArray &other);
  void Append(const T &point) {
    unsigned index;
    {
      struct {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor),
                               capacity, sizeof(T));
      functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    if (index != ~0u) {
      T *slot = static_cast<T *>(data) + index;
      if (slot) {
        slot->x = point.x;
        slot->y = point.y;
        slot->z = point.z;
      }
    }
  }
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicySearch {
public:
  CombatNavmeshSearch* pSearch;
  ActorHandle hActor;
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spLOSGridMap;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
  NiPoint3 SearchLocation, GoalLocation;
  BSPathingLOSMap *spLOSMap;
  CombatPathingGoalPolicySearch(
      const ActorHandle &,
      const BSTSmartPointer<BSPathingLOSGridMap,
                            BSTSmartPointerIntrusiveRefCount> &,
      const NiPoint3 &);
  ~CombatPathingGoalPolicySearch();
  CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch &g)
      : pSearch(g.pSearch), hActor(g.hActor), spLOSGridMap(g.spLOSGridMap),
        IgnoreLocationArray(g.IgnoreLocationArray), spLOSMap(g.spLOSMap) {
    SearchLocation.x = g.SearchLocation.x;
    SearchLocation.y = g.SearchLocation.y;
    SearchLocation.z = g.SearchLocation.z;
    GoalLocation.x = g.GoalLocation.x;
    GoalLocation.y = g.GoalLocation.y;
    GoalLocation.z = g.GoalLocation.z;
    if (spLOSMap)
      _InterlockedIncrement(&spLOSMap->refs);
  }
};
class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refs;
};
template <class T> struct RequestPointer {
  T *ptr;
  RequestPointer(T *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refs);
  }
  ~RequestPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
};
class PathingLockData : public BSPathingLockData {
public:
  char state[0x48 - sizeof(BSPathingLockData)];
  PathingLockData(const unsigned *, bool);
};
class CombatSearchLockData : public PathingLockData {
public:
  CombatSearchLockData(ActorHandle handle)
      : PathingLockData(&handle.value, true) {}
};
struct BSPathingRequest {
  virtual ~BSPathingRequest();
  long refs;
};
extern void BSPathingRequest_SetActorLockData(BSPathingRequest *,
                          const RequestPointer<BSPathingLockData> &);
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetRequest();
};
class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard {
  CombatNavmeshSearch* search;
  CombatPathingRequest* request;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard() : search(0), request(0) {
    bBackwardSearch = false;
    bLargeActor = false;
    bCanWalk = true;
    bCanSwim = false;
    bCanFloat = false;
  }
};
struct CombatPathRequestGeneric {
  RequestPointer<BSPathingRequest> spRequest;
  CombatPathingGoalPolicySearch GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  CombatPathRequestGeneric(const CombatPathingGoalPolicySearch &g,
                           const CombatPathingSearchPolicyStandard &s)
      : GoalData(g), SearchData(s) {}
};
struct CombatPathDestinationNone {
  CombatPathDestinationNone() {}
};
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(Actor *, const CombatPathRequestGeneric &,
                                 const CombatPathDestinationNone &, __int64);
extern int CalculateSearchMovementSpeed();
extern float fCombatSearchFindPartnerDistance_uValue_str, fCombatSearchCheckDestinationTime_uValue_str, AITimer_fTimer;
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  struct {
    float fStartTime, fTargetTime;
  } CheckTimer;
  void Enter();
};
// src: PC_PDB_2019 0x1411963a0
void CombatBehaviorSearch::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  CombatGroup *group = CurrentController()->pCombatGroup;
  BGSWorldLocation attackerWorldLoc = spattacker.actor->GetWorldLocation();
  if (!group->spPathingLOSGridMap || attackerWorldLoc.GetDistanceSquared(
                                         group->SearchCenter) > real_4c800000) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (group->hSearchingMember.value) {
    CombatBehaviorController_pCurrentThread->Restart();
    return;
  }
  CombatSearchLocation searchLocation;
  group->FindSearchLocation(spattacker.actor, 1, searchLocation, -FLT_MAX,
                            FLT_MAX);
  TESForm *space = searchLocation.WorldLoc.pSpace;
  const NiPoint3 &center = space == spattacker.actor->GetSpace()
                               ? searchLocation.WorldLoc.Point
                               : NiPoint3_ZERO;
  CombatPathingGoalPolicySearch goalPolicy(spattacker.actor->GetActorHandle(),
                                           group->spPathingLOSGridMap, center);
  for (unsigned i = 0; i < group->memberCount; ++i) {
    ActorRef spmember(group->members[i].hActor);
    NiPoint3 goalLocation;
    if (spmember.actor && Actor_GetCurrentPathfindingGoal_NiPoint3(spmember.actor, goalLocation))
      goalPolicy.IgnoreLocationArray.Append(goalLocation);
  }
  unsigned __int64 flags = static_cast<__int64>(CalculateSearchMovementSpeed()) | 0x9800;

  flags = (flags & 0xffffffffffffULL) |
          static_cast<unsigned __int64>(static_cast<unsigned>(fCombatSearchFindPartnerDistance_uValue_str))
              << 48;
  CombatPath *path = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicySearch(
      spattacker.actor,
      CombatPathRequestGeneric(goalPolicy, CombatPathingSearchPolicyStandard()),
      CombatPathDestinationNone(), flags);
  spPath.Assign(path);
  BSPathingRequest_SetActorLockData(
      spPath.ptr->GetRequest(),
      !static_cast<bool>((spattacker.actor->pRace->iFlags >> 20) & 1)
          ? RequestPointer<BSPathingLockData>(
                new (MemoryManager::Instance().Allocate(
                    sizeof(CombatSearchLockData), 0, false))
                    CombatSearchLockData(CurrentController()->hAttacker))
          : RequestPointer<BSPathingLockData>());
  spPath.ptr->Start();
  group->SetSearchingMember(spattacker.actor);
  float interval = fCombatSearchCheckDestinationTime_uValue_str;
  CheckTimer.fStartTime = AITimer_fTimer;
  CheckTimer.fTargetTime = interval;
}
}   // namespace ns_CombatBehaviorSearch_Enter

// @f4 0x141198420  game/ai/combat/CombatBehaviorSearch.cpp:955
namespace ns_CombatBehaviorSearchLocation_LoadGame {



// src: PC_PDB_2019 (class name)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (class name)

// src: PC_PDB_2019 (class name)

// src: PC_PDB_2019 (class name)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    // src: PC_PDB_2019 0x14108b190
    static T* Load(LoadBuffer* buffer);
};




// Reads pathing data out of a save game buffer.  src: PC_PDB_2019 (class name)
class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    // src: PC_PDB_2019 0x140f3fa20
    PathingStreamLoadGame(BGSLoadGameBuffer* buffer);
    // src: PC_PDB_2019 0x140f3fa40
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* buffer;
};



typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectLoader;

// src: PC_PDB_2019 (class name)
class CombatBehaviorSearchLocation
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    NiPointer<CombatObject> object00;
    NiPointer<CombatObject> object08;
    NiPointer<CombatObject> object10;
    NiPointer<CombatObject> object18;
    NiPointer<CombatObject> object20;
    AITimer timer;
    CombatSearchLocation searchLocation;
    BSPathingLocation pathingLocation;
};

// Restores the referenced combat objects, the timer, the search location and the pathing location.
// src: PC_PDB_2019 0x141198420
void CombatBehaviorSearchLocation::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    object00 = CombatObjectLoader::Load(apLoadGameBuffer);
    object08 = CombatObjectLoader::Load(apLoadGameBuffer);
    object10 = CombatObjectLoader::Load(apLoadGameBuffer);
    object18 = CombatObjectLoader::Load(apLoadGameBuffer);
    object20 = CombatObjectLoader::Load(apLoadGameBuffer);
    searchLocation.LoadGame(apLoadGameBuffer);
    timer.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    pathingLocation.Read(stream);
}
}   // namespace ns_CombatBehaviorSearchLocation_LoadGame

// @f4 0x141198620  game/ai/combat/CombatBehaviorSearch.cpp:993
namespace ns_CombatBehaviorSearchCenter_Enter {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer()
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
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
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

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

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern SettingT<GameSettingCollection> fCombatSearchCenterRadius;

class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +0x00
    TESForm* pSpace;  // +0x10
};

template <class T>
class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer
{
public:
    T* pPtr;
};

class CombatTarget;
class CombatMember;
class CombatGroupDetectionListener;
class CombatCluster;
class CombatBlackboard;
class BSPathingLOSGridMap;
class CombatSearchLocation;
class CombatSearchDoor;


// Members after SearchCenter are not used here.
class CombatGroup
{
public:
    unsigned int uiGroupID;                                  // +0x00
    unsigned int uiGroupNum;                                 // +0x04
    BSTArray<CombatTarget> TargetArray;                      // +0x08
    BSTArray<CombatMember> MemberArray;                      // +0x20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;  // +0x38
    BSTArray<NiPointer<CombatCluster> > ClusterArray;        // +0x40
    AITimer CombatStrengthTimer;                             // +0x58
    AITimer UpdateTimer;                                     // +0x60
    AITimer CombatMusicUpdateTimer;                          // +0x68
    AITimer StealthPointUpdateTimer;                         // +0x70
    CombatBlackboard* pCombatBlackboard;                     // +0x78
    float fMemberTotalHealth;                                // +0x80
    float fMemberWeightedDPS;                                // +0x84
    float fMemberCombatStrength;                             // +0x88
    float fTargetTotalHealth;                                // +0x8C
    float fTargetWeightedDPS;                                // +0x90
    float fTargetCombatStrength;                             // +0x94
    unsigned int uiSearchCount;                              // +0x98
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;  // +0xA0
    AITimer SearchUpdateTimer;                               // +0xA8
    AITimer SearchAreaUpdateTimer;                           // +0xB0
    AITimeStamp fSearchStartedTimeStamp;                     // +0xB8
    BSPointerHandle<Actor> hSearchingMember;                 // +0xBC
    BGSWorldLocation SearchCenter;                           // +0xC0
    float fSearchRadius;                                     // +0xD8
};

class BSNavmeshInfo;
class BSNavmesh;
class BSPathingCell;

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint) = 0;  // parameter names are guesses
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char acTraversalFlags, float afUnknown08, float afUnknown0C);
    virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short ausTriangle,
                            const NiPoint3& arTrianglePoint);

    float fUnknown08;              // +0x08 meaning unknown
    float fUnknown0C;              // +0x0C meaning unknown
    unsigned char cTraversalFlags; // +0x10 name is a guess
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;                                       // +0x00
    const BSNavmeshInfo* pNavMesh;                           // +0x10
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;        // +0x18
    BSTSmartPointer<BSPathingCell> spCell;                   // +0x20
    unsigned short usTriangle;                               // +0x28
    unsigned char uiFlags;                                   // +0x2A
    unsigned char uiClientData;                              // +0x2B
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;  // Pathing::pinstanceS

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);  // parameter names are guesses
};

class BGSLoadGameBuffer;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};

class CombatPathUtilities
{
public:
    // parameter names are guesses
    static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afRadius, CombatFlagsT<__int64> aParameters);
};

void NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* apThis, CombatPath* apPath);  // NiPointer<CombatPath>::operator=
bool CombatController_CheckMovement_BGSWorldLocation(CombatController* apController, const BGSWorldLocation& arLocation, float afUnknown);  // CombatController::CheckMovement
int CalculateSearchMovementSpeed();  // `anonymous namespace'::CalculateSearchMovementSpeed

class CombatBehaviorSearchAction : public CombatBehaviorAction
{
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +0x00
};

// src: PC_PDB_2019 0x141198620
void CombatBehaviorSearchCenter::Enter()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    BGSWorldLocation searchCenter;
    {
        CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup;
        searchCenter.Point.x = pGroup->SearchCenter.Point.x;
        searchCenter.Point.y = pGroup->SearchCenter.Point.y;
        searchCenter.Point.z = pGroup->SearchCenter.Point.z;
        searchCenter.pSpace = pGroup->SearchCenter.pSpace;
    }
    if (searchCenter.pSpace)
    {
        float fRadius = fCombatSearchCenterRadius.uValue.f;
        if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, searchCenter.Point) > fRadius * fRadius)
        {
            BSPathingLocation searchCenterPathingLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(searchCenter));
            FindTriangleForLocationTraversableFilter filter(spattacker.pPointer->GetTraversalFlags(), 0.0f, 64.0f);
            if (searchCenterPathingLocation.ResolveToClosestNavmeshAndTriangle(filter))
            {
                searchCenter.Point.x = searchCenterPathingLocation.Location.x;
                searchCenter.Point.y = searchCenterPathingLocation.Location.y;
                searchCenter.Point.z = searchCenterPathingLocation.Location.z;
                if (CombatController_CheckMovement_BGSWorldLocation(CombatBehaviorController_pCurrentThread->pController->pCombatController, searchCenter, 0.0f))
                {
                    NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities::CreatePath(spattacker.pPointer, searchCenter,
                                                                          fCombatSearchCenterRadius.uValue.f,
                                                                          CalculateSearchMovementSpeed() | 0x1800));
                    spPath->Start();
                }
            }
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorSearchCenter_Enter

// @f4 0x141198ce0  game/ai/combat/CombatBehaviorSearch.cpp:1102
namespace ns_CombatBehaviorSearchInvestigateDoor_Update {
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};
class Actor;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  char referenceState[160];
  NiPoint3 location;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  BSPointerHandle() { value = 0; }
  explicit BSPointerHandle(unsigned v) { value = v; }

  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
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
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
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

class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
class CombatGroup;
class CombatArea;
struct CombatState {
  char state[0x22];
  bool bTargetKnown;
};
struct CombatInventory {
  char equipment[0x1b0];
  float fRange, fMinRange;
};
struct CombatController {
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pInventory;
  char movementData[0x10];
  ActorHandle hAttacker, hTarget;
  char areaData[0x88];
  CombatArea *spCombatArea;
  char actorData[0x78];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &src) {
    if (src.handle.value) {
      ActorHandleManager::GetSmartPointer(src.handle, held);
      actor = held.ptr;
    } else
      actor = src.direct;
  }
};
class CombatObject {
public:
  virtual ~CombatObject();
  virtual void DeleteThis();
  long refs;
};
template <class T> struct CombatPointer {
  T *ptr;
  static void release(T *p) {
    if (p && !_InterlockedDecrement(&p->refs))
      p->DeleteThis();
  }
  void clear() {
    T *old = ptr;
    ptr = 0;
    release(old);
  }
  void reset() {
    if (ptr)
      clear();
  }
};
class CombatPath : public CombatObject {
public:
  virtual void Initialize();
  virtual void Clear();
  virtual void Reset();
  virtual void Update();
  virtual void End();
  virtual void StartPath();
  virtual void Pause();
  virtual bool GetDestination(BSPathingLocation &) const;
  unsigned hActor, eState, eLastState, eSpeed;
  AITimer RetryTimer, WaitTimer;
  bool Active() const { return eState >= 1 && eState <= 4; }
  bool Failed() const { return eState == 6; }
  void Stop();
};

extern void CombatGroup_FailedToInvestigateSearchDoor(CombatGroup *, TESObjectREFR *);
extern void CombatGroup_InvestigatedSearchDoor(CombatGroup *, TESObjectREFR *);
extern int Actor_GetCurrentProcessType(Actor const *);
extern void Actor_FadeOut(Actor *);
class CombatBehaviorSearchInvestigateDoor {
public:
  CombatPointer<CombatPath> spPath;
  RefHandle hSearchDoor;
  AITimer FadeTimer;
  void Update();
};
// src: PC_PDB_2019 0x141198ce0
void CombatBehaviorSearchInvestigateDoor::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->Failed()) {
      NiPointer<TESObjectREFR> spsearchDoor;
      RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
      if (spsearchDoor.ptr)
        CombatGroup_FailedToInvestigateSearchDoor(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      thread->SetFailed(true);
      thread->Ascend();
    } else if (!spPath.ptr->Active()) {
      spPath.reset();
    }
  } else {
    NiPointer<TESObjectREFR> spsearchDoor;
    RefManager::GetSmartPointer(hSearchDoor, spsearchDoor);
    if (spsearchDoor.ptr) {
      CombatGroup_InvestigatedSearchDoor(CurrentController()->pCombatGroup, spsearchDoor.ptr);
      CombatController *controller = CurrentController();
      ActorRef spattacker(
          ActorSource(controller->spCachedAttacker, controller->hAttacker));
      if (!Actor_GetCurrentProcessType(spattacker.actor)) {
        Actor_FadeOut(spattacker.actor);
        FadeTimer.fStartTime = AITimer_fTimer;
        FadeTimer.fTargetTime = 3.0f;
      }
      hSearchDoor.value = BSUntypedPointerHandle_21_5_hNull.value;
    } else if (AITimer_fTimer - FadeTimer.fStartTime >= FadeTimer.fTargetTime)
      CombatBehaviorController_pCurrentThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_Update

// @f4 0x14119a0c0  game/ai/combat/CombatBehaviorSearch.cpp:79
namespace ns_CalculateSearchMovementSpeed {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the selected handle is read into eax
    // instead of ecx.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x1410287b0
    bool GetTargetObserved(Actor* apTarget) const;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (its combat group at 40, the target's handle at 6c and its cached pointer at 180)
class CombatController
{
public:
    // src: reasoned name (the combat group this controller belongs to)
    // Q14: the group is read through this getter; read as a member in place, the controller is loaded into rcx
    // instead of rax.
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t Map_pTerminator;           // 18
    uint64_t unk20;           // 20
    uint64_t Map_pTable;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    CombatGroup* pCombatGroup;          // 40

    uint64_t pCombatState;           // 48
    uint64_t pCombatInventory;           // 50
    uint64_t pCombatBlackboard;           // 58
    uint64_t pBehaviorController;           // 60
    uint32_t hAttacker_iBits;                     // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t pCurrentCombatStyle;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t AimControllerArray_pBuffer;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t pActiveAimController;           // b0
    uint64_t pCurrentAimController;           // b8
    uint64_t ViewControllerArray_pBuffer;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t pActiveViewController;           // d8
    uint64_t CombatAreaArray_pBuffer;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t pActiveCombatArea;           // f8
    uint64_t TargetSelectorArray_pBuffer;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t spDefaultTargetSelector_m_pObject;          // 118
    uint64_t pActiveTargetSelector;          // 120
    uint64_t CombatObjectArray_pBuffer;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t BehaviorTreeMap_pTerminator;          // 158
    uint64_t unk160;          // 160
    uint64_t BehaviorTreeMap_pTable;          // 168
    uint64_t unk170;          // 170
    uint64_t spCachedAttacker_m_pObject;          // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t ResourceMap_pTerminator;           // 18
    uint64_t unk20;           // 20
    uint64_t ResourceMap_pTable;           // 28
    uint64_t ThreadArray_pBuffer;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t CurrentThreadStack_pBuffer;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t pDefaultThread;           // 60
    CombatController* pCombatController;    // 68
};

// src: reasoned name (one entry of the behavior thread's context stack: where the node's data starts)
struct CombatBehaviorContextEntry
{
    uint64_t unk0;                      // 00
    uint32_t uiDataOffset;              // 08
    uint32_t unkc;                      // 0c
};

// src: reasoned name (the context memory of a behavior thread: a data buffer and a small array of entries)
struct CombatBehaviorContextMemory
{
    char* pData;                        // 00
    uint64_t unk8;                      // 08
    uint32_t uiCapacity;                // 10  the top bit is set while the entries are stored in place
    uint32_t unk14;                     // 14
    union
    {
        CombatBehaviorContextEntry* pEntries;
        CombatBehaviorContextEntry kLocalEntries[1];
    };                                  // 18

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiCapacity & 0x80000000) ? kLocalEntries : pEntries;
    }
};

// src: reasoned name (the data of the search behavior)
struct CombatBehaviorSearchData
{
    uint64_t unk0;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint32_t unk28;                     // 28
    int32_t iSearchType;                // 2c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its context memory at 128, the current node at 130, its behavior controller at 158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentData() const
    {
        return (T*)(pMemory->pData + pMemory->GetEntries()[uiCurrentNode].uiDataOffset);
    }

    uint64_t Stack_pBuffer;            // 0
    uint64_t unk8;            // 8
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    CombatBehaviorContextMemory* pMemory;   // 128
    uint32_t uiCurrentNode;             // 130
    uint32_t unk134;                    // 134
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    enum SPEED
    {
        SPEED_0,
    };
};

// src: PC_PDB_2019 (eMovementSpeedArray: the speed per search type, unobserved and observed)
extern CombatPath::SPEED eMovementSpeedArray[][2];

namespace
{
// src: PC_PDB_2019 0x14119a0c0
CombatPath::SPEED CalculateSearchMovementSpeed()
{
    // The search type of the running search behavior picks the row.
    int32_t iSearchType = CombatBehaviorController_pCurrentThread->GetCurrentData<CombatBehaviorSearchData>()->iSearchType;
    // Q14: the target is held in an inner block so it is released before the table is read; with the holder
    // living to the end of the function the table is read before the release and the function is 2 bytes shorter.
    bool bObserved;
    {
        // Look up the target of the combat controller.
        CombatHandlePtrProxy<Actor> target(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        // Q14: the looked-up reference is handed to a separate owning holder; with the proxy owning it, the
        // pointer is read back from the stack and the function is 14 bytes shorter.
        BSScopedHandleRef<Actor> sptarget(target.spObject);
        // Whether the combat group sees the target picks the column.
        CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        bObserved = pCombatController->GetCombatGroup()->GetTargetObserved(target.GetPointer());
    }
    return eMovementSpeedArray[iSearchType][bObserved];
}
}
}   // namespace ns_CalculateSearchMovementSpeed

// @f4 0x14119b7a0  game/ai/combat/CombatBehaviorSearch.cpp:323
namespace ns_CombatPathingGoalPolicySearch_SaveGame {

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveVariableSizedValue(unsigned aiVariableValue);
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }

  void WritePoint(const NiPoint3 &aPoint) {
    unsigned uiEnd = uiBufferPosition + sizeof(NiPoint3);
    float fX = aPoint.x;
    float fY = aPoint.y;
    float fZ = aPoint.z;
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    float *pDest = reinterpret_cast<float *>(pBuffer + uiBufferPosition);
    pDest[0] = fX;
    pDest[1] = fY;
    pDest[2] = fZ;
    uiBufferPosition = uiEnd;
  }

  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  void SaveData(const NiPoint3 *apData, unsigned auiSize) {
    if (auiSize == sizeof(NiPoint3))
      WritePoint(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(NiPoint3), 0);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *entries() const { return static_cast<T *>(this->data); }
};


class BSPathingLOSGridMap;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;

  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
  BSPathingLOSGridMap* spLOSGridMap;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
  NiPoint3 SearchLocation;
  NiPoint3 GoalLocation;
  BSPathingLOSMap* spLOSMap;
};

// src: PC_PDB_2019 0x14119b7a0
void CombatPathingGoalPolicySearch::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSavedActor = hActor;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hSavedActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  const BSTArray<NiPoint3, BSTArrayHeapAllocator> *pArray = &IgnoreLocationArray;
  unsigned uiCount = pArray ? IgnoreLocationArray.size : 0;
  apSaveGameBuffer->SaveVariableSizedValue(uiCount);
  for (unsigned i = 0; i < uiCount; ++i)
    apSaveGameBuffer->SaveData(&pArray->entries()[i], sizeof(NiPoint3));
  apSaveGameBuffer->SaveData(&SearchLocation, sizeof(NiPoint3));
}
}   // namespace ns_CombatPathingGoalPolicySearch_SaveGame

// @f4 0x14119be30  game/ai/combat/CombatBehaviorSearch.cpp:577
namespace ns_CombatPathingGoalPolicySearchWander_SaveGame {
// src: PC_PDB_2019 0x14119be30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;
class Actor;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the object the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for NiPoint3 0x140007c30; SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<Actor,
// BSUntypedPointerHandle<21,5> > 0x14001e1d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (member)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};



// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x30)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// Saves the actor the handle names (none when the handle is stale), then the place it wanders to. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatPathingGoalPolicySearchWander::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveData(&WanderLocation, sizeof(WanderLocation), 0);
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_SaveGame

// @f4 0x14119c980  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextSearch {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextSearch(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextSearch(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextSearch(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorContextSearch

// @f4 0x14119ca30  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_Actor_ActorState {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_Actor_ActorState(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_Actor_ActorState(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_Actor_ActorState(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_Actor_ActorState

// @f4 0x14119cae0  game/ai/combat/CombatBehaviorTree.inl:41
namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc1 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode_CombatGroup(void* owner, bool flag);
void BSFixedString_operator_assign_2(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc1(void* result, void* apName, void* arCondition, void* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatGroup(arCondition, true);
    char pname[260];
    FormatTextBuffer(pname, 260, "ConditionalNode - %s", apName);
    BSFixedString_operator_assign_2(node->name, BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSelectorNode_CombatBehaviorMemberFunc1

// @f4 0x14119cb90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextSearch {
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
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextSearch;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Search...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(); }
};

// The context search behaviors run in.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorContextSearch {
public:
    CombatBehaviorContextSearch() { CombatBehaviorContextSearch_ctor(); }

    // CombatBehaviorContextSearch::CombatBehaviorContextSearch(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextSearch* CombatBehaviorContextSearch_ctor();

    uint8_t data[0x30];
};

// Makes room for a CombatBehaviorContextSearch and its blackboard data on top of the stack (rounded up to 4 bytes), constructs it there
// and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextSearch>()
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = size + ((dataSize + sizeof(CombatBehaviorContextSearch) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorContextSearch();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextSearch

// @f4 0x14119cc00  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFunc2 {
struct CombatBehaviorStack;
struct ObjPtr_14119cc00 {
    CombatBehaviorStack* stack;
    uint32_t offset;
    ObjPtr_14119cc00(CombatBehaviorStack* s, uint32_t off) : stack(s), offset(off) {}
};
extern "C" {
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* self, uint32_t newSize);
void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(const uint8_t* target);
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(const uint8_t* attacker);
void CombatBehaviorIdle_ctor(void* dst, float val);
}
struct Expr_14119cc00 {
    float (*fn)(void*, void*);
    uint8_t attacker;
    uint8_t target;
    operator float() const {
        return fn(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&attacker), CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&target));
    }
};
struct Idle_14119cc00 {
    uint64_t dummy;
    Idle_14119cc00(float v) { CombatBehaviorIdle_ctor(this, v); }
};
struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    ObjPtr_14119cc00 Allocate(const Expr_14119cc00& expr);
};
// src: PC_PDB_2019 0x14119cc00
ObjPtr_14119cc00 CombatBehaviorStack::Allocate(const Expr_14119cc00& arData1) {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t oldSize = uiSize;
    ObjPtr_14119cc00 res(this, oldSize);
    uiSize = newSize;
    void* p = pBuffer + oldSize;
    if (p) {
        new (p) Idle_14119cc00(arData1);
    }
    return res;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFunc2

// @f4 0x14119ccf0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearch_CombatSearchLocation {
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

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
namespace CombatSearchLocation {
enum PRIORITY {
};
}

// A behavior that searches.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorSearch {
public:
    CombatBehaviorSearch(uint32_t priority) { CombatBehaviorSearch_ctor_uint(priority); }

    // CombatBehaviorSearch::CombatBehaviorSearch(uint)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorSearch* CombatBehaviorSearch_ctor_uint(uint32_t priority);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorSearch on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSearch, CombatSearchLocation::PRIORITY>(CombatSearchLocation::PRIORITY& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSearch) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSearch(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSearch_CombatSearchLocation

// @f4 0x14119d5d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyInvestigateLocation {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch

// @f4 0x14119d6c0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_2(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_2

// @f4 0x14119d7d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x14119d8c0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatBehaviorSearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatBehaviorSearch(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatBehaviorSearch

// @f4 0x14119d9d0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_3(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_3

// @f4 0x14119dac0  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_4(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_4

// @f4 0x14119e510  game/ai/combat/CombatPathUtilities.h:56
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch {
class CombatPath;
class BSPathingLOSGridMap;
class BSPathingLOSMap;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};


class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch& arOther);
    ~CombatPathingGoalPolicySearch();

    unsigned int hActor;
    BSPathingLOSGridMap* spLOSGridMap;
    BSTArrayHeapAllocator IgnoreLocationAllocator;
    BSTArrayBase IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSPathingLOSMap* spLOSMap;
};

class CombatPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long uiRefCount;
};

struct CombatPathRequestPtr
{
    CombatPathRequestPtr() : pObject(0) {}
    ~CombatPathRequestPtr()
    {
        CombatPathingRequest* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
        {
            pObj->DeleteThis(1);
        }
    }

    CombatPathingRequest* pObject;
};

struct CombatPathingSearchParams
{
    CombatPathingSearchParams(unsigned int auiFlags = 0x10000, bool abFlag = false)
        : uiFlags(auiFlags), bFlag(abFlag)
    {
    }

    unsigned int uiFlags;
    bool bFlag;
};

class CombatNavmeshSearch;
class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() {}
    CombatPathingSearchPolicy(const CombatPathingSearchPolicy&) : pBase00(0) {}
    CombatNavmeshSearch* pBase00;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : Params(0x10000, false)
    {
    }
    CombatPathingSearchPolicyStandard(const CombatPathingSearchPolicyStandard& arOther)
        : CombatPathingSearchPolicy(arOther), pUnk08(0), Params(arOther.Params)
    {
    }

    CombatPathingRequest* pUnk08;
    CombatPathingSearchParams Params;
};

template <class G, class S>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric(const G& arGoal, const S& arSearch)
        : spObject(), GoalPolicy(arGoal), SearchPolicy(arSearch)
    {
    }

    CombatPathRequestPtr spObject;
    G GoalPolicy;
    S SearchPolicy;
};

class CombatPathUtilities
{
protected:
    template <class R, class D>
    static CombatPath* CreateCombatPath(
        Actor* apActor,
        const R& arRequest,
        const D& arDestination,
        CombatFlagsT<__int64> aParameters);

public:
    template <class G>
    static CombatPath* CreateGenericPath(
        Actor* apActor,
        const G& arGoalPolicy,
        CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 0x14119e510
template <>
CombatPath* CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearch>(
    Actor* apActor,
    const CombatPathingGoalPolicySearch& arGoalPolicy,
    CombatFlagsT<__int64> aParameters)
{
    CombatPathingSearchPolicyStandard searchPolicy;
    CombatPathDestinationNone destination;
    return CreateCombatPath(
        apActor,
        CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(
            arGoalPolicy, searchPolicy),
        destination,
        aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicySearch

// @f4 0x1411a1de0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatCoverSearch
{
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatPathingGoalPolicyCovered
{
public:
    CombatPathingGoalPolicyCovered() : pSearch(0), pCoverSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pTarget;
    CombatPathingRequest* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

inline void CombatPathingGoalPolicyCovered::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    pCoverSearch->SetRequest(apSearch->spRequest.pPtr);
}

class CombatPathingGoalPolicyLocation
{
public:
    CombatPathingGoalPolicyLocation() : pLocationSearch(0) {}

    void SetupGoal(CombatPathingRequest* apRequest);

    CombatNavmeshSearch* pLocationSearch;
    float kLocationData[10];
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyCovered, public CombatPathingGoalPolicyLocation
{
public:
    void Setup(CombatNavmeshSearch* apSearch)
    {
        CombatPathingGoalPolicyCovered::Setup(apSearch);
        pLocationSearch = apSearch;
        SetupGoal(pSearch->spRequest.pPtr);
    }
};

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> CombatNavmeshSearchInvestigate;

// src: PC_PDB_2019 0x1411a1de0
template CombatNavmeshSearchInvestigate::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a1eb0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class BSFastNavmeshEdgeHandle;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: BSTSmartPointer():pObject(0) {} T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };
class NiPoint3 { public: float x,y,z; NiPoint3() {} NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; SearchArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); } };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class BSNavmesh;
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle { NiPoint3 Location; };
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class NiRefObject {
public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;
 void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0) DeleteThis(); }
};
class CombatObject : public NiRefObject {};
class CombatTargetLocationSearch : public CombatObject {};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object) object->DecRefCount(); }
};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
 unsigned int hActor;
 BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
 SearchArray<NiPoint3> IgnoreLocationArray;
 NiPoint3 SearchLocation,GoalLocation;
 BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
 CombatPathingGoalPolicySearch():hActor(0),spLOSGridMap(),spLOSMap() {}
 void Setup(CombatNavmeshSearch*);
};
static_assert(sizeof(CombatPathingGoalPolicySearch)==80,"search policy layout");
// src: PC_PDB_2019 0x1411a1eb0
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicySearch::Setup(this);
 CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}

}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411a2050  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class BSFastNavmeshEdgeHandle;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; BSTSmartPointer():pObject(0){} T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };
class NiPoint3 { public: float x,y,z; NiPoint3() {} NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class BSPathingLOSGridMap;class BSPathingLOSMap;
template<unsigned int I,unsigned int A>class BSUntypedPointerHandle {public:unsigned int uiHandle;BSUntypedPointerHandle():uiHandle(0) {}};
class CombatPathingGoalPolicySearchWander:public CombatPathingGoalPolicy {
public:
 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hActor;
 BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
 NiPoint3 WanderLocation;
 BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
// src: PC_PDB_2019 0x1411a2050
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicySearchWander::Setup(this);
 CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}

}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411a2880  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_4 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


template <class T>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    char sharedPathState[0xC8];
};


struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2880
template CombatSearchPath::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_4

// @f4 0x1411a2b80  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_10 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatPath;

template <class T>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    char sharedPathState[0x90];
};


struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2b80
template CombatSearchPath::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_10

// @f4 0x1411a2e80  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorSearch_16 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatCoveredPath
{
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    char coveredPathState[0x70];
};


struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2e80
template CombatSearchPath::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorSearch_16

// @f4 0x1411a3ca0  game/ai/combat/CombatBehaviorSearch.cpp:221
namespace ns_CombatPathingGoalPolicySearch_ctor_BSPointerHandle {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingGoalPolicy() : pSearch(0) {}
};
template<int IndexBits,int GenerationBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
struct BSTSmartPointerIntrusiveRefCount {};
class BSPathingLOSGridMap {
public:
    void IncRefCount() {
        // PDB layout exposes this counter at byte 128; shared headers do not yet expose the class.
        unsigned int* count = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 128);
        _InterlockedIncrement(reinterpret_cast<long*>(count));
    }
};
template<class T,class Policy> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
        if (other.pObject) other.pObject->IncRefCount();
    }
    ~BSTSmartPointer();
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class SearchArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SearchArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
extern NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    SearchArray<NiPoint3> IgnoreLocationArray;
    NiPoint3 SearchLocation, GoalLocation;
    BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
    CombatPathingGoalPolicySearch(const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
        const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
        const NiPoint3& arSearchLocation);
};
// src: PC_PDB_2019 0x1411a3ca0
CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch(
    const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& arhActor,
    const BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>& arspLOSGridMap,
    const NiPoint3& arSearchLocation)
    : hActor(arhActor), spLOSGridMap(arspLOSGridMap), SearchLocation(arSearchLocation), GoalLocation(NiPoint3_ZERO)
{}
}   // namespace ns_CombatPathingGoalPolicySearch_ctor_BSPointerHandle

// @f4 0x1411aab70  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyInvestigateLocation {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;


void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class CombatPathingRequest {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(CombatPathingRequest* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    CombatPathingRequest* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    CombatPathingRequest* target;       // 0x00
};

struct Queue;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build_CombatPathingGoalPolicyInvestigateLocation(Source* source, void* apPath)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411aace0  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicySearch {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct RefPtr {
    Ref* ptr;
    RefPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RefPtr() {
        Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(Ref** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicySearch

// @f4 0x1411aae50  game/ai/combat/CombatPath.inl:120
namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicySearchWander {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

struct Node {
    long refCount;
};

struct NodePtr {
    Node* ptr;
    NodePtr(Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NodePtr() {
        Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

struct Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct RefPtr {
    Ref* ptr;
    RefPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RefPtr() {
        Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const RefPtr& a, NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const RefPtr& a, NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode(Ref** self, void* apPath) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    NodePtr node(mem ? (Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, *self, &node);
    return ok ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, *self, &node) : false;
}
}   // namespace ns_CombatPathRequest_Build_CombatPathingGoalPolicySearchWander

// @f4 0x1411aafc0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyInvestigateLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyInvestigateLocation(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411ab0c0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearch {

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearch(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearch

// @f4 0x1411ab1c0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearchWander {

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void BSPathingSolution_dtor(SharedObject* object);

inline void SharedObject::Destroy()
{
    BSPathingSolution_dtor(this);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct BSPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int uiRefCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    BSPathingRequest* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander();
bool CombatPathingRequestBuilder_BuildPath(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearchWander(Owner* owner, const CountedPointer& aspRequest, SharedPointer& aspRetSolution)
{
    bool result;
    if (aspRequest.object && aspRequest.object->GetType() == CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander()) {
        CountedPointer local(aspRequest);
        result = CombatPathingRequestBuilder_BuildPath(owner->member, CountedPointer(local), aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution.Release();
    return result;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingGoalPolicySearchWander

// @f4 0x1411add80  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Enter {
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

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextSearch;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the flee blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Search...>>::QInstance(void)  // src: modding community
    // (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(); }
};

// The context search behaviors run in.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatBehaviorContextSearch {
public:
    CombatBehaviorContextSearch() { CombatBehaviorContextSearch_ctor(); }

    // CombatBehaviorContextSearch::CombatBehaviorContextSearch(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorContextSearch* CombatBehaviorContextSearch_ctor();

    uint8_t data[0x30];
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // CombatBehaviorTreeCreateContextNode<C>::EnterContext(CombatBehaviorThread*,CombatBehaviorStack::ObjectPtr)
    // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextSearch(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::Enter(CombatBehaviorThread* apThread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = apThread->stack.size + ((dataSize + sizeof(CombatBehaviorContextSearch) + 3) & ~3u);
    apThread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr pcontextPtr = { &apThread->stack, apThread->stack.size };
    apThread->stack.size = newSize;
    new (apThread->stack.buffer + pcontextPtr.offset) CombatBehaviorContextSearch();
    CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextSearch(apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Enter

// @f4 0x1411b4260  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_LoadGame {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;



class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
class CombatBehaviorContextSearch : public CombatBehaviorContextBase {
public:
    uint32_t aBody[0x2c / 4];
    uint8_t bTail;
    CombatBehaviorContextSearch();
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1411b4260
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x2d) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextSearch();
    reinterpret_cast<CombatBehaviorContextSearch*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_LoadGame

// @f4 0x1411b46f0  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyInvestigateLocation {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicyInvestigateLocation(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b4790  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicySearch {
struct CombatPathingRequest;

struct RefCountedVtable
{
    void* (*destroy)(CombatPathingRequest* object, uint32_t flags);
};

struct CombatPathingRequest
{
    const RefCountedVtable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
};

struct RefPtr
{
    CombatPathingRequest* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        CombatPathingRequest* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(CombatPathingRequest* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_LoadGame_CombatPathingGoalPolicySearch(RefPtr* destination)
{
    SourceScope stream;
    RefPtr fetched;
    stream.source.vtable->fetch(&stream.source, &fetched);
    *destination = fetched;
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicySearch

// @f4 0x1411b4830  game/ai/combat/CombatPath.inl:185
namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicySearchWander {
// Asks a temporary source object for its current object (virtual slot 13, through an out pointer) and stores it in
// the reference-counted pointer at +0x00, releasing what was held before.
struct CombatPathingRequest
{
	virtual ~CombatPathingRequest();

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			delete this;
	}

	volatile long refCount;
};

// The temporary that is asked; built by PathingStreamLoadGame_ctor and torn down by PathingStreamLoadGame_dtor.
struct SourceStorage
{
	void* vtable;
	void* unk08;
};

struct BSPathingStreamRead
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void GetObject(CombatPathingRequest** a_out);
};

void PathingStreamLoadGame_ctor(SourceStorage* a_source);
void PathingStreamLoadGame_dtor(SourceStorage* a_source);

static inline void Release(CombatPathingRequest* a_object)
{
	if (a_object)
		a_object->DecRef();
}

struct ObjectPtr
{
	CombatPathingRequest* ptr;

	ObjectPtr() : ptr(0) {}
	ObjectPtr(const ObjectPtr& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~ObjectPtr() { Release(ptr); }

	ObjectPtr& operator=(const ObjectPtr& a_rhs)
	{
		ObjectPtr copy(a_rhs);
		if (ptr != copy.ptr)
		{
			CombatPathingRequest* old = ptr;
			ptr = copy.ptr;
			copy.ptr = old;
		}
		return *this;
	}
};

struct ObjectHolder
{
	ObjectPtr object;

	void CombatPathRequest_LoadGame_CombatPathingGoalPolicySearchWander();
};

void ObjectHolder::CombatPathRequest_LoadGame_CombatPathingGoalPolicySearchWander()
{
	SourceStorage stream;
	PathingStreamLoadGame_ctor(&stream);
	{
		ObjectPtr sprequest;
		reinterpret_cast<BSPathingStreamRead*>(&stream)->GetObject(&sprequest.ptr);
		object = sprequest;
	}
	PathingStreamLoadGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_LoadGame_CombatPathingGoalPolicySearchWander

// @f4 0x1411b69b0  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    volatile long uiRefCount;
    __forceinline void IncRef() { _InterlockedIncrement(&uiRefCount); }
};

struct BSPathingRequest : public BSIntrusiveRefCounted {};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    __forceinline ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

extern "C" void PathingStreamSaveGame_ctor(void* w, BGSSaveGameBuffer* b);
extern "C" void PathingStreamSaveGame_dtor(void* w);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

struct SaveWrapper {
    struct Vtbl {
        void* f[12];
        void (*SaveRequest)(SaveWrapper*, const BSTSmartPointer<BSPathingRequest>&);
    };
    Vtbl* vtbl;
    BGSSaveGameBuffer* buf;
    __forceinline SaveWrapper(BGSSaveGameBuffer* b) { PathingStreamSaveGame_ctor(this, b); }
    __forceinline ~SaveWrapper() { PathingStreamSaveGame_dtor(this); }
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t base[0x38];
    float dist;
    uint32_t pad;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindCover_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathRequestGeneric {
public:
    BSPathingRequest* pRequest;
    GoalT goalPolicy;
    SearchT searchPolicy;

    void LocalSaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    {
        SaveWrapper w(apSaveGameBuffer);
        w.vtbl->SaveRequest(&w, BSTSmartPointer<BSPathingRequest>(pRequest));
    }
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b6b00  game/ai/combat/CombatPath.inl:196
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander {

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer(T* p) : ptr(p)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void DoWriteNumericID();
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& req); // +0x60
};

class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* buffer;
};

inline void SaveRequest(BSPathingStreamWrite& stream, BSPathingRequest* req)
{
    stream.WriteRequest(BSTSmartPointer<BSPathingRequest>(req));
}

class CombatPathingGoalPolicySearchWander
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t unk00[0x30];
};

class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t unk00[0x18];
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    BSPathingRequest* spRequest; // 0x00
    GoalPolicy GoalData;         // 0x08
    SearchPolicy SearchData;     // 0x38

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1411b6b00
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::SaveGame(
    BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        SaveRequest(stream, spRequest);
    }
    GoalData.SaveGame(apSaveGameBuffer);
    SearchData.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicySearchWander

// @f4 0x1411b9140  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation {
template <int IndexBits, int AgeBits>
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1411b9140
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411b9220  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicySearch {
template <int IndexBits, int AgeBits>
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1411b9220
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicySearch

// @f4 0x1411b9300  game/ai/combat/CombatPath.inl:95
namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicySearchWander {
template <int IndexBits, int AgeBits>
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
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};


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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1411b9300
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_Start_CombatPathingGoalPolicySearchWander
