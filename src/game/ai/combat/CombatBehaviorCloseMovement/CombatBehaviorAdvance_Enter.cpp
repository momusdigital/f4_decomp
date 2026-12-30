#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

#include "MemoryManager.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};

extern const float fCombatAcquireTargetRange_uValue_str;
class CombatInventory {
public:
  char inventoryState[0x1b4];
  float fOptimalMinRange;
};
class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
  float GetOptimalMinRange() const {
    return pCombatState->bTargetKnown ? pCombatInventory->fOptimalMinRange : fCombatAcquireTargetRange_uValue_str;
  }
  ActorHandle GetTargetHandle() const { return hTarget; }
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
template <> class BSTSmallArrayHeapAllocator<256> {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  uint32_t uiCapacity : 31;
  uint32_t bLocal : 1;
  union {
    void *pHeap;
    char acLocal[256];
  };
};
struct CombatBehaviorStack {
  char *pBuffer;
  unsigned uiBufferSize, uiSize;
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
  struct StackFrame {
    const CombatBehaviorTreeNode *node;
    unsigned offset;
  };
  struct ObjectPtr {
    CombatBehaviorThread *pThread;
    unsigned uiStackIndex;
    template <class T> T *GetObject() const {
      return reinterpret_cast<T *>(pThread->GetStackObject(uiStackIndex));
    }
  };
  CombatBehaviorStack Stack;
  struct FrameArray : BSTSmallArrayHeapAllocator<0x100> {
    unsigned uiSize;
    const StackFrame &operator[](unsigned i) const {
      return static_cast<const StackFrame *>(GetBuffer())[i];
    }
  };
  FrameArray StackFrameArray;
  unsigned uiStackPosition;
  ObjectPtr ContextPtr;
  ObjectPtr GetContext() const { return ContextPtr; }
  const StackFrame &GetFrame(unsigned i) const { return StackFrameArray[i]; }
  char *GetStackObject(unsigned i) const { return Stack.pBuffer + GetFrame(i).offset; }
  char executionState[0x20];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0), fMaxRange(0) {}
  float GetMin() const { return fMinRange; }
  float GetMax() const { return fMaxRange; }
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};

template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatTargetLocationSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  char data[0x78 - 0x10];
  CombatTargetLocationSearch(Actor *, Actor *, float);
};
class CombatTargetLocationSearchResult : public NiRefObject {
public:
  char data[0x20 - 0x10];
  CombatTargetLocationSearchResult(CombatTargetLocationSearch *);
};
class __declspec(novtable) CombatPathController : public NiRefObject {
protected:
  NiPointer<CombatPathController> spNextController;
};
class CombatApproachTargetPathController : public CombatPathController {
  ActorHandle hTarget;
  float fInnerRadius, fOuterRadius, fPathingDistance;
  unsigned eSpeed;
  AITimer UpdateTimer;
  unsigned Flags;

public:
  virtual ~CombatApproachTargetPathController();
  CombatApproachTargetPathController(const ActorHandle &h, float inner, float outer)
  {
    // Q14: Copy the handle bits through references before initializing the radii.
    const ActorHandle &targetHandle = h;
    ActorHandle &handle = hTarget;
    handle.iBits = targetHandle.iBits;
    fInnerRadius = inner;
    fOuterRadius = outer;
    fPathingDistance = FLT_MAX;
    eSpeed = 7;
    UpdateTimer.fStartTime = -FLT_MAX;
    UpdateTimer.fTargetTime = -FLT_MAX;
    Flags = 0;
  }
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  char pathState[0x20 - 0x10];
  AITimer RetryTimer;
  void AddPathController(CombatPathController *);
};

class BSNavmeshInfo;
struct BSFastNavmeshTriHandle {
  BSNavmeshInfo *pNavmeshInfo;
  unsigned short iTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &o)
      : pNavmeshInfo(o.pNavmeshInfo), iTriangle(o.iTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
class CombatPathingSearch;
class CombatPathingGoalPolicy {
public:
  CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
  BSFastNavmeshTriLocation Goal;
};
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
  // The goal retains the search before storing it and reads it again on final release.
  CombatTargetLocationSearch *pTargetLocationSearch;

  CombatPathingGoalPolicyFindTargetLocation(CombatTargetLocationSearch *search)
      : pTargetLocationSearch(search) {
    if (search)
      search->IncRefCount();
  }
  CombatPathingGoalPolicyFindTargetLocation(const CombatPathingGoalPolicyFindTargetLocation &other)
      : CombatPathingGoalPolicyStandard(other) {
    CombatTargetLocationSearch *search = other.pTargetLocationSearch;
    if (search)
      search->IncRefCount();
    pTargetLocationSearch = search;
  }
  ~CombatPathingGoalPolicyFindTargetLocation() {
    if (pTargetLocationSearch &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&pTargetLocationSearch->m_uiRefCount)))
      pTargetLocationSearch->DeleteThis();
  }

private:
  CombatPathingGoalPolicyFindTargetLocation &operator=(const CombatPathingGoalPolicyFindTargetLocation &);
};
struct CombatPathingSearchPolicyStandard {
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *const &value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template<class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    Policy<T>::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search = CombatPathingSearchPolicyStandard> class CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
};
class CombatPathDestinationActor {
public:
  void *pRef;
  char data[0x30];
  float fHeight;
  CombatPathDestinationActor(Actor *, float);
};
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindTargetLocation(Actor *,
                                 const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation> &,
                                 const CombatPathDestinationActor &, CombatFlagsT<__int64>);
template <class Goal>
__forceinline CombatPath *CreateCombatPath(Actor *actor, const Goal &goal,
                                           const CombatPathDestinationActor &dest,
                                           const CombatPathingSearchPolicyStandard &search,
                                           CombatFlagsT<__int64> flags) {
  CombatPathRequestGeneric<Goal> request(goal, search);
  return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindTargetLocation(actor, request, dest, flags);
}

class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kAdvancePriority = 2 };
  char command[0x24];
  unsigned Flags;
};
class CombatDisableAimController : public CombatAimController {};
struct CombatBehaviorContextCloseMovement {
  CombatDisableAimController *pAimController;
};
extern void CombatAimController_ClearAim(CombatAimController *self);
extern void CombatAIFormulas_CalcAdvanceRanges(Actor *apActor, Actor *apTarget, CombatRange &arRange);

class CombatTrackTargetAimController : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void CheckExactAim();
  virtual void GetTargetLocation();
  virtual void Update();
  char aimState[0x24];
  struct Flags {
    unsigned bits;
    bool IsClear(unsigned bit) const { return ((~(bits >> bit)) & 1) != 0; }
  } flags;
  float startTime, interval;
  float fMaxDistance;
  bool bTrackLastSeen;
  CombatTrackTargetAimController(CombatController *, CombatAimController::PRIORITY, float,
                                 bool);
  // The allocation can return null, in which case construction is skipped.
  static void *operator new(size_t) throw() { return AllocateObject<CombatTrackTargetAimController>(); }
};
extern float AITimer_fTimer;
extern const float fCombatAdvancePathRetryTime_uValue_str, fCombatCloseRangeTrackTargetDistance_uValue_str;

class CombatBehaviorAdvance {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatTrackTargetAimController> spAimController;
  NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
  NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
  void Enter();
};

// src: PC_PDB_2019 0x1410f7be0
void CombatBehaviorAdvance::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
  Actor *target = sptarget.actor;
  controller = CurrentController();
  CombatRange advanceRanges;
  CombatAIFormulas_CalcAdvanceRanges(attacker, target, advanceRanges);
  const float reach = controller->GetOptimalMinRange();
  spTargetLocationSearch =
      new (AllocateObject<CombatTargetLocationSearch>())
          CombatTargetLocationSearch(attacker, target, advanceRanges.GetMin() + reach);
  spTargetLocationSearchResult = new (AllocateObject<CombatTargetLocationSearchResult>())
      CombatTargetLocationSearchResult(spTargetLocationSearch);
  CombatPathDestinationActor destination(target, advanceRanges.GetMin() + reach);
  spPath = CreateCombatPath(
      attacker, CombatPathingGoalPolicyFindTargetLocation(spTargetLocationSearch), destination,
      CombatPathingSearchPolicyStandard(), 0x20002);

  void *memory = AllocateObject<CombatApproachTargetPathController>();
  spPath->AddPathController(new (memory) CombatApproachTargetPathController(
      CurrentController()->GetTargetHandle(), advanceRanges.GetMin() + reach,
      advanceRanges.GetMax() + reach));
  CombatPath *path = spPath;
  const float interval = fCombatAdvancePathRetryTime_uValue_str;
  path->RetryTimer.fStartTime = AITimer_fTimer;
  path->RetryTimer.fTargetTime = interval;
  path->Start();

  CombatDisableAimController *aim =
      CombatBehaviorController_pCurrentThread->GetContext().GetObject<CombatBehaviorContextCloseMovement>()->pAimController;
  aim->Flags |= 2;
  CombatAimController_ClearAim(aim);
  spAimController = new CombatTrackTargetAimController(
      controller, CombatAimController::kAdvancePriority, fCombatCloseRangeTrackTargetDistance_uValue_str, false);
  if (AITimer_fTimer - spAimController->startTime >= spAimController->interval &&
      spAimController->flags.IsClear(1))
    spAimController->Update();
}
