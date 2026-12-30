// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <intrin.h>
#include <type_traits>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include <cstdint>
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CombatProblematicTargets.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyWithdraw.h"
#include "BSScrapArray.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/BSPathingRequest.h"
#include "BSPathingLocation.h"
#include "shared/CombatState.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"
#include "types/CombatActorHitEvent.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatMeleeAttackEvent.h"
#include "types/CombatPathingGoalPolicyStandard.h"

// @f4 0x14084b830  game/ai/combat/CombatBehaviorChargingMovement.cpp:2481
namespace ns_CombatBehaviorAnimate_Update {
class TESObjectCELL;


class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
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
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorFields[0x128 - 0xc0];
  struct Movement {
    struct Methods {
      void *previous[5];
      float (*speed)(Movement *) throw();
    } *methods;
  } movement;
  void StopMoving(float) throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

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
  void Restart() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
struct AITimer {
  float fStartTime, fTargetTime;
  bool IsSet() const { return !(fTargetTime <= -FLT_MAX); }
  bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  void Start(float t) {
    fStartTime = AITimer_fTimer;
    fTargetTime = t;
  }
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  virtual void Start();
  virtual void Pause();
  virtual void Resume();
  virtual void Update() throw();
  long refs;
  unsigned flags, hActor, eState;
};
class ActionInput {
public:
  struct Data {
    float value;
    Data() throw() : value(0.0f) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { AOE_ATTACK = 32 };
  CombatAnimation(Actor *, ANIM, ActionInput::Data) throw();
  ~CombatAnimation() throw();
  bool Check() throw();
  bool Execute() throw();
  bool GetEventData(const BSFixedString &, float &) throw();
  unsigned __int64 ActionData[12];
  unsigned __int64 ClipData[4];
  unsigned eState;
};

extern const BSFixedString FixedStrings_strIdleStopEvent;
extern const float DEG_1_CombatBehaviorChargingMovement, fCombatChargingMaxTurnAngle_uValue_str;
extern float CombatUtilities_GetAngleToTarget(Actor *, Actor *, float &) throw();
class CombatDisableActionController;
class CombatBehaviorAnimate {
  CombatPath *spPath;
  CombatDisableActionController* spDisableActionController;
  AITimer fAnimTimer;
  CombatAnimation::ANIM eAnimation;
  ActionInput::Data ActionData;
  bool bTurnTowardTarget;

public:
  void Update() throw();
};
// src: PC_PDB_2019 0x14084b830
void CombatBehaviorAnimate::Update() throw() {
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  if (fAnimTimer.IsSet()) {
    if (fAnimTimer.Elapsed())
      CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  if (spPath)
    spPath->Update();
  if (bTurnTowardTarget && !CombatBehaviorController_pCurrentThread->Context()->CheckMoveTarget()) {
    CombatBehaviorController_pCurrentThread->Fail();
    return;
  }
  if (bTurnTowardTarget && spPath && spPath->eState == 6) {
    CombatBehaviorController_pCurrentThread->Ascend();
    return;
  }
  if (spPath && spPath->eState >= 1 && spPath->eState <= 4)
    return;
  ActorRef sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->Target());
  if (!spattacker.actor || !sptarget.actor)
    return;
  if (bTurnTowardTarget) {
    float fjunk = 0;
    if (fabsf(CombatUtilities_GetAngleToTarget(spattacker.actor, sptarget.actor, fjunk)) >
        DEG_1_CombatBehaviorChargingMovement * fCombatChargingMaxTurnAngle_uValue_str) {
      CombatBehaviorController_pCurrentThread->Restart();
      return;
    }
  }
  if (spattacker.actor->movement.methods->speed(&spattacker.actor->movement) <
      5.f) {
    CombatAnimation anim(spattacker.actor, eAnimation, ActionData);
    if (anim.Check()) {
      float ftime = 1.f;
      anim.GetEventData(FixedStrings_strIdleStopEvent, ftime);
      anim.Execute();
      fAnimTimer.Start(ftime);
    } else
      CombatBehaviorController_pCurrentThread->Ascend();
  } else
    spattacker.actor->StopMoving(1.f);
}
}   // namespace ns_CombatBehaviorAnimate_Update

// @f4 0x14084c070  game/ai/combat/CombatBehaviorChargingMovement.cpp:2640
namespace ns_CombatBehaviorAOEAttack_Update {
// CombatBehaviorAOEAttack::Update (0x14084c070, 1131 bytes).
// src: PC_PDB_2019 0x14084c070
//
// One behaviour step of the area attack: while the attack timer runs the explosion is spawned at
// the attacker's location when the timer elapses, otherwise the charging path is stepped and the
// action attacks, stops the path, restarts or fails depending on how far the target still is.




template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle;


template <class T, class M>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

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

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut) throw();
};

// src: modding community form layout
class TESFileArray;

class TESBoundObject;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace() throw();
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abUseCenter,
                                     bool abIgnoreZ, bool abUse3D) const throw();

    std::aligned_storage<0x88, 8>::type RefData;             // +0x030
    TESObjectCELL* pParentCell;                              // +0x0b8
};

class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d704e0
    const NiPoint3& GetLocationOnActor() const throw();

    std::aligned_storage<0x70, 8>::type ActorData;           // +0x0c0
};

// The width the combat AI reaches an actor at (Actor::GetActorWidthOrRefDiameter).
float Actor_GetWidth(Actor* apActor) throw();

// TESObjectREFR::Activate-style trigger of the spawned explosion.
void TESForm_SetIgnoreFriendlyHits(TESObjectREFR* apRef, bool abFlag) throw();

// src: PC_PDB_2019 TESDataHandler  (shared/tesfile/tesdatahandler.h)
class TESDataHandler
{
public:
    // src: PC_PDB_2019 0x140114fe0
    ObjectRefHandle CreateExplosionAtLocation(TESBoundObject* apObject, const NiPoint3& arLocation,
                                              const NiPoint3& arDirection, TESObjectCELL* apCell,
                                              TESWorldSpace* apWorldSpace) throw();
};

// The data handler singleton, the explosion the area attack spawns and the direction it uses.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESBoundObject* DeathclawAOEAttackExplosion_pForm;
extern const NiPoint3 NiPoint3_UNIT_Z;

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// AITimer::fTimer, the AI clock the timers are stamped from, and the target time that means
// "not running" (-FLT_MAX), are static members of AITimer.
extern float AITimer_fTimer;
extern float real_ff7fffff;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline bool Running() const { return real_ff7fffff < fTargetTime; }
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
    float fTime;
};


// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(float afData) { fData = afData; }

        union
        {
            volatile float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_AreaAttack = 0x20
    };

    // src: PC_PDB_2019 0x140ff9600
    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
    // src: PC_PDB_2019 0x140863280
    ~CombatAnimation() throw();

    // src: PC_PDB_2019 0x140ff98b0
    bool Check() throw();
    // src: PC_PDB_2019 0x140ff9b40
    bool GetEventData(const BSFixedString& arEventName, float& arfTime) throw();
    // src: PC_PDB_2019 0x140ff98d0
    bool Execute() throw();

    std::aligned_storage<0x88, 8>::type AnimationData;        // +0x000

private:
    CombatAnimation(const CombatAnimation&);
};

// The event the area attack reads its animation time from, the attack interval and the two
// distance factors the reach is built from.
extern const BSFixedString FixedStrings_strAttackStopEvent;
extern float real_3f800000;
extern float fCombatChargingAOEAttackRange_uValue_str;
extern float fCombatChargingAOEAttackCloseEnoughRatio_uValue_str;
extern float fCombatChargingAOEAttackRechargeTime_uValue_str;


// src: PC_PDB_2019 0x1411d8f80
class CombatPath : public NiRefObject
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void CheckFinalPathSegment();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual const BSPathingRequest* QPathingRequest() const;

    // src: PC_PDB_2019 0x1411d9300
    void Stop() throw();

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};


class CombatController
{
public:
    std::aligned_storage<0x48, 8>::type ContextData;         // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ContextData050;      // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;     // +0x070
    Actor* spCachedAttacker;                                  // +0x178
    Actor* spCachedTarget;                                    // +0x180
};

class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;        // +0x000
    CombatController* pCombatController;                       // +0x068
};

// One context on the behaviour thread's context stack: where the context's data sits in the
// thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiContextType;                        // +0x000
    unsigned int uiContextOffset;                            // +0x008
    unsigned int uiContextSize;                              // +0x00c
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018 (the local entries, when
                                                             //         bit 31 of the capacity is set)
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
public:
    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed) throw();
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend() throw();
    // src: PC_PDB_2019 0x1410c7cb0
    void Restart() throw();

    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorController* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatDisableAimController;



// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    // src: PC_PDB_2019 0x140848320
    bool CheckMoveTarget() const throw();
    // src: PC_PDB_2019 0x140847270
    float CalcAOEAttackChance() const throw();

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    ObjectRefHandle hDynamicObjectThatTargetIsNear;                 // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->spCachedAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->hTarget;
    }
    static Actor* GetCachedTarget()
    {
        return CombatBehaviorController_pCurrentThread->pContextData->pCombatController->spCachedTarget;
    }

    // The attacker of the step: the context's cached pointer, or the one its handle resolves to.
    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pActor = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pActor = arAttacker.spActor.m_pObject;
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
        return arAttacker.pActor;
    }

    // The target of the step; arpAcquired is the pointer the step has to release.
    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget, Actor*& arpAcquired)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hContext);
        arpAcquired = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpAcquired = arTarget.spActor.m_pObject;
            arTarget.pActor = arpAcquired;
        }
        else
        {
            arTarget.pActor = kRef.pActor;
        }
        return arTarget.pActor;
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    __forceinline static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer +
            pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }
};


template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    // src: PC_PDB_2019 0x140872590
    TContext* GetContext() const throw();
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorAOEAttack  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorAOEAttack :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>
{
public:
    void Update();

    NiPointer<CombatDisableAimController> spAimController;          // +0x000
    NiPointer<CombatPath> spPath;                                   // +0x008
    AITimer fAOEAttackTimer;                                        // +0x010
};

// src: PC_PDB_2019 0x14084c070
void CombatBehaviorAOEAttack::Update()
{
    CombatActorPtr spattacker;
    Actor* const pAttacker = CombatBehaviorAccessors::GetAttacker(spattacker);

    if (fAOEAttackTimer.Running())
    {
        if (fAOEAttackTimer.Elapsed())
        {
            TESBoundObject* const pExplosionObject = DeathclawAOEAttackExplosion_pForm;
            TESObjectCELL* const pCell = pAttacker->pParentCell;
            TESDataHandler* const pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;

            NiPointer<TESObjectREFR> spexplosion;
            spexplosion.Resolve(pDataHandler->CreateExplosionAtLocation(
                pExplosionObject, pAttacker->GetLocationOnActor(), NiPoint3_UNIT_Z, pCell,
                pAttacker->GetWorldspace()));

            TESObjectREFR* const pExplosion = spexplosion.m_pObject;
            if (pExplosion)
                TESForm_SetIgnoreFriendlyHits(pExplosion, true);

            CombatBehaviorController_pCurrentThread->Ascend();

            if (pExplosion)
                pExplosion->DecRefCount();
            goto Done;
        }
    }
    else
    {
        spPath->Update();

        if (spPath->eState != 6 && CombatBehaviorAccessors::GetCurrentContext()->CheckMoveTarget())
        {
            CombatActorPtr sptarget;
            Actor* pAcquiredTarget;
            Actor* const pTarget = CombatBehaviorAccessors::GetTarget(sptarget, pAcquiredTarget);

            if (pAttacker && pTarget)
            {
                const float fReachBonus = fCombatChargingAOEAttackRange_uValue_str;
                const float fReach =
                    Actor_GetWidth(pTarget) + Actor_GetWidth(pAttacker) + fReachBonus;
                const float fDistanceSq =
                    pTarget->GetDistanceSqFromReference(pAttacker, false, false, true);

                if (spPath->eState - 1 <= 3)
                {
                    float fStopDistance = fCombatChargingAOEAttackCloseEnoughRatio_uValue_str * fReach;
                    fStopDistance *= fStopDistance;
                    if (fDistanceSq <= fStopDistance)
                        spPath->Stop();
                }
                else if (fDistanceSq > fReach * fReach)
                {
                    if (GetContext()->CalcAOEAttackChance() > 0.0f)
                    {
                        CombatBehaviorController_pCurrentThread->Restart();
                    }
                    else
                    {
                        CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
                        pThread->SetFailed(true);
                        pThread->Ascend();
                    }
                }
                else
                {
                    CombatAnimation attackAnim(pAttacker, CombatAnimation::ANIM_AreaAttack,
                                               ActionInput::Data(0.0f));
                    if (attackAnim.Check())
                    {
                        float ftime = real_3f800000;
                        attackAnim.GetEventData(FixedStrings_strAttackStopEvent, ftime);
                        attackAnim.Execute();
                        fAOEAttackTimer.Reset(ftime);
                        GetContext()->AllowAOEAttack.fTime = AITimer_fTimer + fCombatChargingAOEAttackRechargeTime_uValue_str;
                    }
                    else
                    {
                        CombatBehaviorController_pCurrentThread->Ascend();
                    }
                }
            }
            else
            {
                CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
                pThread->SetFailed(true);
                pThread->Ascend();
            }

            if (pAcquiredTarget)
                pAcquiredTarget->DecRefCount();
        }
        else
        {
            CombatBehaviorThread* const pThread = CombatBehaviorController_pCurrentThread;
            pThread->SetFailed(true);
            pThread->Ascend();
        }
    }

Done:
    Actor* const pAcquiredAttacker = spattacker.spActor.m_pObject;
    if (pAcquiredAttacker)
        pAcquiredAttacker->DecRefCount();
}
}   // namespace ns_CombatBehaviorAOEAttack_Update

// @f4 0x1408517b0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1073
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatChargingSearchData_Setup {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

float NiPoint3_UnitizeGetLength(NiPoint3* apPoint) throw();         // NiPoint3::UnitizeGetLength
float NiPoint3_GetZAngleFromVector(const NiPoint3* apPoint) throw();   // NiPoint3::GetZAngleFromVector
// Tuning constants of the charge search (their names are not in the symbol map).
extern const float fCombatChargingGoalAngleNear_uValue_str;   // 180: the default search angle
extern const float fCombatChargingNearDistance_uValue_str;   // 384: the extra distance before a charge is searched
extern const float fCombatChargingGoalAngleFarMinDistance_uValue_str;   // 384: the distance mapped to the smallest angle
extern const float fCombatChargingGoalAngleFarMaxDistance_uValue_str;   // 1024: the distance mapped to the largest angle
extern const float fCombatChargingGoalAngleFarMin_uValue_str;   // 10: the smallest angle
extern const float fCombatChargingGoalAngleFarMax_uValue_str;   // 30: the largest angle

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

// src: PC_PDB_2019 (CombatChargingSearchData; the member names past the points are reasoned)
class CombatChargingSearchData
{
public:
    void Setup(const NiPoint3& arStart, const NiPoint3& arEnd);

    char cData00[0x10];
    NiPoint3 kStart;            // 0x10
    NiPoint3 kEnd;              // 0x1C
    NiPoint3 kDirection;        // 0x28
    char cData34[0x0C];
    float fHeading;             // 0x40
    float fSearchAngle;         // 0x44
    float fSearchTime;          // 0x48
    float fDistance;            // 0x4C
    float fMinDistance;         // 0x50
    float fMinChargeDistance;   // 0x54
};

// src: PC_PDB_2019 0x1408517b0
void CombatChargingSearchData::Setup(const NiPoint3& arStartLocation, const NiPoint3& arGoalLocation)
{
    kStart = arStartLocation;
    kEnd = arGoalLocation;
    kDirection = kStart - kEnd;
    fDistance = NiPoint3_UnitizeGetLength(&kDirection);
    fHeading = NiPoint3_GetZAngleFromVector(&kDirection);
    fSearchAngle = fCombatChargingGoalAngleNear_uValue_str;
    fSearchTime = 0.0f;
    if (fDistance > fMinChargeDistance + fCombatChargingNearDistance_uValue_str)
    {
        fMinDistance = fMinDistance < fDistance ? fMinDistance : fDistance;
        fSearchAngle = MapRangeClamped(fDistance, fCombatChargingGoalAngleFarMinDistance_uValue_str, fCombatChargingGoalAngleFarMaxDistance_uValue_str, fCombatChargingGoalAngleFarMin_uValue_str, fCombatChargingGoalAngleFarMax_uValue_str);
    }
}
}   // namespace ns_CombatChargingSearchData_Setup
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1408535e0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1859
float GetAngleDelta(float, float);

extern float fCombatChargingWithdrawTurnTolerance_uValue_str;
extern float fCombatChargingWithdrawTurnCostMult_uValue_str;
extern float DEG_TO_RAD_CombatBehaviorChargingMovement;

// src: PC_PDB_2019 0x1408535e0
float CombatPathingSearchPolicyWithdraw::CalculateCost(CombatNavmeshSearchNode const & arStartLocation, CombatNavmeshSearchNode const & arEndLocation, BSFastNavmeshEdgeHandle const & arConnection, float afDistance)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arStartLocation;
    uint8_t * a2 = (uint8_t *)&arEndLocation;
    uint8_t * a3 = (uint8_t *)&arConnection;
    float v1;
    float v2;
    float v3;
    struct { float f0; float f1; float f2; } m_s38;

    v1 = ((CombatPathingSearchPolicyStandard *)(self))->CalculateCost(*(CombatNavmeshSearchNode const *)(a1), *(CombatNavmeshSearchNode const *)(a2), *(BSFastNavmeshEdgeHandle const *)(a3), afDistance);
    v3 = DEG_TO_RAD_CombatBehaviorChargingMovement * fCombatChargingWithdrawTurnTolerance_uValue_str;
    m_s38.f0 = *(float *)(a2 + 0x10) - *(float *)(a1 + 0x10);
    m_s38.f1 = *(float *)(a2 + 0x14) - *(float *)(a1 + 0x14);
    m_s38.f2 = *(float *)(a2 + 0x18) - *(float *)(a1 + 0x18);
    v2 = ((NiPoint3 *)((uint8_t *)&m_s38.f0))->GetZAngleFromVector();
    v2 = GetAngleDelta(v2, *(float *)(self + 0x18));
    v2 = fabs(v2) - v3;
    if (v2 > 0.0f) {
        v1 = v1 * ((v2 / (3.1415927f - v3)) * (fCombatChargingWithdrawTurnCostMult_uValue_str - 1.0f) + 1.0f);
    }
    return v1;
}

// @f4 0x140868e10  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct ChargeTunnelCostPolicy {
  char state[0x58];
  float fallback;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct ChargeTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x208 - 0x178];
  ChargeTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyCharge_CalculateCost(const ChargeTunnelCostPolicy &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float ChargeTunnelCostPolicy::price(const CombatNavmeshSearchNode &parent,
                                           const CombatNavmeshSearchNode &location,
                                           const BSFastNavmeshEdgeHandle &edge,
                                           float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyCharge_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Charge goal and Charge tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(ChargeTunnelSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140869090  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct ChargeCostPolicy {};
struct ChargeSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x208 - 0x178];
  ChargeCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyCharge_CalculateCost(const ChargeCostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Charge goal and Charge search policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(ChargeSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment = CombatPathingSearchPolicyCharge_CalculateCost(search->policy, parent->location, goalNode,
                                  segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140869310  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct WithdrawTunnelCostPolicy {
  char state[0x20];
  float fallback;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct WithdrawTunnelSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1f8 - 0x178];
  WithdrawTunnelCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyWithdraw_CalculateCost(const WithdrawTunnelCostPolicy &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float WithdrawTunnelCostPolicy::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fallback;
  return CombatPathingSearchPolicyWithdraw_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Withdraw goal and Withdraw tunnel policy.
SearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(WithdrawTunnelSearch *search, SearchNode *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = classify(*search->settings, arNode->location.position);
  CombatNavmeshSearchNode goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode->parent ? arNode->parent : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        search->policy.price(parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) SearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140869590  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct PathNodeLocation {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct CombatNavmeshSearchNode {
  float cost, heuristic;
  PathNodeLocation location;
  BSFastNavmeshEdgeHandle entry;
  unsigned __int64 key;
  CombatNavmeshSearchNode *parent;
  CombatNavmeshSearchNode **previous;
  CombatNavmeshSearchNode *next;
  CombatNavmeshSearchNode(const PathNodeLocation &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
struct CoverSet;
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CoverSet *spSearchArea;
  Coverage coverageAt(const NiPoint3 &point) const {
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,
                             CombatPathingSearchPolicyStandard>
    StandardNavmeshSearch;
extern float CombatPathingSearchPolicyWithdraw_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatNavmeshSearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Standard goal and Standard search policy.
CombatNavmeshSearchNode *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(StandardNavmeshSearch *search,
                                       CombatNavmeshSearchNode *arNode,
                                       const NiPoint3 &arLocation,
                                       unsigned short ausUserData) {
  CombatNavmeshSearchNode *result = 0;
  TraversalFlags flags(arNode->location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->location.depth;
  float lengthSoFar = arNode->location.distance;
  Coverage covered = search->settings->coverageAt(arNode->location.position);
  PathNodeLocation goalNode(arNode->location);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    CombatNavmeshSearchNode *parent = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(parent->location.position));
    float segment =
        CombatPathingSearchPolicyWithdraw_CalculateCost(*search, parent->location, goalNode, segmentKey, length);
    if (segment < real_7f7fffff) {
      goalNode.distance = parent->location.distance + length;
      ++goalNode.depth;
      float accumulated = parent->cost;
      CombatNavmeshSearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) CombatNavmeshSearchNode(goalNode);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = parent;
      node->entry = arNode->entry;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140869a20  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {

struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &rhs)
    {
        triangle.pNavmesh = rhs.triangle.pNavmesh;
        triangle.usTriangle = rhs.triangle.usTriangle;
        edge = rhs.edge;
        return *this;
    }
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    Node NodeData;
    Link LinkData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;


template <class Node, class Link, int N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<Node, Link> *AddNode(unsigned __int64 aiKey, const Node &aNodeData, float afCost, float afHeuristic) throw();
    char heapAndQueue[0x110];
    AStarNode<Node, Link> *pLastSearchedNode;
    bool InProgress() const { return pLastSearchedNode != 0; }
    AStarNode<Node, Link> *GetLastSearchedNode() const { return pLastSearchedNode; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult) = 0;
    char searchData[0x1d0 - 0x120];
};

class CombatPathingGoalPolicyCharge {
public:
    char goalData[0x18];
    NiPoint3 GoalLocation;
    char goalPad[0x38 - 0x24];
};

struct CombatChargingSearchData {
    char pad[0x58];
    unsigned uiDirection;
};

class CombatPathingSearchPolicyCharge {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance) throw();
    CombatNavmeshSearch *pSearch;
    char policyPad[0x20 - 8];
    CombatChargingSearchData *pLayerData;
    char policyPad2[0x58 - 0x28];
    float fTunnelCost;
};

template <class Policy>
class CombatPathingSearchPolicyTunnel : public Policy {
public:
    float CalculateCost(const CombatNavmeshSearchNode &arStartLocation, const CombatNavmeshSearchNode &arEndLocation, const BSFastNavmeshEdgeHandle &arConnection, float afDistance)
    {
        if (arConnection.triangle.usTriangle == 0xffff)
            return fTunnelCost;
        return Policy::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
    }
    unsigned GetLayer() const
    {
        if (pSearch->InProgress())
            return (unsigned)pSearch->GetLastSearchedNode()->uiKey & 0xf;
        return pLayerData->uiDirection;
    }
};

template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
    virtual CombatAStarNode *AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult);
};

static inline unsigned MakeKey(const CombatNavmeshSearchNode &arNode, unsigned auiLayer)
{
    return auiLayer | (((int)arNode.position.y & 0x3fff) << 4) | (((int)arNode.position.x << 18) & 0xfffc0000);
}

static inline float GetDistance(const NiPoint3 &a, const NiPoint3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// src: PC_PDB_2019 0x140869a20
template <>
CombatAStarNode *CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink, CombatAStarNode *apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode &kParent = apParentNode->NodeData;
    float fCost = CalculateCost(kParent, arNode, arLink, GetDistance(kParent.position, arNode.position));
    if (fCost > 1073741824.0f)
        fCost = 1073741824.0f;
    else if (fCost < 0.0f)
        fCost = 0.0f;
    fCost = fCost * afCostMult + apParentNode->fCost;
    unsigned uiKey = MakeKey(arNode, GetLayer());
    CombatAStarNode *pNode = AStarSearch::AddNode(uiKey, arNode, fCost, GetDistance(arNode.position, GoalLocation));
    if (pNode) {
        pNode->pParent = apParentNode;
        pNode->LinkData = arLink;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140869bb0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
class NiPoint3 {
public:
    float x, y, z;

    float Distance(const NiPoint3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex, Flags;
};

template<class Node, class Link>
class AStarNode {
public:
    float fCost, fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;

template<class Node, class Link, int Dimensions>
class AStarSearch {
    // The first five virtual slots are not used here.
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
public:
    AStarNode<Node, Link>* AddNode(unsigned __int64 key, const Node& node, float cost, float heuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
    // Size 0x1D0 is from the PDB (offset of the CombatPathingGoalPolicyCharge base); the members are unknown.
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    unsigned __int64 uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    unsigned __int64 uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;  // +08..+1CF meaning unknown
};

// Size 0x38 is from the PDB. Only +0x18 is used here: the point the heuristic measures to (name inferred).
class CombatPathingGoalPolicyCharge {
protected:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;  // +00..+17 meaning unknown
    NiPoint3 goalPosition;
    float fUnknown24;                  // +24 meaning unknown
    unsigned __int64 uiUnknown28, uiUnknown30;  // +28..+37 meaning unknown
};

// Layouts unknown. Only the members this function reads are declared, at the offsets it reads.
struct UnknownLayerSource {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40;  // +00..+47 meaning unknown
    unsigned uiFlags;                  // +48, the low 4 bits are used as the key layer
    unsigned Layer() const { return uiFlags & 15; }
};
struct UnknownSearchContext {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    unsigned __int64 uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    unsigned __int64 uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;  // +00..+117 meaning unknown
    UnknownLayerSource* pLayerSource;  // +118
    UnknownLayerSource* Source() const { return pLayerSource; }
};
struct CombatChargingSearchData {
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;  // +00..+57 meaning unknown
    unsigned uiDirection;                  // +58
};

class CombatPathingSearchPolicyCharge {
protected:
    unsigned GetLayer() const {
        return pContext->pLayerSource ? pContext->Source()->Layer() : pDefault->uiDirection;
    }
    UnknownSearchContext* pContext;    // +00
    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18;  // +08..+1F meaning unknown
    CombatChargingSearchData* pDefault;     // +20
public:
    float CalculateCost(const CombatNavmeshSearchNode&, const CombatNavmeshSearchNode&,
                        const BSFastNavmeshEdgeHandle&, float);
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual SearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&,
                                SearchNode*, float);
};

// src: PC_PDB_2019 0x140869bb0
template<>
SearchNode* CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
    SearchNode* apParentNode, float afCostMult)
{
    const CombatNavmeshSearchNode& parent = apParentNode->NodeData;
    float distance = parent.Location.Distance(arNode.Location);
    float cost = CalculateCost(parent, arNode, arLink, distance);
    const float maxCost = 1073741824.0f;
    cost = cost > maxCost ? maxCost : (cost >= 0.0f ? cost : 0.0f);
    float totalCost = apParentNode->fCost + cost * afCostMult;

    unsigned layer = GetLayer();
    int x = static_cast<int>(arNode.Location.x);
    int y = static_cast<int>(arNode.Location.y);
    unsigned key = layer | (((x & 0x3fff) << 18) | ((y & 0x3fff) << 4));

    SearchNode* result = CombatNavmeshSearch::AddNode(key, arNode, totalCost,
                                                       arNode.Location.Distance(goalPosition));
    if (result) {
        result->pParentAStarNode = apParentNode;
        result->ParentLink.pNavmesh = arLink.pNavmesh;
        result->ParentLink.usTriangle = arLink.usTriangle;
        result->ParentLink.iEdgeIndex = arLink.iEdgeIndex;
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140869d30  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
// AddNode of CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> >. // src: PC_PDB_2019 0x140869d30


struct BSFastNavmeshEdgeHandle { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];
	int32_t iEdgeIndex;    // 0x10
};

struct CombatNavmeshSearchNode { // src: PDB 1.10.155
	BSNavmesh* pNavMesh;   // 0x00
	uint16_t usTriangle;   // 0x08
	char pad0A[6];
	NiPoint3 Location;     // 0x10
	char pad01C[0x0C];
};

struct AStarNode { // AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> // src: PDB 1.10.155
	float fCost;                        // 0x00
	uint32_t uiPad04;
	CombatNavmeshSearchNode NodeData;   // 0x08
	BSFastNavmeshEdgeHandle ParentLink; // 0x30
	char pad044[0x08];
	AStarNode* pParentAStarNode;        // 0x50
};

struct CombatPathingSearchPolicyWithdraw { // src: PDB 1.10.155
	char pad0[0x20];
	float fTunnelCost; // +0x20 in the policy subobject
};

struct CombatNavmeshSearchT { // CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
                              // CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw> > // src: PDB 1.10.155
	char pad0000[0x1F8];
	CombatPathingSearchPolicyWithdraw Policy; // 0x1F8
    AStarNode* AddNode(const CombatNavmeshSearchNode* arNode, const BSFastNavmeshEdgeHandle* arLink, AStarNode* apParentNode, float afCostMult);
};

extern float fCombatPathingAddNodeMaxCost_uValue_str; // fCombatPathingAddNodeMaxCost // src: PDB 1.10.155

float CombatPathingSearchPolicyWithdraw_CalculateCost(CombatPathingSearchPolicyWithdraw* pPolicy, const CombatNavmeshSearchNode* apPrevNode,
                    const CombatNavmeshSearchNode* arNode, const BSFastNavmeshEdgeHandle* arLink,
                    float afStraightDist); // CombatPathingSearchPolicyWithdraw::CalculateCost // src: PDB 1.10.155

AStarNode* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* pSearch, uint32_t uiKey, const CombatNavmeshSearchNode* arNode,
                         float afCost, float afHeuristic); // AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode // src: PDB 1.10.155

AStarNode* CombatNavmeshSearchT::AddNode(const CombatNavmeshSearchNode* arNode,
                         const BSFastNavmeshEdgeHandle* arLink, AStarNode* apParentNode, float afCostMult)
{
	CombatNavmeshSearchNode* pPrevNode = &apParentNode->NodeData;
	CombatPathingSearchPolicyWithdraw* pPolicy = &Policy;
	float dx = pPrevNode->Location.x - arNode->Location.x;
	float dy = pPrevNode->Location.y - arNode->Location.y;
	float dz = pPrevNode->Location.z - arNode->Location.z;

	float fStepCost;
	if (arLink->usTriangle == 0xFFFF)
		fStepCost = pPolicy->fTunnelCost;
	else
		fStepCost = CombatPathingSearchPolicyWithdraw_CalculateCost(pPolicy, pPrevNode, arNode, arLink,
		                          sqrtf(dx * dx + dy * dy + dz * dz));

	if (fStepCost > fCombatPathingAddNodeMaxCost_uValue_str)
		fStepCost = fCombatPathingAddNodeMaxCost_uValue_str;
	else if (fStepCost < 0.0f)
		fStepCost = 0.0f;

	float fCost = apParentNode->fCost;
	uint32_t uiNavmeshID = arNode->pNavMesh->QNavmeshID();
	uint32_t uiKey = (uint32_t)arNode->usTriangle | (uiNavmeshID << 16);

	AStarNode* result = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, uiKey, arNode, fStepCost * afCostMult + fCost,
	                                  0.0f);
	if (result != nullptr) {
		result->pParentAStarNode = apParentNode;
		result->ParentLink.pNavMesh = arLink->pNavMesh;
		result->ParentLink.usTriangle = arLink->usTriangle;
		result->ParentLink.iEdgeIndex = arLink->iEdgeIndex;
	}
	return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140869e70  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetFormID() const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arHandle)
    {
        pNavmesh = arHandle.pNavmesh;
        usTriangle = arHandle.usTriangle;
        return *this;
    }
    uint32_t GetKey() const { return (pNavmesh->GetFormID() << 16) | usTriangle; }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arHandle)
    {
        BSFastNavmeshTriHandle::operator=(arHandle);
        iEdgeIndex = arHandle.iEdgeIndex;
        return *this;
    }
};

class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};

template <class NodeT, class LinkT> class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

template <class NodeT, class LinkT, int N> class AStarSearch {
public:
    virtual ~AStarSearch();
    AStarNode<NodeT, LinkT>* AddNode(unsigned __int64 aiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult) = 0;

    uint64_t uiUnk008;
    uint64_t uiUnk010;
    uint64_t uiUnk018;
    uint64_t uiUnk020;
    uint64_t uiUnk028;
    uint64_t uiUnk030;
    uint64_t uiUnk038;
    uint64_t uiUnk040;
    uint64_t uiUnk048;
    uint64_t uiUnk050;
    uint64_t uiUnk058;
    uint64_t uiUnk060;
    uint64_t uiUnk068;
    uint64_t uiUnk070;
    uint64_t uiUnk078;
    uint64_t uiUnk080;
    uint64_t uiUnk088;
    uint64_t uiUnk090;
    uint64_t uiUnk098;
    uint64_t uiUnk0A0;
    uint64_t uiUnk0A8;
    uint64_t uiUnk0B0;
    uint64_t uiUnk0B8;
    uint64_t uiUnk0C0;
    uint64_t uiUnk0C8;
    uint64_t uiUnk0D0;
    uint64_t uiUnk0D8;
    uint64_t uiUnk0E0;
    uint64_t uiUnk0E8;
    uint64_t uiUnk0F0;
    uint64_t uiUnk0F8;
    uint64_t uiUnk100;
    uint64_t uiUnk108;
    uint64_t uiUnk110;
    uint64_t uiUnk118;
    uint64_t uiUnk120;
    uint64_t uiUnk128;
    uint64_t uiUnk130;
    uint64_t uiUnk138;
    uint64_t uiUnk140;
    uint64_t uiUnk148;
    uint64_t uiUnk150;
    uint64_t uiUnk158;
    uint64_t uiUnk160;
    uint64_t uiUnk168;
    uint64_t uiUnk170;
    uint64_t uiUnk178;
    uint64_t uiUnk180;
    uint64_t uiUnk188;
    uint64_t uiUnk190;
    uint64_t uiUnk198;
    uint64_t uiUnk1A0;
    uint64_t uiUnk1A8;
    uint64_t uiUnk1B0;
    uint64_t uiUnk1B8;
    uint64_t uiUnk1C0;
    uint64_t uiUnk1C8;
};


class CombatPathingSearchPolicyWithdraw {
public:
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arLink, float afDistance);

    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
};

extern float fCombatPathingAddNodeMaxCost_uValue_str;   // the largest cost a single step may add

template <class GoalPolicy, class SearchPolicy> class CombatNavmeshSearchT;

template <>
class CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>
    : public CombatNavmeshSearch, public CombatPathingGoalPolicyWithdraw, public CombatPathingSearchPolicyWithdraw {
public:
    virtual CombatAStarNode* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                     CombatAStarNode* apParentNode, float afCostMult);
};

// src: PC_PDB_2019 0x140869e70
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::AddNode(
    const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink, CombatAStarNode* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& kParentData = apParentNode->NodeData;
    const float fDistance = (kParentData.Location - arNode.Location).Length();
    float fCost = CalculateCost(kParentData, arNode, arLink, fDistance);
    if (fCost > fCombatPathingAddNodeMaxCost_uValue_str)
        fCost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(fCost >= 0.0f))
        fCost = 0.0f;
    const float fParentCost = apParentNode->fCost;
    CombatAStarNode* pNode = AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
        arNode.GetKey(), arNode, fParentCost + fCost * afCostMult, 0.0f);
    if (pNode) {
        pNode->pParentAStarNode = apParentNode;
        pNode->ParentLink = arLink;
    }
    return pNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140869fe0  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Non-shared stand-in types follow the PC_PDB_2019 layouts and member names needed by
// CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>>::AddStartNode.

class BSNavmesh;
class CombatPathingSearchArea;
class CombatChargingSearchData;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;                      // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that arNode does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 auiKey, const T0& arNode, float afCost, float afHeuristic);
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: splitting the 4-bit direction extraction across a helper on CombatNavmeshSearch keeps
    // the memory compare and reload of pLastSearchedNode in GetNodeKey instead of hoisting it.
    unsigned int GetLastNodeDirection() const
    {
        const unsigned int uiLow = static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0x3;
        const unsigned int uiHigh = static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xc;
        return uiLow | uiHigh;
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatChargingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyCharge
{
public:
    virtual ~CombatPathingGoalPolicyCharge();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        NiPoint3 kDelta = arNode.Location - Goal.Location;
        return kDelta.Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatChargingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyCharge
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        uiKey |= (static_cast<unsigned int>(static_cast<int>(arNode.Location.y)) & 0x3fff) << 4;
        uiKey |= static_cast<unsigned int>(static_cast<int>(arNode.Location.x) << 18) & 0xfffc0000;
        return uiKey;
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x18
    CombatChargingSearchData* spSearchData;             // 0x20
    uint8_t unk28[0x30];
};

template <class T0>
class CombatPathingSearchPolicyTunnel : public T0
{
public:
    float fTunnelCost;                                  // 0x58
    bool bTunneled;                                     // 0x5c
    uint8_t unk5d[0x3];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "BSFastNavmeshTriLocation size");
static_assert(sizeof(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>) == 104, "AStarNode size");
static_assert(sizeof(CombatNavmeshSearch) == 464, "CombatNavmeshSearch size");
static_assert(sizeof(CombatPathingGoalPolicyCharge) == 56, "CombatPathingGoalPolicyCharge size");
static_assert(sizeof(CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>) == 96, "CombatPathingSearchPolicyTunnel size");
static_assert(sizeof(CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >) == 616,
              "CombatNavmeshSearchT size");

// src: PC_PDB_2019 0x140869fe0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pResult =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(uiKey, node, afCost, fHeuristic);
    if (!pStartAStarNode)
        pStartAStarNode = pResult;
    return pResult;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14086a130  game/ai/combat/CombatPathBuilder.inl:219
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14086a130 (CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,
// CombatPathingSearchPolicyCharge>::AddStartNode, parameters and local 'node',
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp).
// Stand-in types follow the PC_PDB_2019 layouts and member names needed by this function.

class BSNavmesh;
class CombatPathingSearchArea;
class CombatChargingSearchData;
class CombatTargetLocationSearch;
template <class T0> class BSScrapArray;
template <class T0, int I1> class BSTSmallArray;

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle(BSNavmesh* apNavMesh, unsigned short ausTriangle)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle)
    {
    }
    BSFastNavmeshTriHandle();

    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle;      // 0x08
    uint8_t unk0a[6];
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& aLocation)
        : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location)
    {
    }
    BSFastNavmeshTriLocation();

    NiPoint3 Location;              // 0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                 // 0x10
    uint8_t unk14[4];
};

template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags) : Flags(aFlags) {}
    CombatFlagsT();

    operator T0() const { return Flags; }

    T0 Flags;                       // 0x00
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL = 2,
        PREFERRED = 4
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                            unsigned short ausUserData, unsigned char aucGoalIndex,
                            CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arSearchNode),
          fDistance(afDistance),
          usUserData(ausUserData),
          ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }
    CombatNavmeshSearchNode();

    float fDistance;                // 0x20
    unsigned short usUserData;      // 0x24
    unsigned char ucGoalIndex;      // 0x26
    CombatFlagsT<char> Flags;       // 0x27
};

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint8_t unk00[0x160];
};

class CombatPathingRequest
{
public:
    bool CheckLocationPreferred(const NiPoint3& arLocation) const
    {
        return spSearchArea && spSearchArea->CheckPreferredLocation(arLocation, fRadius);
    }

    uint8_t unk00[0xc0];
    float fRadius;                              // 0xc0 (ActorAttributes.fRadius)
    uint8_t unkC4[0x94];
    CombatPathingSearchArea* spSearchArea;      // 0x158
    uint8_t unk160[0x8];
};

template <class T0, class T1>
class AStarNode
{
public:
    unsigned __int64 QKey() const { return iKey; }

    float fCost;                            // 0x00
    float fHeuristic;                       // 0x04
    T0 NodeData;                            // 0x08
    T1 ParentLink;                          // 0x30
    unsigned __int64 iKey;                  // 0x48
    AStarNode<T0, T1>* pParentAStarNode;    // 0x50
    AStarNode<T0, T1>** ppPrevNode;         // 0x58
    AStarNode<T0, T1>* pNextNode;           // 0x60
};

template <class T0, class T1, int I2>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    virtual bool GetNodeConnections(const AStarNode<T0, T1>*, BSTSmallArray<AStarNode<T0, T1>*, 3>&) = 0;
    virtual bool IsGoalNode(const AStarNode<T0, T1>*) = 0;

    // Q14: noalias models the original TU's intra-TU knowledge (template defined in the header) that aNodeData does not escape.
    __declspec(noalias) AStarNode<T0, T1>* AddNode(unsigned __int64 aiKey, const T0& aNodeData, float afCost, float afHeuristic);
    AStarNode<T0, T1>* AddStartNode(unsigned __int64 auiKey, const T0& arNode, float afCost, float afHeuristic)
    {
        AStarNode<T0, T1>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }
    AStarNode<T0, T1>* QLastAStarNodeSearched() const { return pLastSearchedNode; }

    uint8_t unk08[0x108];
    AStarNode<T0, T1>* pBestNodeSoFar;      // 0x110
    AStarNode<T0, T1>* pLastSearchedNode;   // 0x118
    AStarNode<T0, T1>* pStartAStarNode;     // 0x120
    uint8_t unk128[0x40];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;
    virtual void AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation>& arStartNodes) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arLink,
                                                                                 AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode, float afCost) = 0;
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>& arNode,
                                                                                     const NiPoint3& arLocation, unsigned short ausUserData) = 0;
    virtual STATE Search() = 0;
    virtual CombatPathingGoalPolicy* GetGoalPolicy(unsigned int auiIndex) = 0;
    virtual CombatPathingSearchPolicy* GetSearchPolicy(unsigned int auiIndex) = 0;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags)
    {
        return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex,
                                       aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
    }

    // Q14: reading pLastSearchedNode twice inside a member helper called after QLastAStarNodeSearched() keeps the memory compare and reload in GetNodeKey.
    unsigned int GetLastNodeDirection() const
    {
        unsigned int uiDir = static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf;
        return uiDir | (static_cast<unsigned int>(pLastSearchedNode->QKey()) & 0xf);
    }

    CombatPathBuilder* pBuilder;            // 0x168
    CombatPathingRequest* spRequest;        // 0x170
    uint8_t unk178[0x58];
};

class CombatChargingSearchData
{
public:
    unsigned int QDirection() const { return uiDirection; }

    uint8_t unk00[0x58];
    unsigned int uiDirection;               // 0x58
    uint8_t unk5c[0x4];
};

class CombatPathingGoalPolicyCharge
{
public:
    virtual ~CombatPathingGoalPolicyCharge();

    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const
    {
        return (arNode.Location - Goal.Location).Length();
    }

    BSFastNavmeshTriLocation Goal;                      // 0x08
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x28
    CombatChargingSearchData* spSearchData;             // 0x30
};

class CombatPathingSearchPolicyCharge
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode)
    {
        unsigned int uiKey;
        if (pSearch->QLastAStarNodeSearched())
            uiKey = pSearch->GetLastNodeDirection();
        else
            uiKey = spSearchData->QDirection();
        return uiKey | ((static_cast<int>(arNode.Location.x) & 0x3fff) << 18) |
               ((static_cast<int>(arNode.Location.y) & 0x3fff) << 4);
    }

    CombatNavmeshSearch* pSearch;                       // 0x00
    CombatPathingRequest* pRequest;                     // 0x08
    bool bBackwardSearch;                               // 0x10
    bool bLargeActor;                                   // 0x11
    bool bCanWalk;                                      // 0x12
    bool bCanSwim;                                      // 0x13
    bool bCanFloat;                                     // 0x14
    uint8_t unk15[0x3];
    CombatTargetLocationSearch* spTargetLocationSearch; // 0x18
    CombatChargingSearchData* spSearchData;             // 0x20
    uint8_t unk28[0x30];
};

template <class T0, class T1>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public T0, public T1
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14086a130
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, CombatFlagsT<char>(0));
    unsigned int uiKey = GetNodeKey(node);      // Q14: split out for evaluation order
    float fHeuristic = GetHeuristic(node);      // Q14: split out for evaluation order
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(uiKey, node, afCost, fHeuristic);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14086bb70  bspathfinding/astarsearch.h:521
namespace ns_AStarSearch_BuildPathStep_CombatNavmeshSearchNode {
struct Node {
    float f00;
    float f04;
    uint8_t pad08[0x48];
    Node* parent;
    Node** prev;
    Node* next;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData[3];
    };
    uint32_t size;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* buckets[20];
    Node* bestNode;
    Node* curNode;
    uint8_t pad120[0x18];
    SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BuildPathStep_CombatNavmeshSearchNode

// @f4 0x14086c010  game/ai/combat/CombatTargetMap.h:41
float GetAngleDelta_BGSProcedureActivate(float value);  // the measured offset

// src: reasoned name. A value and its allowed range.
struct ToleranceCheck {
    float value;  // 00
    float range;  // 04
};

// src: reasoned name. Whether the measured offset is within half the range.
bool CombatTargetLocationAngle_CheckAngle_CombatBehaviorChargingMovement(const ToleranceCheck* check)
{
    return check->range * 0.5f > fabsf(GetAngleDelta_BGSProcedureActivate(check->value));
}

// @f4 0x14086d6e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {


// Layouts used here follow the PC development symbols and the 1.10.163 code.
class NavMeshInfo;

// src: PC_PDB_2019 0x14086d6e0 (node and edge types)
struct BSFastNavmeshTriHandle
{
    NavMeshInfo *pNavMeshInfo;
    unsigned short usTriangleIndex;

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &rhs)
    {
        pNavMeshInfo = rhs.pNavMeshInfo;
        usTriangleIndex = rhs.usTriangleIndex;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;

    void SetPosition(const NiPoint3 &position)
    {
        Position.x = position.x;
        Position.y = position.y;
        Position.z = position.z;
    }

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs)
    {
        BSFastNavmeshTriHandle::operator=(rhs);
        SetPosition(rhs.Position);
        return *this;
    }
};

template <class T> class CombatFlagsT
{
    T flags;

  public:
    CombatFlagsT() : flags(0)
    {
    }
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
  public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags()
    {
    }
};

template <class Node, class Link> class AStarNode
{
  public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode *pParentAStarNode;
    AStarNode **ppPrevNode;
    AStarNode *pNextNode;

    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef unsigned __int64 NodeKey;


// src: PC_PDB_2019 0x14087aef0
template <class T, class Allocator, unsigned BlockSize> class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaState;

    void *Reserve();

  public:
    void Create(T *&out)
    {
        void *storage = Reserve();
        if (storage)
            out = ::new (storage) T;
        else
            out = 0;
    }
};

// src: PC_PDB_2019 0x14087d640
template <class Key, class Value, class Entry, class Allocator, unsigned PageSize, unsigned Options>
class BSTBTreePolicy
{
    struct Node
    {
        // A page reserves room for its child pointers, entry count, and alignment.
        enum
        {
            kEntryCapacity =
                (PageSize - sizeof(void *) - sizeof(unsigned)) / (sizeof(Entry) + sizeof(void *))
        };
        Entry entries[kEntryCapacity];
        Node *children[kEntryCapacity + 1];
        unsigned count;
    };

    uint64_t treeState;
    Node *root;

  public:
    bool SetAtImpl(const Key &key, const Value &value);

    // src: PC_PDB_2019 0x14085ae10 (Search<ExtractValueFunctor>)
  private:
    struct ExtractValueFunctor
    {
        Value &output;
        void operator()(const Entry &entry) const
        {
            output = entry.value;
        }
    };
    template <class Functor> static bool Search(const Node *node, const Key &key, Functor &visit)
    {
        do
        {
            unsigned lo = 0;
            const unsigned count = node->count;
            unsigned hi = count;
            if (hi)
            {
                do
                {
                    unsigned mid = (lo + hi) / 2;
                    if (key <= node->entries[mid].key)
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->entries[hi].key == key)
                {
                    const Entry &entry = node->entries[hi];
                    visit(entry);
                    return true;
                }
            }
            node = node->children[hi];
        } while (node);
        return false;
    }

  public:
    bool Find(const Key &key, Value &value) const
    {
        ExtractValueFunctor extract = {value};
        return root && Search(root, key, extract);
    }
};

// src: PC_PDB_2019 0x14087d640 (AStarSearch and its map entry)
template <class Node, class Link, unsigned Flags> class AStarSearch
{
  protected:
    typedef AStarNode<Node, Link> SearchNode;
    struct MapEntry
    {
        NodeKey key;
        SearchNode *value;
    };

    std::aligned_storage<0x10, 8>::type searchHeader;
    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodeArena;
    BSTBTreePolicy<NodeKey, SearchNode *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> nodeMap;

    enum NodeUpdate
    {
        Created,
        Improved,
        Unchanged
    };
    static NodeUpdate UpdateNode(CombatAStarNode *&pnode, float cost)
    {
        if (cost >= pnode->fCost)
            return Unchanged;
        else
        {
            CombatAStarNode *existing = pnode;
            if (existing->ppPrevNode)
                *existing->ppPrevNode = existing->pNextNode;
            if (existing->pNextNode)
                existing->pNextNode->ppPrevNode = existing->ppPrevNode;
            existing->ppPrevNode = 0;
            existing->pNextNode = 0;
            pnode->fCost = cost;
            return Improved;
        }
    }
};

// src: reasoned name for the search bounds and distance limits
struct CombatPathingRequest
{
    std::aligned_storage<0x10, 8>::type requestState;
    NiPoint3 center;
    std::aligned_storage<0x130, 4>::type filterState;
    float fSearchRadius;
    float fSearchDistance;
};

// src: PC_PDB_2019 0x14086d6e0 (search and policy base types)
// The state spans cover portions of the base layouts unused by node creation.
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
    std::aligned_storage<0x110, 8>::type navmeshSearchState;

  protected:
    const CombatPathingRequest *pSearchLimits;

  private:
    std::aligned_storage<0x58, 8>::type navmeshSearchContext;
};

class CombatPathingGoalPolicyCharge
{
    std::aligned_storage<0x18, 8>::type goalState;

  protected:
    NiPoint3 GoalPosition;

  private:
    std::aligned_storage<0x14, 4>::type goalOptions;
};

// src: PC_PDB_2019 0x140851e10
class CombatPathingSearchPolicyCharge
{
  public:
    unsigned GetNodeKey(const CombatNavmeshSearchNode &node);
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance);

  private:
    std::aligned_storage<0x58, 8>::type pathingCostState;

  protected:
    float fTunnelCost;
};

template <class Policy> class CombatPathingSearchPolicyTunnel : public Policy
{
  protected:
    float CalculateCost(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &node,
                        const BSFastNavmeshEdgeHandle &link, float distance)
    {
        if (link.usTriangleIndex == 0xffff)
            return this->fTunnelCost;
        return Policy::CalculateCost(parent, node, link, distance);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
  protected:
    CombatAStarNode *CreateNode(const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
                                const BSFastNavmeshEdgeHandle &arLink);
};

extern const float real_7f7fffff;

// src: reasoned names for position and distance calculations
inline float SquaredDistance(const NiPoint3 &position, const NiPoint3 &origin)
{
    const float x = position.x - origin.x;
    const float y = position.y - origin.y;
    const float z = position.z - origin.z;
    return x * x + y * y + z * z;
}

inline float Distance(const NiPoint3 &position, const NiPoint3 &origin)
{
    return sqrtf(SquaredDistance(position, origin));
}

// src: PC_PDB_2019 0x14086d6e0
template <class GoalPolicy, class SearchPolicy>
CombatAStarNode *CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::CreateNode(
    const CombatAStarNode *apParentNode, const CombatNavmeshSearchNode &arNode,
    const BSFastNavmeshEdgeHandle &arLink)
{
    CombatAStarNode *pnode = 0;
    if (apParentNode)
    {
        const CombatPathingRequest *limits = pSearchLimits;
        const float radius = limits->fSearchRadius;
        if (radius >= real_7f7fffff ||
            !(SquaredDistance(arNode.Position, limits->center) > radius * radius))
        {
            const float length = Distance(arNode.Position, apParentNode->NodeData.Position);
            const float distance = length + apParentNode->NodeData.fDistance;
            if (!(distance > limits->fSearchDistance))
            {
                float cost = CalculateCost(apParentNode->NodeData, arNode, arLink, length);
                if (!(cost >= real_7f7fffff))
                {
                    cost += apParentNode->fCost;
                    const NodeKey key = GetNodeKey(arNode);
                    NodeUpdate update;
                    bool found = nodeMap.Find(key, pnode);
                    if (found)
                    {
                        update = UpdateNode(pnode, cost);
                    }
                    else
                    {
                        nodeArena.Create(pnode);
                        pnode->iKey = key;
                        pnode->fCost = cost;
                        nodeMap.SetAtImpl(key, pnode);
                        update = Created;
                    }

                    switch (update)
                    {
                    case Created:
                        pnode->NodeData = arNode;
                        pnode->NodeData.fDistance = distance;
                        pnode->fHeuristic = Distance(arNode.Position, GoalPosition);
                        pnode->ParentLink = arLink;
                        break;
                    case Improved:
                        pnode->ParentLink = arLink;
                        pnode->NodeData.SetPosition(arNode.Position);
                        pnode->NodeData.fDistance = distance;
                        break;
                    default:
                        pnode = 0;
                        break;
                    }
                }
            }
        }
    }
    return pnode;
}

template CombatAStarNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>>::
    CreateNode(const CombatAStarNode *, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &);
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x14086dab0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
struct SearchIndex {
  unsigned size, capacity;
  NodePage *root;
  NodePage *freePages;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct CombatNavmeshSearchCharge {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  unsigned char goalOptions[16];
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);
extern float CombatPathingSearchPolicyCharge_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern unsigned CombatPathingSearchPolicyCharge_GetNodeKey(CostPolicy &, const CombatNavmeshSearchNode &);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(CombatNavmeshSearchCharge *search, SearchNode *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyCharge_CalculateCost(search->policy, source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          cost += source->cost;
          PathKey key = CombatPathingSearchPolicyCharge_GetNodeKey(search->policy, arNode);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            if (storage)
              node = ::new (storage) SearchNode;
            else
              node = 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&search->frontierState.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic =
                sqrtf(arNode.position.squaredDistance(search->goal));
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x14086de60  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
struct SearchIndex {
  unsigned count;
  NodePage *root;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[4];
  float fallback;
  float evaluateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                     const BSFastNavmeshEdgeHandle &, float);
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavSearch {
  char header[0x10];
  Frontier frontierState;
  char frontier[0x110];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);
extern float CombatPathingSearchPolicyWithdraw_CalculateCost(const CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const PathTriangle &, float);
float CostPolicy::evaluateCost(const CombatNavmeshSearchNode &start,
                               const CombatNavmeshSearchNode &dest, const BSFastNavmeshEdgeHandle &edge,
                               float length) {
  return edge.surface.triangle == 0xffff
             ? fallback
             : CombatPathingSearchPolicyWithdraw_CalculateCost(*this, start, dest, edge.surface, length);
}
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: mesh IDs, triangle indices, and linked frontier nodes in the path
// search.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(NavSearch *search, SearchNode *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {

          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            if (storage)
              node = ::new (storage) SearchNode;
            else
              node = 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = 0.0f;
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14086e1e0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct SearchNode {
  float cost, heuristic;
  CombatNavmeshSearchNode location;
  BSFastNavmeshEdgeHandle entry;
  PathKey key;
  SearchNode *parent;
  SearchNode **previous;
  SearchNode *next;
  SearchNode()
      : cost(0), heuristic(0), key(0), parent(0), previous(0), next(0) {}
};
struct NodeEntry {
  PathKey key;
  SearchNode *node;
};
struct NodePage {
  NodeEntry entries[84];
  NodePage *children[85];
  unsigned count;
};
struct SearchIndex {
  unsigned count;
  NodePage *root;
  bool find(const PathKey &key, SearchNode *&node) const {
    for (NodePage *page = root; page;) {
      unsigned first = 0, last = page->count;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->entries[mid].key)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->count && page->entries[last].key == key) {
          node = page->entries[last].node;
          return true;
        }
      }
      page = page->children[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[4];
  float fallback;

};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct NavSearch {
  char header[0x10];
  Frontier frontierState;
  char frontier[0x110];
  SearchLimits *limits;
  char settings[0x70];
  PathPoint goal;
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);
extern float CombatPathingSearchPolicyWithdraw_CalculateCost(const CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const PathTriangle &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(SearchNode *&node, float cost) {
  if (cost >= node->cost)
    return Unchanged;
  else {
    SearchNode *old = node;
    if (old->previous)
      *old->previous = old->next;
    if (old->next)
      old->next->previous = old->previous;
    old->previous = 0;
    old->next = 0;
    node->cost = cost;
    return Improved;
  }
}
// src: mesh IDs, triangle indices, and linked frontier nodes in the path
// search.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(NavSearch *search, SearchNode *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  SearchNode *node = 0;
  if (source) {
    SearchLimits *limits = search->limits;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->location.position));
      float distance = length + source->location.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyWithdraw_CalculateCost(search->policy, source->location, arNode, arLink.surface, length);
        if (cost < real_7f7fffff) {

          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            if (storage)
              node = ::new (storage) SearchNode;
            else
              node = 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = 0.0f;
            node->entry = arLink;
            break;
          case Improved:
            node->entry = arLink;
            node->location.position = arNode.position;
            node->location.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140872870  game/ai/combat/CombatPathingPolicy.inl:22
// src: reasoned name. A position at +0x18 (this side) or +0x10 (the other side).
struct PositionedA {
    char unk00[0x18];
    float x, y, z;  // 18
};

struct PositionedB {
    char unk00[0x10];
    float x, y, z;  // 10
};

// src: reasoned name. The distance between the two positions.
float CombatPathingGoalPolicyLocation_GetHeuristic(const PositionedA* a, const PositionedB* b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    return sqrtf(dy * dy + dx * dx + dz * dz);
}

// @f4 0x140872ab0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
class BSNavmesh;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_d7f30910(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_d7f30910(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pChargeTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x140872ab0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyCharge,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x1408730a0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
class BSNavmesh;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_d7f30910(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_d7f30910(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatObject;
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  CombatObject *pTarget;
  CombatObject *pChargeTarget;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408730a0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyCharge,
    CombatPathingSearchPolicyCharge>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyCharge::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140873690  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
class BSNavmesh;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_d7f30910(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_d7f30910(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x140873690
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyWithdraw,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140873c80  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
class BSNavmesh;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : mesh(m), triangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return mesh == p.mesh && triangle == p.triangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), position(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned edge;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), edge(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && edge == e.edge;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  unsigned edgeData;
  unsigned flags;
  unsigned char traversal;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *vertices;
  char vertexStorage[16];
  BSNavmeshTriangle *triangles;
  char triangleStorage[8];
  unsigned triangleCount;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = triangles[triangle];
    NiPoint3 center(vertices[t.vertices[0]]);
    center += vertices[t.vertices[1]];
    center += vertices[t.vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_d7f30910(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_d7f30910(this, visitor) == 1;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float radius;
  char agentData[0x94];
  CombatPathingSearchArea *area;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct SearchProgress {
  char state[0x2f];
  unsigned char flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  SearchProgress *progress;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard {};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x140873c80
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
                          CombatPathingSearchPolicyWithdraw>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->location.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.mesh, hmatchingEdge.surface.triangle,
                    hmatchingEdge.edge, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float lengthSq = delta.dot(delta);
      float projection = (source.location.position - point).dot(delta) /
                         (lengthSq > real_38d1b717 ? lengthSq : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.mesh->GetCenter(dest.triangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->area &&
          !spRequest->area->Contains(point, spRequest->radius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.mesh, dest.triangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140876b80  game/ai/combat/CombatBehaviorChargingMovement.cpp:1935
namespace ns_CombatPathingGoalPolicyWithdraw_IsGoal {
extern SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance;

class CombatNavmeshSearch;


struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    int8_t Flags;
};


class CombatPathingGoalPolicyWithdraw : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fChargeDistance;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x140876b80
bool CombatPathingGoalPolicyWithdraw::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    // Q14: 3-axis loop over local copies keeps fChargeDistance * fChargeDistance after dx^2 + dy^2 instead of hoisting and spilling xmm6
    const float kPos[3] = { arNode.Position.x, arNode.Position.y, arNode.Position.z };
    const float kGoal[3] = { GoalLocation.x, GoalLocation.y, GoalLocation.z };
    float fGoalDistSq = 0.0f;
    for (int i = 0; i < 3; ++i)
    {
        float fDelta = kPos[i] - kGoal[i];
        fGoalDistSq += fDelta * fDelta;
    }

    bool bResult = fGoalDistSq > fChargeDistance * fChargeDistance;
    if (bResult)
    {
        float fDeltaX = kPos[0] - StartLocation.x;
        float fDeltaY = kPos[1] - StartLocation.y;
        float fDeltaZ = kPos[2] - StartLocation.z;
        float fMinDistance = fCombatChargingWithdrawMinDistance.Float();
        // Q14: dy^2 + dx^2 + dz^2 matches the register allocation (xmm3=y, xmm4=x) and addition order
        bResult = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ > fMinDistance * fMinDistance;
    }
    return bResult;
}
}   // namespace ns_CombatPathingGoalPolicyWithdraw_IsGoal

// @f4 0x14087c3b0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;
struct TargetLocData {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
    uint8_t unk00[0x28];
    CombatTargetLocationSearch* pTargetCheck;       // +0x28 (+0x1f8)
    TargetLocData* pTarget;   // +0x30 (+0x200)
    bool GetGoalLocation(NiPoint3& loc);
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return data[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_d7f30910(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_d7f30910(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_d7f30910(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    bool GetGoalLocation(NiPoint3& loc) {
        if (pTargetCheck &&
            !(NiPoint3_ZERO.x == pTarget->Location.x &&
              NiPoint3_ZERO.y == pTarget->Location.y &&
              NiPoint3_ZERO.z == pTarget->Location.z)) {
            loc = pTarget->Location;
            return true;
        }
        return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(loc);
    }
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087c3b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x14087c6b0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;
struct TargetLocData {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
class CombatPathingGoalPolicyFindTargetLocation {
public:
    uint8_t unk00[0x28];
    CombatTargetLocationSearch* pTargetCheck;       // +0x28 (+0x1f8)
    TargetLocData* pTarget;   // +0x30 (+0x200)
    bool GetGoalLocation(NiPoint3& loc);
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return data[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_d7f30910(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_d7f30910(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_d7f30910(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    bool GetGoalLocation(NiPoint3& loc) {
        if (pTargetCheck &&
            !(NiPoint3_ZERO.x == pTarget->Location.x &&
              NiPoint3_ZERO.y == pTarget->Location.y &&
              NiPoint3_ZERO.z == pTarget->Location.z)) {
            loc = pTarget->Location;
            return true;
        }
        return CombatPathingGoalPolicyFindTargetLocation::GetGoalLocation(loc);
    }
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x14087c6b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x14087cc90  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyCharge {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge(void* self);
}

struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0xa4];
    uint8_t flag;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCharge(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const NiPoint3* verts = mesh->verts;
            NiPoint3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(p190, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyCharge

// @f4 0x14087cee0  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyWithdraw {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw(void* self);
}

struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct Tri {
    uint16_t idx[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* verts;
    uint8_t pad18[0x10];
    Tri* tris;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t triIdx;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t u10;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x5c];
    uint8_t flag;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyWithdraw(this);
    if (this->flag) {
        Array<Item24>* p190 = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(p190, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const Tri& tri = mesh->tris[arr[idx].triIdx];
            const NiPoint3* verts = mesh->verts;
            NiPoint3 s = verts[tri.idx[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.idx[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.triIdx = arr[0].triIdx;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.u10 = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(p190, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return ret;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyWithdraw

// @f4 0x140881db0  game/ai/combat/CombatSharedPath.inl:249
namespace ns_CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath {
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" int CombatPathManager_UpdatePath(void* self, void* obj);
extern "C" void CombatPathManager_GetPath(void* self, void* obj, void* out);
extern "C" float BSPathingSolution_ComputeTotalPathLength(void* obj);
extern "C" void BSTArray_ConditionalRemove_lambda_700a7aa9(void* self, void** out, uint32_t flags);
extern "C" void CombatPath_SetState(void* self, uint32_t value);
extern "C" void CombatSharedPathT_CombatCoveredPath_RetryPath(void* self);

struct Cls {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x60];
    void* unk78;
    uint8_t unk80[0x20];
    uint8_t unk_a0[0x18];
    uint32_t unk_b8;
    uint8_t unk_bc[0xc];
    float unk_c8;
};

extern "C" void CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath(Cls* self)
{
    if (self->unk_b8 != 9U) {
        int r = CombatPathManager_UpdatePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self);
        if (r == 8) {
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &self->unk78);
            float v = BSPathingSolution_ComputeTotalPathLength(self->unk78);
            self->unk_c8 = v;
            if (v < 0.0f) {
                void* tmp = self;
                BSTArray_ConditionalRemove_lambda_700a7aa9(self->unk_a0, &tmp, 0);
            }
            CombatPath_SetState(self, self->unk14);
            self->unk_b8 = 8;
            return;
        }
        if (r != 6) {
            return;
        }
    }
    CombatSharedPathT_CombatCoveredPath_RetryPath(self);
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_UpdateQueuedPath

// @f4 0x140881e60  game/ai/combat/CombatSharedPath.inl:249
namespace ns_CombatSharedPathT_CombatPath_UpdateQueuedPath {
extern "C" int CombatPathManager_UpdatePath(void* self, void* obj);
extern "C" void CombatPathManager_GetPath(void* self, void* obj, void* out);
extern "C" float BSPathingSolution_ComputeTotalPathLength(void* obj);
extern "C" void BSTArray_ConditionalRemove_lambda_7ce62c09(void* self, void* out, uint32_t flags);
extern "C" void CombatPath_SetState(void* self, uint32_t a);
extern "C" void CombatSharedPathT_CombatPath_RetryPath(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

struct Cls {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x28];
    void* unk40;
    uint8_t unk48[0x20];
    uint8_t unk68[0x18];
    uint32_t unk80;
    uint8_t unk84[0xc];
    float unk90;
};

extern "C" void CombatSharedPathT_CombatPath_UpdateQueuedPath(Cls* self)
{
    if (self->unk80 != 9U) {
        int r = CombatPathManager_UpdatePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self);
        if (r == 8) {
            void* tmp = self;
            CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &self->unk40);
            float v = BSPathingSolution_ComputeTotalPathLength(self->unk40);
            self->unk90 = v;
            if (v < 0.0f) {
                void* tmp2 = self;
                BSTArray_ConditionalRemove_lambda_7ce62c09(&self->unk68, &tmp2, 0);
            }
            CombatPath_SetState(self, self->unk14);
            self->unk80 = 8;
            return;
        }
        if (r != 6) {
            return;
        }
    }
    CombatSharedPathT_CombatPath_RetryPath(self);
}
}   // namespace ns_CombatSharedPathT_CombatPath_UpdateQueuedPath
