// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include "NiRefObject.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/CombatBehaviorAction.h"
#include "BSHandleRefObject.h"
#include "shared/ActorStance.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorContext.h"
#include "types/CombatBehaviorTreeNode.h"
#include "shared/TESObjectWEAP.h"
#include "types/CombatBehaviorContextGun.h"
#include "types/TESObjectCELL.h"

// @f4 0x14088e990  game/ai/combat/CombatBehaviorRangedGun.cpp:170
namespace ns_CombatBehaviorContextGun_Update {
// CombatBehaviorContextGun::Update (0x14088e990, 1351 bytes).
// src: PC_PDB_2019 0x14088e990
//
// One update of the gun behaviour's shared context.  On the gun-state timer (or as soon as the
// combat group has changed its target) the attacker's gun state is pushed to the state the context
// wants, unless the attacker is in a stance transition or is already firing or reloading.  On the
// target timer the aim controller's alternate target is checked: one that has gone, has been
// blocked for too long or no longer passes the alternate-target test is dropped, and when the
// controller has no alternate target of its own a new one is looked for and taken when the
// attacker can aim at it.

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

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 NiPoint3A  (the aligned point the reference's data uses)
class NiPoint3A : public NiPoint3
{
public:
    float w;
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
    BSPointerHandle& operator=(const H& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class TESObjectREFR;
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve under the placeholder name the pack resolves by address, for the holders whose
// zero store the schedule may cross: it only reads the handle and writes the smart pointer.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h)
class OBJ_REFR
{
public:
    NiPoint3A Angle;                                            // +0x000
    NiPoint3A Location;                                         // +0x010
    std::aligned_storage<0x10, 8>::type ObjectReference;        // +0x020
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();                                // 0x140411410

    std::aligned_storage<0x90, 8>::type REFRData;               // +0x030
    OBJ_REFR data;                                              // +0x0c0
    std::aligned_storage<0x20, 8>::type REFRLoadedData;         // +0x0f0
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

// The gun states an actor moves through.  // src: reasoned from Actor::ChangeGunState
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_WANT_TO_FIRE = 1,
    GUN_STATE_FIRING = 2,
    GUN_STATE_WANT_TO_RELOAD = 3,
    GUN_STATE_RELOADING = 4
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>(nGunState); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    union
    {
        struct
        {
            volatile unsigned int bReanimating : 1;
            volatile unsigned int nWeaponState : 3;
            volatile unsigned int bWantBlocking : 1;
            volatile unsigned int bFlightBlocked : 1;
            volatile unsigned int nRecoil : 2;
            volatile unsigned int bAllowFlying : 1;
            volatile unsigned int bStaggered : 1;
            volatile unsigned int bInWrongProcessLevel : 1;
            volatile unsigned int nStance : 3;
            volatile unsigned int nGunState : 4;
            volatile unsigned int nInteractingState : 2;
            volatile unsigned int bHeadTrackRotation : 1;
            volatile unsigned int bInSyncAnim : 1;
        };
        volatile unsigned int uStateFlags;
    };
};


// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    ActorStance GetFullStance() const;                          // 0x140db8e40
    bool ChangeGunState(GUN_STATE aeGunState);                  // 0x140e05100

    std::aligned_storage<0x18, 8>::type MagicTargetData;        // +0x110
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

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    bool IsSet() const { return fTimeStamp > -FLT_MAX; }
    float GetElapsed() const { return IsSet() ? AITimer_fTimer - fTimeStamp : 0.0f; }

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    float fMinRange;                                            // +0x000
    float fMaxRange;                                            // +0x004
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    ActorHandle hAttacker;                                      // +0x068
    ActorHandle hTarget;                                        // +0x06c
    ActorHandle hLastTarget;                                    // +0x070
    std::aligned_storage<0x104, 4>::type TargetData;            // +0x074
    NiPointer<Actor> spCachedAttacker;                          // +0x178
    NiPointer<Actor> spCachedTarget;                            // +0x180
};

// src: PC_PDB_2019 CombatHandlePtrProxy<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                                                 // +0x000
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +0x008
};

// src: PC_PDB_2019 CombatTargetPtrProxy  (game/ai/combat/combatdefs.h)
class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>,
                             public CombatHandlePtrProxy<TESObjectREFR>
{
};

// src: PC_PDB_2019 CombatHandlePtr<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;                                      // +0x000
    T* pObject;                                                 // +0x008
};

// src: PC_PDB_2019 CombatTargetPtr  (game/ai/combat/combatdefs.h)
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR>
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);       // 0x1408aab30

    Actor* pActor;                                              // +0x010
};

class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation,
                          TESObjectREFR& arTarget);

    CombatTargetPtrProxy GetTarget() const;                     // 0x140898120

    CombatController* pCombatController;                        // +0x010
    NiPoint3 AimLocation;                                       // +0x018
    ObjectRefHandle hTarget;                                    // +0x024
    unsigned int ePriority;                                      // +0x028
    unsigned int eCurrentPriority;                               // +0x02c
    unsigned int uiOwnerID;                                      // +0x030
    CombatFlagsT<int> Flags;                                     // +0x034
    AITimer UpdateTimer;                                         // +0x038
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public CombatAimController
{
public:
    std::aligned_storage<0x64, 4>::type ProjectileData;         // +0x040
    float fImpactTime;                                          // +0x0a4
    float fFireTime;                                            // +0x0a8
    CombatRange Range;                                          // +0x0ac
    float fAimVariance;                                         // +0x0b4
    NiPointer<void> spFireNode;                                 // +0x0b8
    AITimeStamp fBlockedTimeStamp;                               // +0x0c0
    std::aligned_storage<0x08, 8>::type FireNodeName;           // +0x0c8
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    std::aligned_storage<0x158, 8>::type ThreadData;            // +0x000
    CombatBehaviorController* pController;                      // +0x158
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
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    CombatController* pCombatController;                        // +0x068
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

// The same holder for the step that only hands the pointer on: its pActor is written and never
// read back here.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

// The same holder, cleared where it is declared.
struct CombatActorPtrHeld2
{
    NiPointer<Actor> spActor;
    union
    {
        Actor* volatile pActorW;   // every store goes through the volatile view
        Actor* pActorR;            // every read through the plain one
    };
};

struct CombatActorPtrCleared
{
    CombatActorPtrCleared() { spActor.m_pObject = 0; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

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

    static bool TargetChanged()
    {
        const CombatController* const pCombatController = GetCombatController();
        return pCombatController->hTarget.iBits != pCombatController->hLastTarget.iBits;
    }

    // The attacker, with the resolve it needed reported separately so the caller can release it.
    __forceinline static Actor* GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved,
                                            unsigned int& aruStateFlags)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        Actor* pAttacker;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            if ((BSUntypedPointerHandle_21_5_hNull.iBits & 2) != 0)
            {
                if ((BSUntypedPointerHandle_21_5_hNull.iBits & 1) != 0)
                    pAttacker = arAttacker.spActor.m_pObject;
                else
                    pAttacker = arAttacker.spActor.m_pObject;
            }
            else
            {
                if ((BSUntypedPointerHandle_21_5_hNull.iBits & 1) != 0)
                    pAttacker = arAttacker.spActor.m_pObject;
                else
                    pAttacker = arAttacker.spActor.m_pObject;
            }
            arpResolved = pAttacker;
        }
        else
            pAttacker = kRef.pActor;
        aruStateFlags = pAttacker->State.uStateFlags;
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    __forceinline static void GetAttacker(CombatActorPtrHeld2& arAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            arAttacker.pActorW = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActorW = kRef.pActor;
        }
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            pTarget = arTarget.spActor.m_pObject;
        }
        if ((reinterpret_cast<unsigned __int64>(pTarget) & 2) != 0)
        {
            if ((reinterpret_cast<unsigned __int64>(pTarget) & 1) != 0)
                arTarget.pActor = pTarget;
            else
                arTarget.pActor = pTarget;
        }
        else
        {
            if ((reinterpret_cast<unsigned __int64>(pTarget) & 1) != 0)
                arTarget.pActor = pTarget;
            else
                arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The attacker and the target for the length of one call: the resolve is released again as
    // soon as the pointer has been taken out of it.
    __forceinline static void GetAttackerOnce(CombatActorPtr& arAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arAttacker.spActor);
            Actor* const pResolved = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pResolved;
            if (pResolved)
                pResolved->DecRefCount();
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
    }

    __forceinline static void GetTargetOnce(CombatActorPtr& arTarget)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arTarget.spActor);
            Actor* const pResolved = arTarget.spActor.m_pObject;
            arTarget.pActor = pResolved;
            if (pResolved)
                pResolved->DecRefCount();
        }
        else
        {
            arTarget.pActor = kRef.pActor;
        }
    }
};

class CombatTacticalUtilities
{
public:
    // 0x1409b5e20
    static bool CheckAlternateTarget(Actor& arAttacker, Actor& arTarget,
                                     TESObjectREFR& arAlternateTarget, const CombatRange& arRange);
    // 0x1409b5d90
    static TESObjectREFR* FindAlternateTarget(Actor& arAttacker, Actor& arTarget,
                                              const CombatRange& arRange);
};

class TESObjectWEAP;

typedef unsigned int BGSEquipIndex;

template <class TContext>
class CombatBehaviorContext
{
};

// How long the gun state is kept before it is looked at again.
extern const float fCombatRangedGunUpdateGunStateTime_uValue_str;
// How long an alternate target is kept before it is looked at again.
extern const float fCombatAlternateTargetUpdateTime_uValue_str;
// The shortest range an alternate target is looked for in.
extern const float fCombatAlternateTargetMinimumRange_uValue_str;
// How long the aim controller may have been blocked and still keep its alternate target.
extern const float fCombatAlternateTargetCheckBlockedTime_uValue_str;

// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    void Update();
    GUN_STATE GetDesiredGunState() const;                       // 0x14088f050

    AITimer TargetUpdateTimer;                                      // +0x00
    AITimer GunStateUpdateTimer;                                    // +0x08
    NiPointer<CombatProjectileAimController> spAimController;        // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;           // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                       // +0x28
    BGSEquipIndex EquipIndex;                                       // +0x38
};

// src: PC_PDB_2019 0x14088e990
void CombatBehaviorContextGun::Update()
{
    if (GunStateUpdateTimer.IsRunning() &&
        (GunStateUpdateTimer.Elapsed() || CombatBehaviorAccessors::TargetChanged()))
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        unsigned int uStateFlags;
        Actor* const pattacker =
            CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, uStateFlags);

        if (((uStateFlags >> 11) & 7U) - 2U > 3U)
        {
            if (((pattacker->State.nGunState - 2U) & ~2U) != 0)
            {
                if ((BSUntypedPointerHandle_21_5_hNull.iBits & 1) != 0)
                    pattacker->ChangeGunState(GetDesiredGunState());
                else
                    pattacker->ChangeGunState(GetDesiredGunState());
            }
        }

        GunStateUpdateTimer.Reset(fCombatRangedGunUpdateGunStateTime_uValue_str);

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();
    }

    if (TargetUpdateTimer.IsRunning() && TargetUpdateTimer.Elapsed())
    {
        CombatActorPtr sptarget;
        CombatActorPtrHeld2 spattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker);
        Actor* const ptarget = CombatBehaviorAccessors::GetTarget(sptarget);

        const float fMinimumRange = fCombatAlternateTargetMinimumRange_uValue_str;
        CombatRange range;
        range.fMinRange = spAimController->Range.fMinRange > fMinimumRange
            ? spAimController->Range.fMinRange
            : fMinimumRange;
        range.fMaxRange = spAimController->Range.fMaxRange > fMinimumRange
            ? spAimController->Range.fMaxRange
            : fMinimumRange;

        if (spAimController->hTarget.iBits != 0 &&
            (spAimController->pCombatController == 0 ||
             spAimController->pCombatController->hTarget.iBits != spAimController->hTarget.iBits))
        {
            CombatTargetPtr spalternateTarget(spAimController->GetTarget());
            TESObjectREFR* const palternateTarget = spalternateTarget.pObject;
            if (palternateTarget == 0 ||
                spAimController->fBlockedTimeStamp.GetElapsed() > fCombatAlternateTargetCheckBlockedTime_uValue_str ||
                !CombatTacticalUtilities::CheckAlternateTarget(*spattacker.pActorR, *ptarget,
                                                               *palternateTarget, range))
            {
                spAimController->hTarget = BSUntypedPointerHandle_21_5_hNull;
            }

            if (spalternateTarget.spObject.m_pObject)
                spalternateTarget.spObject.m_pObject->DecRefCount();
        }

        if (spAimController->hTarget.iBits == 0 ||
            (spAimController->pCombatController != 0 &&
             spAimController->pCombatController->hTarget.iBits == spAimController->hTarget.iBits))
        {
            CombatActorPtr sptargetonce;
            CombatBehaviorAccessors::GetTargetOnce(sptargetonce);
            CombatActorPtr spattackeronce;
            CombatBehaviorAccessors::GetAttackerOnce(spattackeronce);
            TESObjectREFR* const palternateTarget = CombatTacticalUtilities::FindAlternateTarget(
                *spattackeronce.pActor, *sptargetonce.pActor, range);
            if (palternateTarget)
            {
                Actor* const pattacker = spattacker.pActorR;
                if (spAimController->CheckAim(pattacker->GetFullStance(),
                                              pattacker->data.Location, *palternateTarget))
                {
                    spAimController->hTarget = palternateTarget->GetHandle();
                }
            }
        }

        TargetUpdateTimer.Reset(fCombatAlternateTargetUpdateTime_uValue_str);

        if (sptarget.spActor.m_pObject)
            sptarget.spActor.m_pObject->DecRefCount();
        if (spattacker.spActor.m_pObject)
            spattacker.spActor.m_pObject->DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorContextGun_Update

// @f4 0x14088f7e0  game/ai/combat/CombatBehaviorRangedGun.cpp:326
namespace ns_CombatBehaviorContextGun_CheckDetection {
class TESObjectCELL;


class HandleManager;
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
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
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

struct AITimeStamp {
  float fTime;
};
extern float AITimer_fTimer;
static inline float GetElapsedTime(AITimeStamp aStamp) {
  return AITimer_fTimer - aStamp.fTime;
}
class CombatState {
public:
  char unreachableData[0x20];
  bool bTargetDetected;
  bool bTargetLost;
  bool bTargetKnown;
  bool bTargetSuspected;
  bool bTargetInvestigated;
  bool bTargetConfirmed;
  bool bTargetLOS;
  bool bTarget360LOS;
  char losData[0x48 - 0x28];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp fTargetLastDetectedTimeStamp;
  AITimeStamp fTargetLastObstructedTimeStamp;
  float fTargetVisibility;
  AITimeStamp fLastAttackTimeStamp;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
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
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
namespace BSRandom {
float Float(float aMin, float aMax) throw();
}
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin;

template <class T> class CombatFlagsT {
public:
  T iFlags;
  bool IsSet(unsigned auiBit) const { return (static_cast<unsigned>(iFlags) >> auiBit) & 1; }
};
class CombatProjectileAimController {
public:
  char aimData[0x34];
  CombatFlagsT<int> Flags;
  bool CheckRange() throw();
  bool CheckFiringArc(float afMaxAngle) throw();
};
class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool IsChargingReload() const { return (flags >> 3) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> spAimController, spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool CheckDetection() const;
  float CalcSuppressiveFireTime() const throw();
};

// src: PC_PDB_2019 0x14088f7e0
bool CombatBehaviorContextGun::CheckDetection() const {
  CombatController *pcontroller = CurrentController();
  CombatState *pcombatState = pcontroller->pCombatState;
  Actor *pattacker = ActorRef(pcontroller->Attacker()).actor;
  unsigned stance = pattacker->state.GetStance();
  float freactionTime =
      ((stance - 2 > 3 || pattacker->state.GetGunState() == 6 ||
        pattacker->state.GetGunState() == 8) &&
       GetElapsedTime(pcombatState->fLastAttackTimeStamp) >=
           fCombatRangedGunTargetVisibleAttackThreshold.uValue.f)
          ? BSRandom::Float(fCombatRangedGunTargetVisibleReactionTimeMin.uValue.f,
                            fCombatRangedGunTargetVisibleReactionTimeMax.uValue.f)
          : 0.0f;
  if (pCurrentAimController == spAimController.ptr) {
    if (pcombatState->bTargetKnown &&
        GetElapsedTime(pcombatState->fTargetLastObstructedTimeStamp) >= freactionTime)
      return true;
    return false;
  }
  if (!pcombatState->bTargetConfirmed)
    return false;
  if (pcombatState->bTarget360LOS) {
    if (GetElapsedTime(pcombatState->fTargetLastObstructedTimeStamp) < freactionTime)
      return false;
    if (!spAimController.ptr->CheckRange())
      return false;
    if (!spAimController.ptr->CheckFiringArc(fCombatRangedGunProjectileFiringArc.uValue.f))
      return false;
  }
  if (pCurrentAimController->Flags.IsSet(6) || CalcSuppressiveFireTime() > 0.0f)
    return true;
  return false;
}
}   // namespace ns_CombatBehaviorContextGun_CheckDetection

// @f4 0x14088fb00  game/ai/combat/CombatBehaviorRangedGun.cpp:367
namespace ns_CombatBehaviorContextGun_CheckShouldReload {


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
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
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

struct AITimeStamp {
  float fTime;
};
class CombatState {
public:
  char stateData[0x48];
  AITimeStamp TargetLastSeenTime;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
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
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
extern float AITimer_fTimer;
extern const BGSEquipIndex BGSEquipIndex_INVALID;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent;
extern SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime;

class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool IsChargingReload() const { return (flags >> 3) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool IsChargingReload() const { return pInstanceData ? pInstanceData->IsChargingReload() : pObject->weaponData.IsChargingReload(); }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatProjectileAimController;
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> *spAimController, *spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool CheckShouldReload() const;
};

// src: PC_PDB_2019 0x14088fb00
bool CombatBehaviorContextGun::CheckShouldReload() const {
  bool bshouldReload = false;
  ActorRef spattacker(CurrentController()->Attacker());
  Actor *attacker = spattacker.actor;
  if (!attacker->IsAttacking(BGSEquipIndex_INVALID) && attacker->state.GetGunState() != 4 &&
      !attacker->IsMovementAnimationDriven()) {
    const BGSObjectInstanceT<TESObjectWEAP> &weapon = GetContext()->Weapon;
    float fclipPercent = attacker->GetAmmoClipPercentage(GetContext()->EquipIndex);
    if (fclipPercent <= 0.0f) {
      bshouldReload = true;
    } else {
      float fthreshold = weapon.IsChargingReload()
                             ? fCombatRangedGunReloadChargingClipPercent.uValue.f
                             : fCombatRangedGunReloadClipPercent.uValue.f;
      if (fclipPercent < fthreshold) {
        unsigned stance = attacker->state.GetStance();
        if (stance - 2 > 3) {
          AITimeStamp lastSeen = CurrentController()->pCombatState->TargetLastSeenTime;
          if (AITimer_fTimer - lastSeen.fTime > fCombatRangedGunReloadTargetLastSeenTime.uValue.f)
            bshouldReload = true;
        }
      }
    }
  }
  return bshouldReload;
}
}   // namespace ns_CombatBehaviorContextGun_CheckShouldReload

// @f4 0x140890760  game/ai/combat/CombatBehaviorRangedGun.cpp:552
namespace ns_CombatBehaviorGunBurstFire_Update {
// src: PC_PDB_2019 0x140890760
// CombatBehaviorGunBurstFire::Update
// Unit: Game/AI/Combat/CombatBehaviorRangedGun.cpp (CombatBehaviorRangedGun.obj)
//
// One update of a gun's burst: while the burst-fire timer runs, the combat attacker (the
// controller's cached pointer when it has one, otherwise the actor resolved from its handle into a
// smart pointer held for the length of the step) decides what happens.  A burst that has run its
// time is stopped, the cooldown is started, and the thread fails when the gun can no longer see or
// reach its target; a burst that is still running is given up when the actor can no longer attack,
// no longer aims at anything, or no longer has to suppress.  Once the burst is over, the behaviour
// restarts as soon as the cooldown has run.  The update itself is paced by its own timer.


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* m_pObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;      // 0x140e00a20
    bool IsBlindFiring() const;                             // 0x140e00d30

    bool GetBoolFlag(unsigned int auiFlag) const { return ((BoolFlags >> auiFlag) & 1) != 0; }

    unsigned char unk038[0x43c - 0x38];
    unsigned int BoolFlags;                                 // +0x43c
};

// The actor's bool flags: it is being interrupted out of whatever it is doing.
const unsigned int kActorBoolFlagInterrupted = 20;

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


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;


// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Restart();                     // 0x1410c7cb0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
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

class CombatBehaviorAccessors
{
public:
    static void Fail();                     // 0x140870280
};

// The time the combat AI is running on.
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


// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController
{
public:
    bool CheckRange();                      // 0x140ff2030
};


// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    void StopFiring();                      // 0x14088f500
    bool CheckDetection() const;            // 0x14088f7e0
    bool CheckAim() const;                  // 0x14088f9d0
    bool ShouldStopSuppression() const;     // 0x14088fe30
    float CalcCooldownTime() const;         // 0x1408900d0

    AITimer TargetUpdateTimer;                                      // +0x00
    AITimer GunStateUpdateTimer;                                    // +0x08
    NiPointer<CombatProjectileAimController> spAimController;       // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;           // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                       // +0x28
    BGSEquipIndex EquipIndex;                                       // +0x38
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;           // 0x140898070
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The context the current step of the behaviour tree runs on.
template <class TContext>
inline TContext* GetCurrentContext(const CombatBehaviorThread* apThread)
{
    return reinterpret_cast<TContext*>(apThread->ContextPtr.GetObject());
}

// How often a running burst is looked at.
extern const float fCombatRangedGunUpdateTime_uValue_str;

// src: PC_PDB_2019 CombatBehaviorGunBurstFire  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorGunBurstFire : public CombatBehaviorContextAction<CombatBehaviorContextGun>
{
public:
    void Update();

    AITimer UpdateTimer;                    // +0x00
    AITimer FireTimer;                      // +0x08
    AITimer CooldownTimer;                  // +0x10
};

// src: PC_PDB_2019 0x140890760
void CombatBehaviorGunBurstFire::Update()
{
    if (!UpdateTimer.Elapsed())
        return;

    CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
    CombatBehaviorContextGun* const pContext = GetCurrentContext<CombatBehaviorContextGun>(pThread);

    if (FireTimer.IsRunning())
    {
        CombatController* const pCombatController = pThread->pController->pCombatController;
        const ActorHandle hContext = pCombatController->hAttacker;
        CombatActorRef kRef;
        kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
        CombatActorPtr spattacker;
        Actor* pAttacker;
        Actor* pResolved = 0;
        spattacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, spattacker.spActor);
            pResolved = spattacker.spActor.m_pObject;
            pAttacker = pResolved;
        }
        else
            pAttacker = kRef.pActor;
        spattacker.pActor = pAttacker;

        const bool bBlindFiring = pAttacker->IsBlindFiring();
        if (FireTimer.Elapsed() && !bBlindFiring)
        {
            pContext->StopFiring();
            FireTimer.Clear();
            CooldownTimer.Reset(GetContext()->CalcCooldownTime());
            if (!pContext->CheckDetection() ||
                (pContext->pCurrentAimController != 0 &&
                 !pContext->pCurrentAimController->CheckRange()))
            {
                if ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0)
                    CombatBehaviorAccessors::Fail();
                else
                    CombatBehaviorAccessors::Fail();
            }
        }
        else if (pAttacker->GetBoolFlag(kActorBoolFlagInterrupted) ||
                 !(bBlindFiring ? pAttacker->IsAttacking(pContext->EquipIndex)
                                : pAttacker->IsAttacking(pContext->EquipIndex)) ||
                 (!bBlindFiring && !pContext->CheckAim()))
        {
            CombatBehaviorThread* const pFailedThread = CombatBehaviorThread::GetCurrentThread();
            pFailedThread->SetFailed(true);
            pFailedThread->Ascend();
        }
        else if (pContext->ShouldStopSuppression())
        {
            CombatBehaviorThread::GetCurrentThread()->Ascend();
        }

        if (pResolved)
            pResolved->DecRefCount();
    }
    else if (CooldownTimer.Elapsed())
    {
        pThread->Restart();
    }

    UpdateTimer.Reset(fCombatRangedGunUpdateTime_uValue_str);
}
}   // namespace ns_CombatBehaviorGunBurstFire_Update

// @f4 0x140890da0  game/ai/combat/CombatBehaviorRangedGun.cpp:673
namespace ns_CombatBehaviorGunFire_Update {
enum ATTACK_STATE_ENUM {};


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
  ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
  bool IsBlindFiring() const throw();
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
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  bool GetInitialUpdate() const throw();
  void Ascend() throw();
  void Restart() throw();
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
class CombatBehaviorGunFire {
  AITimer WaitTimer;

public:
  void Update() throw();
};
// src: PC_PDB_2019 0x140890da0
void CombatBehaviorGunFire::Update() throw() {
  if (!WaitTimer.IsSet() && !CombatBehaviorController_pCurrentThread->GetInitialUpdate()) {
    ActorRef spattacker(
        CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
    CombatBehaviorContextGun *context = CombatBehaviorController_pCurrentThread->Context();
    if (spattacker.actor->GetAttackState(context->EquipIndex) != 15 &&
        !spattacker.actor->IsBlindFiring())
      WaitTimer.Start(context->CheckAmmo() ? context->CalcFireWaitTime()
                                           : 0.0f);
  }
  if (WaitTimer.IsSet() && WaitTimer.Elapsed()) {
    if (CombatBehaviorController_pCurrentThread->Context()->ShouldStopSuppression())
      CombatBehaviorController_pCurrentThread->Ascend();
    else
      CombatBehaviorController_pCurrentThread->Restart();
  }
}
}   // namespace ns_CombatBehaviorGunFire_Update

// @f4 0x1408977a0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Exit {
class CombatBehaviorGunFire;
extern void CombatBehaviorContextGun_StopFiring(CombatBehaviorGunFire*);


struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct ObjectPtr {
    BehaviorFrames* pThread;
    unsigned uiStackIndex;
    unsigned depth;
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    unsigned char executionState[0x110];
    unsigned currentOffset;
    ObjectPtr current;
    ObjectPtr GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGunBurstFire {
public:
    unsigned char state[12];
    float burstTime;
    unsigned char timingState[8];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

extern const float real_ff7fffff;

template <>
// src: PC_PDB_2019 0x1408977a0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Exit(CombatBehaviorThread* apThread) const {
    CombatBehaviorGunBurstFire* behavior = reinterpret_cast<CombatBehaviorGunBurstFire*>(
        apThread->stack.pBuffer + apThread->currentOffset);
    if (behavior->burstTime > real_ff7fffff) {
        ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
        BehaviorFrames* frames = current.pThread;
        BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
        CombatBehaviorContextGun_StopFiring(reinterpret_cast<CombatBehaviorGunFire*>(frames->stack.pBuffer + entries[current.uiStackIndex].stackOffset));
    }
    apThread->stack.uiSize -= sizeof(CombatBehaviorGunBurstFire);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Exit
