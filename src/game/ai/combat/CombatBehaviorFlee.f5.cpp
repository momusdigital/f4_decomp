// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"
#include <type_traits>
#include "Setting.h"
#include "shared/CombatPathDestinationNone.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContextChild.h"
#include "types/TESObjectCELL.h"
#include "types/CombatBehaviorContextFlee.h"

// @f4 0x14113c060  game/ai/combat/CombatBehaviorFlee.cpp:530
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFlee_Enter {
class CombatPath;
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  void Release(T *p) { if (p) p->DecRefCount(); }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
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
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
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
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};


extern float AITimer_fTimer, fCombatFleeDistanceInterior_uValue_str, fCombatFleeDistanceExterior_uValue_str;
extern const float real_40800000;
extern bool TESObjectREFR_GetInterior(const TESObjectREFR *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR *, const TESObjectREFR *);
extern bool Actor_DoesSwim(const Actor *);
extern void CombatBehaviorContextFlee_AddFleeAvoidNodes(class CombatPath *, float);
class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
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
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatFlagsT {
public:
  T flags;
};

struct PathState {
  char pathData[0xba];
  unsigned short pathFlags;
  char movementData[0x20];
  unsigned char movementFlags;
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
  virtual PathState *GetState();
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
struct CombatPathingGoalPolicy {
  class CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
struct CombatPathingGoalPolicyFlee : CombatPathingGoalPolicy {
  NiPoint3 TargetLocation;
  float fFleeDistance;
  CombatPathingGoalPolicyFlee(const NiPoint3 &target, float distance)
      : TargetLocation(target), fFleeDistance(distance) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFlee> FleeRequest;
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(Actor *, const FleeRequest &,
                                 const CombatPathDestinationNone &,
                                 CombatFlagsT<__int64>);
struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FleePriority = 5 };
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
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  // The constructor takes the current controller as an opaque pointer.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // Allocation failure skips the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class CombatBehaviorFleeBase {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAim;
};
class CombatBehaviorFlee : public CombatBehaviorFleeBase {
public:
  float fAvoidNodeCost;
  void Enter();
};

// src: PC_PDB_2019 0x14113c060
void CombatBehaviorFlee::Enter() {
  CombatController *state = CurrentController();
  ActorRef spattacker(
      ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
  state = CurrentController();
  ActorRef sptarget(
      ActorSource(state->spCachedTarget, ActorHandle(state->hTarget)));
  float range = TESObjectREFR_GetInterior(spattacker.actor) ? fCombatFleeDistanceInterior_uValue_str : fCombatFleeDistanceExterior_uValue_str;
  float dist2 = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(spattacker.actor, sptarget.actor);
  if (dist2 > range * range * real_40800000) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else {
    CombatPathingGoalPolicyFlee fleePolicy(sptarget.actor->data.Location,
                                           sqrtf(dist2) + range);
    CombatPathDestinationNone destination;
    CombatFlagsT<__int64> parameters = {7};
    CombatPath *path = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(
        spattacker.actor, FleeRequest(fleePolicy, CombatPathingSearchPolicyStandard()),
        destination, parameters);
    spPath = path;
    CombatBehaviorContextFlee_AddFleeAvoidNodes(spPath.ptr, fAvoidNodeCost);
    spPath.ptr->GetState()->pathFlags |= 1;
    CombatPath *fleePath = spPath.ptr;
    bool walk = Actor_DoesSwim(spattacker.actor);
    PathState *movement = fleePath->GetState();
    if (walk)
      movement->movementFlags |= 2;
    else
      movement->movementFlags &= ~2;
    spPath.ptr->Start();
    spAim = new CombatDisableAimController(
        CurrentController(), CombatDisableAimController::FleePriority,
        CommandFlag(0));
    CombatDisableAimController *aim = spAim.ptr;
    if (AITimer_fTimer - aim->UpdateTimer.fStartTime >=
            aim->UpdateTimer.fTargetTime &&
        aim->IsClear(1))
      aim->Update();
  }
}
}   // namespace ns_CombatBehaviorFlee_Enter
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")

// @f4 0x14113c7d0  game/ai/combat/CombatBehaviorFlee.cpp:675
namespace ns_CombatBehaviorHide_Update {



template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle;


template <class T, class M>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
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

    T* operator->() const { return m_pObject; }

    // Resolve a handle into this pointer: the handle is read after the object it names is made.
    __forceinline void Resolve(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        m_pObject = 0;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};


template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


class Actor;
class TESObjectREFR;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry
{
    unsigned int uiBits;         // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject) throw()
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x88, 8>::type RefData;             // +0x030
    TESObjectCELL* pParentCell;                                       // +0x0b8
};

class Actor : public TESObjectREFR
{
public:
    bool IsPlayerTeammate() const { return ((uiBoolBits >> 26) & 1) != 0; }

    std::aligned_storage<0x210, 8>::type ActorData;          // +0x0c0
    unsigned int uiBoolBits;                                 // +0x2d0
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern Actor* pPlayer_2;

extern SettingT<GameSettingCollection> fCombatAnticipateTime;
extern SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance;
extern SettingT<GameSettingCollection> fCombatHideFailedTargetDistance;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax;
extern SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    __forceinline void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float GetTime() const { return fTimeStamp; }
    float fTimeStamp;
};


class CombatState
{
public:
    // src: PC_PDB_2019 0x14108d7a0
    const NiPoint3& GetTargetLocation() const throw();
    AITimeStamp GetLastDamaged() const { return LastDamagedTimeStamp; }
    AITimeStamp GetLastAttacked() const { return LastAttackedTimeStamp; }

    std::aligned_storage<0x27, 1>::type StateData;           // +0x000
    bool bTargetLOS;                                         // +0x027
    std::aligned_storage<0x34, 4>::type StateData028;        // +0x028
    AITimeStamp LastAttackedTimeStamp;                       // +0x05c
    AITimeStamp LastDamagedTimeStamp;                        // +0x060
};

class CombatController
{
public:
    std::aligned_storage<0x48, 8>::type ControllerData;      // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ControllerData050;   // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ControllerData070;  // +0x070
    Actor* pCachedAttacker;                                  // +0x178
    Actor* pCachedTarget;                                    // +0x180
};

class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

class CombatBehaviorThread
{
public:
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend() throw();
    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed) throw();

    std::aligned_storage<0x158, 8>::type ThreadData;         // +0x000
    CombatBehaviorController* pController;                   // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatUtilities
{
public:
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef, TESObjectREFR* apTarget, float afTime) throw();
    static float GetAttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) throw();
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apTarget) throw();
};

class CombatCoverLocation;

inline float Square(float afValue) { return afValue * afValue; }

struct CheckDistanceProxy
{
    CheckDistanceProxy(float afDistSq, float afExtents) : fDistSq(afDistSq), fExtents(afExtents) {}
    bool operator<(float afDist) const { float f = fExtents + afDist; return fDistSq < f * f; }
    float fDistSq;
    float fExtents;
};
inline CheckDistanceProxy CheckDist(const TESObjectREFR* a, const TESObjectREFR* b)
{
    return CheckDistanceProxy(
        CombatUtilities::CalculateDistanceSquared(a, b),
        CombatUtilities::GetAttackerTargetExtents(a, b));
}
inline bool operator>(float afDist, const CheckDistanceProxy& arProxy)
{
    float f = arProxy.fExtents + afDist;
    return arProxy.fDistSq < f * f;
}


namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor) throw();
    bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCover, const NiPoint3& arLocation) throw();
}

// An actor named by the controller: its cached pointer, and the handle to resolve when there is none.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, ActorHandle ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle)
    {
    }

    T* pPointer;
    ActorHandle hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer.m_pObject;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    ~CombatHandlePtr()
    {
        T* const p = spPointer.m_pObject;
        if (p)
            p->DecRefCount();
    }

    NiPointer<T> spPointer;
    T* pPointer;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        CombatController* const pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        return CombatHandlePtrProxy<Actor>(pController->pCachedAttacker, pController->hAttacker);
    }
    static CombatHandlePtrProxy<Actor> GetTarget()
    {
        CombatController* const pController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        return CombatHandlePtrProxy<Actor>(pController->pCachedTarget, pController->hTarget);
    }
};



template <class TContext>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};


// src: PC_PDB_2019 CombatBehaviorHide  (game/ai/combat/combatbehaviorflee.h)
class CombatBehaviorHide : public CombatBehaviorContextAction<CombatBehaviorContextFlee>
{
public:
    void Update();

    AITimer HideTimer;                // +0x000
    AITimer CheckHideTimer;           // +0x008
};

// src: PC_PDB_2019 0x14113c7d0
void CombatBehaviorHide::Update()
{
    if (HideTimer.Elapsed())
    {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
    else if (CheckHideTimer.Elapsed())
    {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetAttacker());
        CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetTarget());
        CombatState* const pState = CombatBehaviorAccessors::GetCombatController()->pCombatState;

        bool bFailed = false;
        if (sptarget.pPointer)
        {
            if (pState->bTargetLOS)
            {
                const float fDistance = CombatUtilities::CalculateAnticipatedDistanceSquared(
                    spattacker.pPointer, sptarget.pPointer, fCombatAnticipateTime.uValue.f);
                const float fBuffer = fCombatHideFailedTargetLOSDistance.uValue.f;
                const float fMin = CombatUtilities::GetAttackerTargetExtents(spattacker.pPointer, sptarget.pPointer) + fBuffer;
                if (!(fDistance >= fMin * fMin))
                    bFailed = true;
            }
            else
            {
                const float fBuffer = fCombatHideFailedTargetDistance.uValue.f;
                if (CheckDist(spattacker.pPointer, sptarget.pPointer) < fBuffer)
                    bFailed = true;
            }
        }

        if (!bFailed)
        {
            CombatCoverLocation* const pCover = CombatCoverActorUtilities::GetCoverLocation(*spattacker.pPointer);
            if (spattacker.pPointer->IsPlayerTeammate())
            {
                const float fMax = pCover ? fCombatHidePlayerTeammateDistanceMax.uValue.f
                                          : fCombatHidePlayerTeammateDistanceMid.uValue.f;
                if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, pPlayer_2) > fMax * fMax)
                    bFailed = true;
            }
            if (!bFailed)
            {
                if (pState->GetLastDamaged().GetTime() > HideTimer.fStartTime)
                {
                    bFailed = true;
                }
                else
                {
                    if (pState->GetLastAttacked().GetTime() > HideTimer.fStartTime)
                    {
                        if (!pCover
                            || !CombatCoverActorUtilities::CheckCoverSafe(spattacker.pPointer, pCover,
                                                                          pState->GetTargetLocation()))
                            bFailed = true;
                    }
                }
            }
        }

        if (bFailed)
        {
            CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
            pThread->SetFailed(true);
            pThread->Ascend();
        }
        CheckHideTimer.Reset(0.5f);
    }
}
}   // namespace ns_CombatBehaviorHide_Update
