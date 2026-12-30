// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include <float.h>
#include <type_traits>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "shared/CombatState.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "IMovementInterface.h"
#include "ActorState.h"

// @f4 0x14114ebf0  game/ai/combat/CombatBehaviorFlight.cpp:188
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorDiveBomb_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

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

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x)));
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int QRefCount() const { return BSHandleRefObject::GetRefCount(); }
  void IncRefCount() { BSHandleRefObject::IncRefCount(); }
  void DecRefCount() { BSHandleRefObject::DecRefCount(); }
  char referenceState[0xd0 - 0x30];
  NiPoint3A Location;
};
class Actor : public TESObjectREFR {};
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) throw() {
    this->iBits = aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.uiState & 0x4000000) ||
          (rEntry.uiState & 0x3e00000) != uiAge ||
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
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
};

class CombatInventory {
public:
  char inventoryState[0x1b0];
  float fMaxRange, fOptimalMinRange;
};
class CombatAimController;
class CombatController {
public:
  bool ChooseBestMovementDirection(const NiPoint3 &arDirection1,
                                   const NiPoint3 &arDirection2,
                                   float afDirectionWeight) const;
  char eventSource[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char behavior[0x10];
  ActorHandle hAttacker, hTarget;
  char updateState[0x40];
  CombatAimController* pActiveAimController;
  char controllerState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class __declspec(novtable) CombatObject : public NiRefObject {
public:
  CombatObject() {
    m_uiRefCount = 0;
    _InterlockedIncrement(reinterpret_cast<long *>(&ms_uiObjects));
  }
};
class __declspec(novtable) CombatPathController : public CombatObject {
public:
  CombatPathController() : spNextController(0) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  CombatPathController *spNextController;
};
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  void AddPathController(CombatPathController *);
};
template <class T> class CombatFlagsT {
public:
  template <class F> CombatFlagsT(const F &f) : Flags(f.Flags) {}

  T Flags;
};

struct CombatPathFlag {
  __int64 Flags;
  CombatPathFlag(__int64 f) : Flags(f) {}
};
class DiveBombPathController : public CombatPathController {
public:
  virtual ~DiveBombPathController();
  DiveBombPathController(ActorHandle target) throw() : hTarget(target) {}
  ActorHandle hTarget;
};
class CombatUtilities {
public:
  static void CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
};
namespace BSRandom {
float Float(float, float);
}
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *, const NiPoint3 &, float,
                                CombatFlagsT<__int64>);
};
extern const float real_358637bd, real_3f800000;
extern float fCombatAnticipateTime_uValue_str, fCombatDiveBombOffsetPercent_uValue_str;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 UnitVector(const NiPoint3 &direction) {
  float length = sqrtf(direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z);
  if (length > real_358637bd) {
    float recip = real_3f800000 / length;
    return direction * recip;
  }
  return NiPoint3(0, 0, 0);
}
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x);
}
class CombatBehaviorDiveBomb {
public:
  NiPointer<CombatPath> spPath;
  void Enter() throw();
};
// src: PC_PDB_2019 0x14114ebf0
void CombatBehaviorDiveBomb::Enter() throw() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = CurrentController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  NiPoint3 targetLocation;
  CombatUtilities::CalculateAnticipatedLocation(sptarget.actor, fCombatAnticipateTime_uValue_str,
                                                targetLocation);

  NiPoint3 unit =
      UnitVector(spattacker.actor->Location - NiPoint3A(targetLocation));
  NiPoint3 side = Cross(unit, NiPoint3_UNIT_Z);
  float range = CurrentController()->pCombatInventory->fOptimalMinRange;
  float spread = range * fCombatDiveBombOffsetPercent_uValue_str;
  targetLocation += side * BSRandom::Float(-spread, spread);
  spPath = CombatPathUtilities::CreatePath(spattacker.actor, targetLocation,
                                           range - spread, CombatPathFlag(5));
  spPath->AddPathController(
      new DiveBombPathController(ActorHandle(CurrentController()->hTarget)));
  spPath->Start();
}
}   // namespace ns_CombatBehaviorDiveBomb_Enter
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141150870  game/ai/combat/CombatBehaviorFlight.cpp:566
namespace ns_CombatBehaviorGroundAttack_Update {
// CombatBehaviorGroundAttack::Update (0x141150870, 914 bytes).
// src: PC_PDB_2019 0x141150870
//
// One behaviour step of the ground attack a flying creature makes: while the attack has not been
// timed yet the path left over from the entry is updated (a failed path fails the action, a
// finished one is dropped) and, with no path left, the attacker that has landed starts the ground
// attack timer.  While the timer runs the attacker paths back to its target whenever it is further
// away than its weapon reaches.  When the time is up the attacker drops its path and asks to fly
// again.


// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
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

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve under the placeholder name the pack resolves by address, for the one holder the
// resolve does not publish: it only reads the handle it is given and writes the smart pointer it is
// handed.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};


class IMovementState : public IMovementInterface
{
};


// The flight states an actor can be in.
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    bool HasRequestedFlight();                                  // 0x140dac6c0
    void RequestFlight();                                       // 0x140dac560
    bool IsMidAction();                                         // 0x140e00e60
    bool CanFly() const;                                        // 0x140d71c70

    std::aligned_storage<0xf8, 8>::type ActorData;              // +0x030
    ActorState State;                                           // +0x128
};

// The game time, in seconds.
extern float AITimer_fTimer;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    void Clear()
    {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


// The pathing request a combat path builds: the two flags this action sets are in the byte at
// +0x083.
class BSPathingRequest
{
public:
    std::aligned_storage<0x83, 1>::type RequestData;         // +0x000
    unsigned char bAllowRotation : 1;                        // +0x083
    unsigned char bAllowPartialPath : 1;                     // +0x083
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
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
    virtual BSPathingRequest* QPathingRequest();

    ActorHandle hActor;                                      // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eLastState;                                 // +0x018
};

// The states a combat path moves through: a path that is no longer searching or moving is spent,
// and a failed one fails the action that created it.
enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_FAILED = 6
};

class CombatDisableActionController : public NiRefObject
{
};

class CombatInventory
{
public:
    std::aligned_storage<0x1b0, 8>::type InventoryData;      // +0x000
    float fMaxRange;                                         // +0x1b0
    float fOptimalMinRange;                                  // +0x1b4
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type ControllerData;      // +0x000
    CombatInventory* pCombatInventory;                       // +0x050
    std::aligned_storage<0x10, 8>::type BlackboardData;      // +0x058
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);                           // 0x1410c7fd0
    void Ascend();                                           // 0x1410c7be0

    std::aligned_storage<0x158, 8>::type ThreadData;         // +0x000
    CombatBehaviorController* pController;                   // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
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
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// The holder of an actor the step only hands on: its pointer is written for the length of the step
// and never read back here.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget()
    {
        return GetCombatController()->spCachedTarget.m_pObject;
    }

    __forceinline static void GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
    }

    __forceinline static Actor* GetTarget(CombatActorPtrHeld& arTarget)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arTarget.spActor);
            pTarget = arTarget.spActor.m_pObject;
        }
        arTarget.pActor = pTarget;
        return pTarget;
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
protected:
    bool CheckTargetChanged();                               // 0x1410bf000
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

// src: PC_PDB_2019 CombatBehaviorTrackedFlightAction<T>  (game/ai/combat/combatbehaviorflight.h)
template <class TAction>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction
{
public:
    static unsigned int uiActiveCount;
};

class CombatAIFormulas
{
public:
    static float CalcGroundAttackTime(Actor* apActor);        // 0x14123d490
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,
                                          const TESObjectREFR* apSecond);   // 0x1410b6a90
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, Actor* apTarget, float afDistance,
                                  CombatFlagsT<__int64> aFlags);            // 0x1411f7b60
};

// src: PC_PDB_2019 CombatBehaviorGroundAttack  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorGroundAttack :
    public CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>
{
public:
    void Update();

    NiPointer<CombatPath> spPath;                                           // +0x000
    NiPointer<CombatDisableActionController> spDisableActionController;     // +0x008
    AITimer WaitTimer;                                                      // +0x010
};

// src: PC_PDB_2019 0x141150870
void CombatBehaviorGroundAttack::Update()
{
    CombatActorPtr spattacker;
    CombatBehaviorAccessors::GetAttacker(spattacker);

    if (!WaitTimer.IsRunning())
    {
        if (spPath.m_pObject)
        {
            spPath->Update();
            if (spPath->eState == COMBAT_PATH_STATE_FAILED)
            {
                CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
                pThread->SetFailed(true);
                pThread->Ascend();
            }
            else
            {
                const CombatPath* __restrict pPath = spPath.m_pObject;
                if (pPath->eState - 1 > 3)
                    spPath = 0;
            }
        }
        else
        {
            Actor* const pattacker = spattacker.pActor;
            const unsigned int nFlyState = pattacker->State.nFlyState;
            if (nFlyState == FLY_STATE_NONE)
            {
                if (!pattacker->HasRequestedFlight())
                {
                    spDisableActionController = 0;
                    WaitTimer.Reset(CombatAIFormulas::CalcGroundAttackTime(spattacker.pActor));
                }
            }
            else if (nFlyState == FLY_STATE_CRUISING)
            {
                CombatBehaviorThread::GetCurrentThread()->Ascend();
            }
        }
    }
    else
    {
        if (spPath.m_pObject)
        {
            spPath->Update();
            if (spPath->eState - 1 > 3 || CheckTargetChanged())
                spPath = 0;
        }
        else
        {
            CombatActorPtrHeld sptarget;
            Actor* const ptarget = CombatBehaviorAccessors::GetTarget(sptarget);

            Actor* const pattacker = spattacker.pActor;
            const CombatInventory* const pInventory =
                CombatBehaviorAccessors::GetCombatController()->pCombatInventory;
            const float fMaxRange = pInventory->fMaxRange;
            if (CombatUtilities::CalculateDistanceSquared(pattacker, ptarget) >=
                fMaxRange * fMaxRange)
            {
                spPath = CombatPathUtilities::CreatePath(pattacker, ptarget,
                                                        pInventory->fOptimalMinRange, 5);
                BSPathingRequest* const pRequest = spPath->QPathingRequest();
                pRequest->bAllowRotation = 0;
                pRequest->bAllowPartialPath = 1;
                spPath->Start();
            }

            if (sptarget.spActor.m_pObject)
                sptarget.spActor.m_pObject->DecRefCount();
        }
    }

    if (WaitTimer.IsRunning() && WaitTimer.Elapsed())
    {
        Actor* const pattacker = spattacker.pActor;
        if (!pattacker->IsMidAction() && pattacker->CanFly())
        {
            spPath = 0;
            spattacker.pActor->RequestFlight();
            WaitTimer.Clear();
        }
    }

    if (spattacker.spActor.m_pObject)
        spattacker.spActor.m_pObject->DecRefCount();
}
}   // namespace ns_CombatBehaviorGroundAttack_Update

// @f4 0x1411522f0  game/ai/combat/CombatBehaviorFlight.cpp:1037
namespace ns_CombatBehaviorFlyingAttack_Update {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
struct Actor {
  char objectData[0x20];
  NiRefObject handle;
  char referenceAndActorState[0x100];
  unsigned movementFlags;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);

struct CombatController {
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern float AITimer_fTimer;
extern SettingT<GameSettingCollection>
    fCombatFlyingAttackTargetDistanceThreshold;
void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void Start();
  virtual void Pause();
  virtual void Resume();
  virtual void Update();
  long references;
  unsigned flags, hActor, eState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Reset() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float interval) {
    fStartTime = AITimer_fTimer;
    fTargetTime = interval;
  }
};

struct CombatTargetSelectorFixed {
  char selectorState[0x20];
  unsigned flags;
  bool Valid() const { return (flags & 2) == 0; }
};
struct CombatDisableActionController;
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, const NiPoint3 *);
static inline bool InAttackRange(Actor *actor, const NiPoint3 &position) {
  float threshold = fCombatFlyingAttackTargetDistanceThreshold.uValue.f;
  float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, &position);
  return !(distance > threshold * threshold);
}
class CombatBehaviorFlyingAttack {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatTargetSelectorFixed> spTargetSelector;
  NiPointer<CombatDisableActionController> spDisableActionController;
  NiPoint3 TargetLocation;
  AITimer CheckTargetTimer;
  void Update();
};

// src: PC_PDB_2019 0x1411522f0
void CombatBehaviorFlyingAttack::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      CombatBehaviorThread_SetFailed(thread, true);
      CombatBehaviorThread_Ascend(thread);
    } else if (!spPath.ptr->Running()) {
      spPath.Reset();
    } else {
      if (AITimer_fTimer - CheckTargetTimer.fStartTime >=
          CheckTargetTimer.fTargetTime) {
        CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        ActorRef sptarget(
            ActorSource(state->spCachedTarget, ActorHandle(state->hTarget)));
        Actor *retained = sptarget.held;

        if (!spTargetSelector.ptr->Valid() ||
            !InAttackRange(sptarget.actor, TargetLocation)) {
          CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        }
        CheckTargetTimer.Start(0.5f);
        if (retained)
          retained->handle.release();
      }
    }
  } else {
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(
        ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
    Actor *retained = spattacker.held;
    if ((spattacker.actor->movementFlags & 0x1c000) != 0x18000)
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (retained)
      retained->handle.release();
  }
}
}   // namespace ns_CombatBehaviorFlyingAttack_Update
