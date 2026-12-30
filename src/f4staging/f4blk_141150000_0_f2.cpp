// src/f4staging/f4blk_141150000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x141150870
namespace f4m_141150870 {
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

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1);
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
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

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class HandleManager;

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
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 IMovementState  (bspathfinding/imovementstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiStateFlags;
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
extern float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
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
    virtual void Unk_006();
    virtual void Start();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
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

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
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
        : pActor(apActor), hActor(apActor ? DAT_1438cce04 : arhContext)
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
            FUN_140023870(kRef.hActor, arTarget.spActor);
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
}   // namespace f4m_141150870
