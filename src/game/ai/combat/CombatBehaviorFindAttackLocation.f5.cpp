// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <math.h>
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSHandleRefObject.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatState.h"
#include "types/CombatInventory.h"
#include "types/CombatThreatMap.h"
#include "types/BSNavmesh.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x141108670  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:376
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindAttackLocation_Enter {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  T *operator->() const { return m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  TESForm *GetSpace() const;
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  char referenceState[0xf8];
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual void DoGetMovementSpeed();
  virtual void DoGetAnimationSpeed();
  virtual void DoGetCurrentSpeed();
  virtual void DoGetRotationSpeed();
  virtual void DoGetMovementRotation();
  virtual void DoGetCurrentMaxSpeeds();
  virtual void DoGetMovementRadius();
  virtual void DoGetMovementWidth();
  virtual void DoGetMovementLength();
  virtual void DoGetMovementHeight();
  virtual void DoGetMovementPitch();
  virtual float DoGetLookingHeight() const;
};
class Actor : public TESObjectREFR, public IMovementState {
public:
  float GetRadius() const;
};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) || (rEntry.uiState & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

template <class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
};
extern float AITimer_fTimer;
class CombatController;
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kPriority0, kPriority1, kPriority2 };
  CombatAimController(CombatController *apCombatController, PRIORITY aePriority, const NiPoint3 &arAimLocation);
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
  virtual void ClearCombatController();
  virtual CombatAimController *Clone() const;
  void ClearAim();
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  unsigned char IsFlagClear(unsigned int auiBit) const { return ~(unsigned char)(Flags >> auiBit) & 1; }
  void CheckUpdate() {
    if (AITimer_fTimer - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime && IsFlagClear(1))
      Update();
  }
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned int hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned int uiOwnerID;
  unsigned int Flags;
  AITimer UpdateTimer;
};
class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char rangeState[0x1c];
  float fDetectionRange;
  float GetMaxRange() const { return Min(fMaxRange, fDetectionRange); }
  float GetClampedOptimalMaxRange() const { return Min(fOptimalMaxRange, fDetectionRange); }
};
class CombatState {
public:
  bool GetTargetLastSuspectedLocation(NiPoint3 &arLastSuspectedLocation) const;
};
class CombatController {
public:
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  CombatAimController *pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool CombatController_CheckMovement_NiPoint3(const CombatController *, const NiPoint3 &, float);
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

class CombatAIFormulas {
public:
  static float CalcFindAttackLocationSearchDistance(Actor *apActor);
};

class BSPathingAvoidNode {
public:
  enum AVOID_NODE_TYPE { kPoint };
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  AVOID_NODE_TYPE eType;
  BSPathingAvoidNode(const NiPoint3 &arPoint, float afRadius, float afCost) {
    Point1.x = arPoint.x;
    Point1.y = arPoint.y;
    Point1.z = arPoint.z;
    fRadius = afRadius;
    fCost = afCost;
    eType = kPoint;
  }
};
class CombatPathingRequest {
public:
  virtual ~CombatPathingRequest();
  long refs;
  char searchParameters[0xba - 0xc];
  unsigned short Flags;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetPathingRequest();
  void AddAvoidNode(const BSPathingAvoidNode &arAvoidNode);
};
extern void CombatPath_SetSearchRadius(CombatPath *, float);

extern NiPoint3 NiPoint3_ZERO;
extern void *BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode[];
struct NodeMap {
  char allocatorState[12];
  unsigned int capacity, freeEntries, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  NodeMap() : capacity(0), freeEntries(0), freeIndex(0), sentinel(BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode), entries(0) {}
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindAttackLocation {
public:
  CombatNavmeshSearch* pRequest;
  char searchState[0x20];
  NiPointer<CombatAimController> spAimController;
  CombatRange OptimalRange, MaximumRange;
  Actor *spAttacker, *spTarget;
  NiPoint3 LOSLocationOffset, GoalLocation;
  NodeMap nodes;
  CombatPathingGoalPolicyFindAttackLocation(CombatAimController *apAimController, const CombatRange &arOptimalRange,
                                            const CombatRange &arMaximumRange)
      : pRequest(0), spAimController(apAimController), OptimalRange(arOptimalRange), MaximumRange(arMaximumRange),
        spAttacker(0), spTarget(0) {
    LOSLocationOffset.x = NiPoint3_ZERO.x;
    LOSLocationOffset.y = NiPoint3_ZERO.y;
    LOSLocationOffset.z = NiPoint3_ZERO.z;
    GoalLocation.x = NiPoint3_ZERO.x;
    GoalLocation.y = NiPoint3_ZERO.y;
    GoalLocation.z = NiPoint3_ZERO.z;
  }
  CombatPathingGoalPolicyFindAttackLocation(const CombatPathingGoalPolicyFindAttackLocation &);
  ~CombatPathingGoalPolicyFindAttackLocation();
};
struct PathReference {
  CombatPathingRequest *ptr;
  PathReference() : ptr(0) {}
  ~PathReference() {
    CombatPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
};
struct CombatPathingSearchPolicy {
  CombatNavmeshSearch* pState;
  CombatPathingSearchPolicy() : pState(0) {}
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingSearchPolicyStandard()
      : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};
template <class Goal, class Search> struct CombatPathRequestGeneric {
  PathReference spRequest;
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &g, const Search &s) : GoalData(g), SearchData(s) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>
    PathRequest;
struct CombatPathDestinationLocation {
  BGSWorldLocation Location;
  float fRadius;
  CombatPathDestinationLocation(const NiPoint3 &arPoint, TESForm *apSpace, const float &afRadius) {
    Location.Point.x = arPoint.x;
    Location.Point.y = arPoint.y;
    Location.Point.z = arPoint.z;
    Location.pSpace = apSpace;
    fRadius = afRadius;
  }
};
template <class T> struct CombatFlagsT {
  T Flags;
};
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(Actor *, const PathRequest &, const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>);
extern const float CombatPath_SMALL_RADIUS;

extern SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance;

class CombatBehaviorFindAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatAimController> spAimController;
  AITimer CheckLOSTimer;
  void Enter();
};

// src: PC_PDB_2019 0x141108670
void CombatBehaviorFindAttackLocation::Enter() {
  CombatController *pController = CurrentController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  pController = CurrentController();
  ActorRef sptarget(ActorSource(pController->spCachedTarget, ActorHandle(pController->hTarget)));

  NiPoint3 targetLocation;
  targetLocation.x = NiPoint3_ZERO.x;
  targetLocation.y = NiPoint3_ZERO.y;
  targetLocation.z = NiPoint3_ZERO.z;
  pController = CurrentController();
  if (pController->pActiveAimController && pController->pCombatState->GetTargetLastSuspectedLocation(targetLocation) &&
      CombatController_CheckMovement_NiPoint3(pController, targetLocation,
                    pController->pCombatInventory->GetMaxRange())) {
    NiPointer<CombatAimController> spAim(pController->pActiveAimController->Clone());
    spAim->Flags |= 2;
    spAim->ClearAim();
    CombatRange maximumRange(0.0f, pController->pCombatInventory->GetMaxRange());
    CombatRange optimalRange(0.0f, Min(pController->pCombatInventory->GetClampedOptimalMaxRange(),
                                       pController->pCombatInventory->GetMaxRange()));
    CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(spAim.m_pObject, optimalRange, maximumRange);
    CombatPathDestinationLocation findAttackLocationDestination(targetLocation, sptarget.actor->GetSpace(),
                                                                CombatPath_SMALL_RADIUS);
    CombatFlagsT<__int64> parameters;
    parameters.Flags = 0x300008004 |
                       ((unsigned __int64)(unsigned int)fCombatFindAttackLocationFindPartnerDistance.uValue.f << 48);
    CombatPath *pPath =
        CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindAttackLocation(spattacker.actor, PathRequest(findAttackLocationGoal, CombatPathingSearchPolicyStandard()),
                      findAttackLocationDestination, parameters);
    spPath = pPath;
    CombatPath *pCurrentPath = spPath.m_pObject;
    CombatPath_SetSearchRadius(pCurrentPath, CombatAIFormulas::CalcFindAttackLocationSearchDistance(spattacker.actor));
    spPath->GetPathingRequest()->Flags |= 0x10;
    float fAvoidCost = fCombatFindAttackLocationAvoidTargetCost.uValue.f;
    float fAvoidRadius = fCombatFindAttackLocationAvoidTargetRadius.uValue.f;
    spPath->AddAvoidNode(BSPathingAvoidNode(targetLocation, sptarget.actor->GetRadius() + fAvoidRadius, fAvoidCost));
    spPath->Start();
    spAimController = new CombatAimController(
        CurrentController(), CombatAimController::kPriority2,
        NiPoint3(targetLocation.x, targetLocation.y, spattacker.actor->DoGetLookingHeight() + targetLocation.z));
    spAimController->CheckUpdate();
    float fInterval = fCombatFindAttackLocationCheckLOSInitialTime.uValue.f;
    CheckLOSTimer.fStartTime = AITimer_fTimer;
    CheckLOSTimer.fTargetTime = fInterval;
  }
  if (!spPath.m_pObject) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorFindAttackLocation_Enter
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141108f80  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:467
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFindAllyAttackLocation_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  template <class F> CombatFlagsT(const F &f) : Flags(f.iFlags) {}
};
// The location result follows the reference in the second argument register.
extern BGSWorldLocation* TESObjectREFR_GetWorldLocation(const TESObjectREFR*, BGSWorldLocation*);

class CombatActor {
public:
  ActorHandle hActor;
  float fWeightedDPS;
  float fCombatStrength;
  CombatFlagsT<int> Flags;
};
class CombatCluster;
class CombatMember : public CombatActor {
public:
  NiPointer<CombatCluster> spCluster;
};
class CombatGroup {
public:
  char groupData[0x20];
  BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
  const CombatMember& GetMember(unsigned index) const {
    return static_cast<const CombatMember*>(MemberArray.data)[index];
  }
};
class CombatController {
public:
  char controllerData[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char controllerComponents[0x10];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *cached, const ActorHandle &fallback) : direct(cached) {
    handle.iBits = (cached ? BSUntypedPointerHandle_21_5_hNull : fallback).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
  explicit ActorRef(ActorHandle handle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, held);
    actor = held;
  }
};

class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};


template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~BSScrapArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};
typedef BSScrapArray<BSTTuple<BGSWorldLocation, float> > AllyLocations;

extern float Actor_GetRadius(const Actor *);
// The speed selector is a 32-bit argument.
extern float CombatPath_CalculateSpeed_Actor(Actor *, int);
extern bool CombatController_CheckMovement_BGSWorldLocation(const CombatController *, const BGSWorldLocation &,
                          float);
extern float BGSWorldLocation_GetDistanceSquared(const BGSWorldLocation *, const BGSWorldLocation &);
extern float CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(const BGSWorldLocation &, const BGSWorldLocation &);
// The priority selector is passed as a 32-bit integer.
extern bool Actor_Request360LOS(Actor *, Actor *, int);
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
// The by-value handle is passed through a temporary address.
extern bool CombatThreatMap_CheckLocationForThreats(const CombatThreatMap *, const ActorHandle&,
                          const NiPoint3 &, float, float);
extern unsigned BSTArray_Add_BSTTuple_BGSWorldLocation(AllyLocations *, BGSWorldLocation, float);
extern CombatPath *CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple(Actor *, const AllyLocations &,
                                 CombatFlagsT<__int64>);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern float fCombatFindAllyAttackLocationDistanceMin_uValue_str, fCombatFindAllyAttackLocationDistanceMax_uValue_str, fCombatFindAllyAttackLocationAllyRadius_uValue_str, fCombatFindAttackLocationCheckLOSInitialTime_uValue_str,
    AITimer_fTimer;
class CombatBehaviorFindAllyAttackLocation {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckLOSTimer;
  void Enter();
};
static inline CombatController *GetController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// src: PC_PDB_2019 0x141108f80
void CombatBehaviorFindAllyAttackLocation::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget, ActorHandle(controller->hTarget)));
  AllyLocations allyLocationArray;
  controller = GetController();
  CombatGroup *group = controller->pCombatGroup;
  if (!controller->pCombatState->bTarget360LOS &&
      group->MemberArray.size > 1) {
    float detectionRange = controller->pCombatInventory->fDetectionRange;
    float maxRange = controller->pCombatInventory->fMaxRange;
    if (maxRange >= detectionRange)
      maxRange = detectionRange;
    float radius = Actor_GetRadius(spattacker.actor);
    float speed = CombatPath_CalculateSpeed_Actor(spattacker.actor, 5);
    BGSWorldLocation attackerWorldLoc;
    TESObjectREFR_GetWorldLocation(spattacker.actor, &attackerWorldLoc);
    BGSWorldLocation targetWorldLoc;
    TESObjectREFR_GetWorldLocation(sptarget.actor, &targetWorldLoc);
    if (CombatController_CheckMovement_BGSWorldLocation(controller, targetWorldLoc, maxRange)) {
      for (unsigned i = 0; i < group->MemberArray.size; ++i) {
        ActorRef spmember(group->GetMember(i).hActor);
        Actor *member = spmember.actor;
        if (!member)
          continue;
        BGSWorldLocation memberWorldLoc;
        TESObjectREFR_GetWorldLocation(member, &memberWorldLoc);
        float dist = BGSWorldLocation_GetDistanceSquared(&attackerWorldLoc, memberWorldLoc);
        if (dist < fCombatFindAllyAttackLocationDistanceMin_uValue_str * fCombatFindAllyAttackLocationDistanceMin_uValue_str ||
            dist > fCombatFindAllyAttackLocationDistanceMax_uValue_str * fCombatFindAllyAttackLocationDistanceMax_uValue_str ||
            CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(memberWorldLoc, targetWorldLoc) > maxRange * maxRange)
          continue;
        if (!(member->pCombatController &&
              controller->pCombatState->bTarget360LOS) &&
            !Actor_Request360LOS(member, sptarget.actor, DETECTION_PRIORITY_VERY_LOW))
          continue;
        if (!CombatController_CheckMovement_BGSWorldLocation(GetController(), memberWorldLoc, 0))
          continue;
        if (CombatThreatMap_CheckLocationForThreats(BSTSingletonSDMBase_pinstanceS_CombatThreatMap,
                          ActorHandle(GetController()->hAttacker),
                          memberWorldLoc.Point, radius, sqrtf(dist) / speed))
          continue;
        float extraRadius = fCombatFindAllyAttackLocationAllyRadius_uValue_str;
        BSTArray_Add_BSTTuple_BGSWorldLocation(&allyLocationArray, memberWorldLoc,
                      radius + Actor_GetRadius(member) + extraRadius);
      }
    }
  }
  if (allyLocationArray.size) {
    spPath =
        CombatPathUtilities_CreatePath_BSScrapArray_BSTTuple(spattacker.actor, allyLocationArray, CombatPathFlag(5));
    spPath->Start();
    float interval = fCombatFindAttackLocationCheckLOSInitialTime_uValue_str;
    CheckLOSTimer.fStartTime = AITimer_fTimer;
    CheckLOSTimer.fTargetTime = interval;
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend(thread);
  }
}
}   // namespace ns_CombatBehaviorFindAllyAttackLocation_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141114140  game/ai/combat/CombatBehaviorFindAttackLocation.cpp:232
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathingGoalPolicyFindAttackLocation_IsGoal {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight;
extern SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance;


struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;

    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle& tri, int index)
        : BSFastNavmeshTriHandle(tri), edge(index) {}
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;

    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle& tri, const NiPoint3& pos)
        : handle(tri), point(pos) {}
};

template<class T> class CombatFlagsT {
public:
    T value;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    enum Phase { CheckRange, CheckAttack };
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

// BSPathingLocation.h supplies the fields. Its two constructors and destructor are external.
// Q14: Each branch owns one temporary until the copy into the working location completes.
extern "C" BSPathingLocation* BSPathingLocation_ctor_BSFastNavmeshTriLocation(BSPathingLocation*, const BSFastNavmeshTriLocation&);
extern "C" BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation*, const BSPathingLocation&);
extern "C" void BSPathingLocation_dtor(BSPathingLocation*);

class PathingTemporary : public BSPathingLocation {
public:
    PathingTemporary() {}
    ~PathingTemporary() { BSPathingLocation_dtor(this); }

    const BSPathingLocation& Init(const BSFastNavmeshTriLocation& point)
    {
        return *BSPathingLocation_ctor_BSFastNavmeshTriLocation(this, point);
    }
};

class ScopedPathingLocation : public BSPathingLocation {
public:
    explicit ScopedPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor_2(this, other); }
    ~ScopedPathingLocation() { BSPathingLocation_dtor(this); }
};

class BSUtilities {
public:
    static void RotateVector(const NiPoint3& offset, float angle, NiPoint3& out, unsigned axis);
};

class CombatUtilities {
public:
    static bool CanTraverseEdge(const BSFastNavmeshEdgeHandle& edge, unsigned char flags);
    static bool FindValidNavmeshLocation(BSPathingLocation& from, float radius, unsigned char flags,
                                         BSPathingLocation& out);
    static bool CalculateExactLOS(Actor* actor, TESObjectREFR* target, const NiPoint3& origin,
                                  const NiPoint3& end, int filter);
};

class CombatPositionMap {
public:
    bool CheckLOF(Actor* actor, const NiPoint3& point) const;
};

class CombatThreatMap {
public:
    bool CheckLocationForThreats(ActorHandle actor, const NiPoint3& point, float radius, float time) const;

    bool CheckArrival(const ActorHandle& handle, const NiPoint3& point, float radius, float time) const
    {
        // Q14: The engine's nontrivial handle copy is passed indirectly on x64.
        // BSPointerHandle.h has only the layout, so pass a reference to the caller's private copy.
        typedef bool (CombatThreatMap::*Check)(const ActorHandle&, const NiPoint3&, float, float) const;
        Check check = reinterpret_cast<Check>(&CombatThreatMap::CheckLocationForThreats);
        return (this->*check)(handle, point, radius, time);
    }
};

extern "C" CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern "C" CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class CombatPathingRequest {
public:
    unsigned char requestState[0x10];
    BSPathingLocation start;
    unsigned char constraints[0x80];
    float radius;
    unsigned char actorData[0x18];
    unsigned char traversalFlags;
    unsigned char pathData[0x63];
    ActorHandle actor;

    float GetSpeed() const;
};

template<class Node, class Edge>
class AStarNode {
public:
    float cost;
    float heuristic;
    Node node;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
};

class CombatNavmeshSearch {
public:
    unsigned char searchState[0x118];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* fallback;
    unsigned char policyState[0x50];
    CombatPathingRequest* request;
};

struct AttackLocationChecks {
    unsigned short flags;
    bool checked;
    AttackLocationChecks() : flags(0), checked(false) {}
};

class CombatAimController {
    struct Methods {
        void (*beforeCheck[7])();
        bool (*CheckLocation)(const CombatAimController*, AttackLocationChecks&, const NiPoint3&);
        void (*beforeGetTarget[4])();
        const NiPoint3& (*GetTarget)(const CombatAimController*);
    };

    Methods* methods;
    unsigned char targetState[0x10];

public:
    NiPoint3 position;
    bool CheckLocation(AttackLocationChecks& checks, const NiPoint3& point) const
    {
        return methods->CheckLocation(this, checks, point);
    }

    const NiPoint3& GetTarget() const { return methods->GetTarget(this); }
};

namespace BSCRC32 {
void GenerateCRC(unsigned& hash, unsigned key, unsigned seed);
}

template<class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template<class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned Hash(Key key) const
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};


template<class Key, class Value, template<class, class> class Storage, class Hash, class Allocator, unsigned MinimumSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Hash HashPolicy;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;

public:
    struct NoOpPreviousValueFunctor {};

    template<class Previous>
    bool SetAt(Entry* table, unsigned hash, const Key& key, const Value& value, Previous& onPrevious);

    bool QContainsKey(const Entry* table, unsigned hash, const Key& key) const
    {
        if (table) {
            const Entry* entry = &table[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key)
                        return true;
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return false;
    }
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;
    unsigned allocatorState;
    Entry* entries;

    void Rehash();

public:
    bool QContainsKey(const Key& key) const
    {
        return Kernel::QContainsKey(entries, this->Hash(key), key);
    }

    // Q14: Inline the retry loop around the kernel insertion.
    __forceinline void SetAt(const Key& key, const Value& value, unsigned hash)
    {
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(entries, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<unsigned, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage> CombatEntry;
typedef BSTScatterTableTraits<unsigned, CombatNavmeshSearchNode, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<CombatEntry>, 8> CombatTraits;

template<>
class BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable> {
    unsigned char mapState[8];
    BSTScatterTableBase<CombatTraits> table;

public:
    bool QContainsKey(const unsigned& key) const { return table.QContainsKey(key); }

    // Q14: Compute the hash once before any retries.
    __forceinline void SetAt(const unsigned& key, const CombatNavmeshSearchNode& value, unsigned hash)
    {
        table.SetAt(key, value, hash);
    }
    unsigned Hash(unsigned key) const { return table.Hash(key); }
};

static_assert(sizeof(BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable>) == 48, "Node map layout");
static_assert(sizeof(CombatEntry) == 56, "combat scatter entry layout");

class CombatPathingGoalPolicy {
protected:
    CombatNavmeshSearch* search;
    unsigned char goalState[0x10];
public:
    enum RESULT { ContinueSearch, Goal, Candidate = 3 };
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
protected:
    NiPoint3 target;
};

struct CombatRange {
    float minimum;
    float maximum;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicyLocation {
    NiPointer<CombatAimController> spAimController;
    CombatRange OptimalRange;
    CombatRange MaximumRange;
    NiPointer<Actor> spAttacker;
    NiPointer<Actor> spTarget;
    NiPoint3 LOSLocationOffset;
    NiPoint3 GoalLocation;
    BSTHashMap<unsigned, CombatNavmeshSearchNode, BSTDefaultScatterTable> NodeMap;

    static float Square(float value) { return value * value; }

    // Q14: Inline the range test in the first search phase.
    __forceinline bool InRange(const NiPoint3& point) const
    {
        const NiPoint3 delta = point - target;
        const float distance = delta.Dot(delta);
        return distance >= Square(MaximumRange.minimum) && distance <= Square(MaximumRange.maximum);
    }

    // Q14: Build the firing position before the target lookup.
    bool CheckLOS(Actor* source, TESObjectREFR* targetRef, const NiPoint3& origin) const
    {
        return CombatUtilities::CalculateExactLOS(source, targetRef, origin, spAimController->GetTarget(), -1);
    }

protected:
    unsigned CalculateKey(const NiPoint3& point);

public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);
};

static_assert(sizeof(CombatNavmeshSearchNode) == 40, "Search node layout");
static_assert(sizeof(CombatPathingGoalPolicyFindAttackLocation) == 152, "Attack location policy layout");

// src: PC_PDB_2019 0x141114140
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindAttackLocation::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    RESULT result = ContinueSearch;
    const BSFastNavmeshTriLocation& tri = arNode;

    switch (arNode.ucGoalIndex) {
    case CombatNavmeshSearchNode::CheckRange:
        if (search->fallback->parent) {
            const NiPoint3 delta = tri.point - search->request->start.Location;
            const float distance = delta.Dot(delta);
            if (distance > Square(fCombatFindAttackLocationMinimumDistance.Float()))
                result = InRange(tri.point) ? Candidate : ContinueSearch;
        }
        break;

    case CombatNavmeshSearchNode::CheckAttack: {
        NiPoint3 exitLocation;
        bool useExit = false;
        if (tri.point.z - target.z > fCombatFindAttackLocationLedgeHeight.Float()) {
            const int edge = tri.handle.mesh->FindExitEdge(tri.handle.triangle, tri.point, target, exitLocation);
            if (edge >= 0) {
                const unsigned char flags = search->request->traversalFlags;
                if (!CombatUtilities::CanTraverseEdge(BSFastNavmeshEdgeHandle(tri.handle, edge), flags))
                    useExit = true;
            }
        }

        ScopedPathingLocation pathLocation(useExit
            ? PathingTemporary().Init(BSFastNavmeshTriLocation(tri.handle, exitLocation))
            : PathingTemporary().Init(tri));
        CombatPathingRequest* request = search->request;
        if (CombatUtilities::FindValidNavmeshLocation(pathLocation, request->radius, request->traversalFlags, pathLocation)) {
            const unsigned key = CalculateKey(pathLocation.Location);
            // Q14: Keep the key passed by reference to the table separate from the hash input.
            const unsigned uikey = key;
            if (!NodeMap.QContainsKey(key) && BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CheckLOF(spAttacker, pathLocation.Location)) {
                request = search->request;
                // Q14: Capture the cost and actor data before the speed query.
                const float cost = arNode.fDistance;
                CombatThreatMap* threats = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
                const float radius = request->radius;
                const ActorHandle handle = request->actor;
                if (!threats->CheckArrival(handle, pathLocation.Location, radius, cost / request->GetSpeed())) {
                    AttackLocationChecks checks;
                    if (spAimController->CheckLocation(checks, pathLocation.Location)) {
                        NiPoint3 losOffset = NiPoint3::ZERO;
                        BSUtilities::RotateVector(LOSLocationOffset,
                            -(spAimController->position - pathLocation.Location).GetUnclampedZAngleFromVector(), losOffset, 2);
                        if (CheckLOS(spAttacker, spTarget, pathLocation.Location + losOffset)) {
                            GoalLocation = pathLocation.Location;
                            result = Goal;
                        }
                    }

                    // Avoid testing this location again even when its line of sight was blocked.
                    NodeMap.SetAt(uikey, arNode, NodeMap.Hash(key));
                }
            }
        }
        break;
    }
    }

    return result;
}
}   // namespace ns_CombatPathingGoalPolicyFindAttackLocation_IsGoal
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
