// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "AITimeStamp.h"
#include "shared/BGSObjectInstance.h"
#include "shared/HandleManager.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/CombatBehaviorContext.h"
#include "types/RACE_DATA.h"
#include "types/CombatGroup.h"
#include "types/CombatState.h"
#include "types/CombatInventory.h"
#include "types/BGSLoadedReferenceCollection.h"
#include "TESForm.h"

// @f4 0x1410cc7f0  game/ai/combat/CombatBehaviorAcquire.cpp:187
namespace ns_CombatBehaviorContextAcquireObject_Enter {
// src: PC_PDB_2019 0x1410cc7f0
// CombatBehaviorContextAcquireObject::Enter
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)
//
// Entering the acquire-object behaviour.  The attacker comes from the thread-local behaviour
// state: the combat controller's cached pointer when it has one, otherwise the actor resolved
// from its handle into a smart pointer held for the length of the step.  While the retry timer
// has run out and nothing more important holds the resource, an actor that can use weapons, may
// pick objects up, has some confidence and can move looks for an object to acquire: it is worth
// walking to one only once the last acquisition is old enough, while the actor is not already
// pathing or fleeing, and then only when it fights unarmed or its target is far away.  Any other
// answer re-arms the retry timer and fails the behaviour.

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    // Release, then pick the other holder's object up again: dropping the last reference can run
    // arbitrary code, so the pointer has to be read back either way.
    template <class T, class S>
    void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
            arpOut = arSource.spActor.m_pObject;
    }
};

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
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


// src: PC_PDB_2019 TESRace  (shared/tesforms/character/tesrace.h)
class TESRace : public TESForm
{
public:
    bool QCanUseWeapons() const;                    // 0x140603fb0

    // The object-acquiring race flag (RACE_DATA::iFlags bit 28).
    bool QCanAcquireObjects() const
    {
        return (((unsigned int)Data.iFlags) >> 28) & 1;
    }

    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pSpellData;
    uint64_t unk058;
    uint64_t pFormSkin;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pKeywordsA;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk0a8;
    uint64_t pProperties;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    RACE_DATA Data;                                 // +0x180
};

enum ACTOR_CONFIDENCE
{
    ACTOR_CONFIDENCE_COWARD = 0,
    ACTOR_CONFIDENCE_CAUTIOUS = 1,
    ACTOR_CONFIDENCE_AVERAGE = 2,
    ACTOR_CONFIDENCE_BRAVE = 3,
    ACTOR_CONFIDENCE_FOOLHARDY = 4
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    ACTOR_CONFIDENCE GetActorConfidence();          // 0x140da3820
    bool CanMove() const;                           // 0x140d89c60
    bool HasActivePath() const;                     // 0x140daf880
    bool IsFleeing();                               // 0x140d97220

    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    TESRace* pRace;                                 // +0x418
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


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve as above (0x140023870), declared again for the target's call site alone: the
// holder it fills is not touched through anything but the argument, so nothing else in the block
// has to be assumed to read it.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern const float AITimer_fTimer;

class AITimer
{
public:
    AITimer() { }

    bool QDone() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};


// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)

class CombatBlackboard
{
public:
    // 0x1409baf30 (AITimer), 0x14088a390 (AITimeStamp)
    template <class T> T GetValue(const CombatBlackboardKey<T>& arKey) const;
    // 0x1409bb070 (AITimer)
    template <class T> void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// The acquire-object retry timer, the acquire-object resource name, and the time stamp of the
// last object the actor went for.
extern const CombatBlackboardKey<AITimer> AcquireObjectTimerKey;
extern const BSFixedString CombatMovementResource;
extern const CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;

// The shortest gap between two acquisitions, the greatest distance to a target that still leaves
// time to acquire something, and the retry delay after a refused acquisition.
extern const float fCombatAcquireObjectDisarmedTime_uValue_str;
extern const float fCombatAcquireObjectMinimumTargetDistance_uValue_str;
extern const float fCombatAcquireObjectRetryDelay_uValue_str;

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    unsigned int GetResourcePriority(const BSFixedString& arName) const;    // 0x1410c0210

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk020;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pDefaultThread;
    CombatController* pCombatController;            // +0x068
};


// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                      // +0x040
    CombatState* pCombatState;                      // +0x048
    CombatInventory* pCombatInventory;              // +0x050
    CombatBlackboard* pCombatBlackboard;            // +0x058
    CombatBehaviorController* pBehaviorController;  // +0x060
    ActorHandle hAttacker;                          // +0x068
    ActorHandle hTarget;                            // +0x06c
    ActorHandle hLastTarget;                        // +0x070
    unsigned int eCurrentStance;                    // +0x074
    unsigned int eDesiredStance;                    // +0x078
    unsigned int unk07c;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    NiPointer<Actor> spCachedAttacker;              // +0x178
    NiPointer<Actor> spCachedTarget;                // +0x180
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t ContextPtr_pThread;
    uint64_t unk130;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pController;          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);                        // 0x1410b1da0
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,     // 0x1410b6a90
                                          const TESObjectREFR* apSecond);

    // Is the target too far away to be worth leaving it for an object?
    static __forceinline bool IsTargetOutOfAcquireRange(Actor* apAttacker, Actor* apTarget)
    {
        const float fMaxTargetDistance = fCombatAcquireObjectMinimumTargetDistance_uValue_str;
        return ((reinterpret_cast<uintptr_t>(apTarget) & 1) != 0
                    ? CalculateDistanceSquared(apAttacker, apTarget)
                    : CalculateDistanceSquared(apAttacker, apTarget)) >
               fMaxTargetDistance * fMaxTargetDistance;
    }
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
    // Written for the behaviour's own bookkeeping and never read back here.
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->hAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->hTarget;
    }
    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->spCachedAttacker.m_pObject;
    }
    static Actor* GetCachedTarget()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->spCachedTarget.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker, Actor*& arpResolved)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
        Actor* pAttacker;
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        else
            pAttacker = kRef.pActor;
        return pAttacker;
    }

    // The actor to use comes back through a reference as well: the behaviour has the pointer
    // before the holder is filled in.
    static void GetTarget(CombatActorPtr& arTarget, Actor*& arpResolved, Actor*& arpTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedTarget();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
        arpResolved = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            arpTarget = arpResolved;
            arTarget.pActor = arpResolved;
            return;
        }
        arpTarget = kRef.pActor;
        arTarget.pActor = kRef.pActor;
    }
};

// game/ai/combat/combatbehaviorcontext.h
template <class TContext>
class CombatBehaviorContext
{
public:
    void Fail();                                    // 0x1410d7f70
};

class CombatPath;

// src: PC_PDB_2019 CombatAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;    // +0x00
    uint64_t Object;                                                        // +0x08
    uint64_t Object_spInstanceData_pPtr;
    float fRadius;                                                          // +0x18
    float fLocationX;                                                       // +0x1c
    float fLocationY;                                                       // +0x20
    float fLocationZ;                                                       // +0x24
    float fAngle;                                                           // +0x28
    unsigned int unk02c;
};

// src: PC_PDB_2019 CombatBehaviorContextAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatBehaviorContextAcquireObject
    : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();

    CombatAcquireObject Object;                     // +0x00
    CombatAcquireObject SecondaryObject;            // +0x30
    NiPointer<CombatPath> spPath;                   // +0x60
};

// src: PC_PDB_2019 0x1410cc7f0
void CombatBehaviorContextAcquireObject::Enter()
{
    CombatActorPtr spattacker;
    Actor* pResolvedAttacker;
    Actor* const pAttacker = CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker);

    CombatBehaviorController* const pController = CombatBehaviorController_pCurrentThread->pController;
    spattacker.pActor = pAttacker;
    CombatController* const pCombatController = pController->pCombatController;

    if (pCombatController->pCombatBlackboard->GetValue<AITimer>(AcquireObjectTimerKey).QDone() &&
        pCombatController->pBehaviorController->GetResourcePriority(CombatMovementResource) < 3)
    {
        bool bAcquire = false;
        if (pAttacker->pRace->QCanUseWeapons() && pAttacker->pRace->QCanAcquireObjects() &&
            pAttacker->GetActorConfidence() != ACTOR_CONFIDENCE_COWARD && pAttacker->CanMove())
        {
            if (AITimer_fTimer - pCombatController->pCombatBlackboard
                    ->GetValue<AITimeStamp>(CombatDisarmedTimeStampKey).fTimeStamp < fCombatAcquireObjectDisarmedTime_uValue_str)
            {
                bAcquire = true;
            }
            else if (!pAttacker->HasActivePath() && !pAttacker->IsFleeing())
            {
                CombatActorPtr sptarget;
                Actor* pResolvedTarget;
                Actor* pTarget;
                CombatBehaviorAccessors::GetTarget(sptarget, pResolvedTarget, pTarget);

                if (CombatUtilities::IsActorUsingUnarmed(pAttacker) ||
                    CombatUtilities::IsTargetOutOfAcquireRange(pAttacker, pTarget))
                    bAcquire = true;

                if (pResolvedTarget)
                    pResolvedTarget->DecRefCountThen(pResolvedAttacker, spattacker);
            }
        }

        if (!bAcquire)
        {
            AITimer kTimer;
            kTimer.fStartTime = AITimer_fTimer;
            kTimer.fTargetTime = fCombatAcquireObjectRetryDelay_uValue_str;
            pCombatController->pCombatBlackboard->Set<AITimer>(AcquireObjectTimerKey, kTimer);
            Fail();
        }
    }
    else
        Fail();

    if (pResolvedAttacker)
        pResolvedAttacker->DecRefCount();
}
}   // namespace ns_CombatBehaviorContextAcquireObject_Enter

// @f4 0x1410ccb20  game/ai/combat/CombatBehaviorAcquire.cpp:270
namespace ns_CombatBehaviorContextAcquireObject_Exit {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  int GetFormType() const { return formType; }
};
class AIProcess {
public:
  ObjectRefHandle GetCurrentFurniture() const throw();
  ObjectRefHandle GetOccupiedFurniture() const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  void ClearFurniture() throw();
  char actorData[0x2d0];
  AIProcess *pCurrentProcess;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

extern float AITimer_fTimer;
extern float fCombatAcquireObjectDisarmedTime_uValue_str, fCombatAcquireObjectSearchDisarmedFailedDelay_uValue_str, fCombatAcquireObjectSearchFailedDelay_uValue_str, fCombatAcquireObjectSearchSuccessDelay_uValue_str;

class AITimeStamp {
public:
  AITimeStamp() throw() {}
  float GetElapsed() const { return AITimer_fTimer - fTime; }
  float fTime;
};
class AITimer {
public:
  AITimer() throw() {}
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTimer; }
  void Start(float afTimer) {
    fStartTime = AITimer_fTimer;
    fTimer = afTimer;
  }
  float fStartTime, fTimer;
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
  template <class T> void Set(const CombatBlackboardKey<T> &arKey, const T &arData) throw();
};
extern CombatBlackboardKey<AITimer> AcquireObjectTimerKey;
extern CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;

class CombatController {
public:
  char behaviorState[0x58];
  CombatBlackboard *pBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackState[0x148];
  int iState;
  char executionState[0xc];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char pad04[4];
  TESForm *pObject;
  char objectData[0x20];
};
class CombatPath;
class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
public:
  CombatAcquireObject Object;
  CombatAcquireObject SecondaryObject;
  NiPointer<CombatPath> spPath;
  void Exit();
};

// src: PC_PDB_2019 0x1410ccb20
void CombatBehaviorContextAcquireObject::Exit() {
  CombatController *pController = GetCombatController();
  if (pController->pBlackboard->GetValue(AcquireObjectTimerKey).Expired()) {
    float ftimer;
    if (CombatBehaviorController_pCurrentThread->iState == 1)
      ftimer = pController->pBlackboard->GetValue(CombatDisarmedTimeStampKey).GetElapsed() < fCombatAcquireObjectDisarmedTime_uValue_str ? fCombatAcquireObjectSearchDisarmedFailedDelay_uValue_str : fCombatAcquireObjectSearchFailedDelay_uValue_str;
    else
      ftimer = fCombatAcquireObjectSearchSuccessDelay_uValue_str;
    AITimer timer;
    timer.Start(ftimer);
    pController->pBlackboard->Set(AcquireObjectTimerKey, timer);
  }
  if (Object.pObject) {
    switch (Object.pObject->GetFormType()) {
    case 0x2a:
    case 0x37: {
    CombatController *pCombatController = GetCombatController();
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    if (spattacker && spattacker->pCurrentProcess && spattacker->pCurrentProcess->GetCurrentFurniture().iBits &&
        !spattacker->pCurrentProcess->GetOccupiedFurniture().iBits)
      spattacker->ClearFurniture();
    } break;
    }
  }
}
}   // namespace ns_CombatBehaviorContextAcquireObject_Exit

// @f4 0x1410cdf70  game/ai/combat/CombatBehaviorAcquire.cpp:584
namespace ns_CombatBehaviorFindObject_EvaluateWeapon {
class Actor;
class HandleManager;
class TESObjectREFR;
class TESBoundObject;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void CallDeleteThis() throw() { DeleteThis(); }
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      CallDeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned flags;
  bool IsFlagSet(unsigned bit) const { return ((flags >> bit) & 1u) != 0; }
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool operator==(const BSPointerHandle &h) const {
    return this->value == h.value;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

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
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

struct BSIntrusiveRefCounted {
  volatile long refCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  static void Destroy(T *p) throw() { delete p; }
  static void Release(T *p) throw() {
    if (p && !_InterlockedDecrement(&p->refCount))
      Destroy(p);
  }
  ~BSTSmartPointer() throw() { Release(ptr); }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy) throw();
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  const T *get() const { return static_cast<const T *>(pObject); }
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData = 0)
      : BGSObjectInstance(apObject, apInstanceData) {}
};

class CombatAcquireObject {
public:
  ObjectHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  CombatAcquireObject()
      : Object(0, 0), fRadius(-1.0f), Location(NiPoint3_ZERO),
        fAngle(-3.402823466e+38f) {}
  CombatAcquireObject(const ObjectHandle &ahRef, float afRadius,
                      const BGSObjectInstance &arObject)
      : hRef(ahRef), Object(arObject), fRadius(afRadius),
        Location(NiPoint3_ZERO), fAngle(-3.402823466e+38f) {}
  bool IsValid() const { return hRef.value != 0; }
};

class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm* pSpace;
};

class TESAmmo : public TESForm {};
class CombatInventory {
public:
  bool HasItem(const BGSObjectInstance &) const throw();
};
class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char pad20[0x198 - 0x20];
  InstanceData weaponData;
  char remainingWeaponData[0x2cf - 0x208];
  signed char weaponType;
  TESAmmo *GetAmmo(const InstanceData *apData) const {
    return apData ? apData->pAmmo : weaponData.pAmmo;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  NiPoint3A Rotation;
  NiPoint3A Location;
  TESForm *pObjectReference;
  char extraState[0x100 - 0xe8];
  class ExtraDataList *extraList;

  BGSWorldLocation GetWorldLocation() const throw();
  ObjectHandle GetHandle() throw();
  float GetModelBoundXYSize() const throw();
};

class Actor : public TESObjectREFR {
public:
  char pad110[0x2d0 - 0x110];
  unsigned uiFlags;
  bool IsTeammate() const { return (uiFlags >> 26) & 1; }
};

struct FindObjectData {
  ObjectHandle hRef;
  char pad04[0x14];
  float fDistanceSquared;
  unsigned pad1c;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return begin()[i]; }
};
extern void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor(void *self) throw();
extern void FindObjectIterator_ctor_TESBoundObject(void *self, TESForm *apForm, TESObjectREFR *apRef,
                          const NiPoint3 &arLocation, float afRadius) throw();
class FindObjectIterator {
public:
  __forceinline FindObjectIterator(TESForm *apForm, TESObjectREFR *apRef,
                                   const NiPoint3 &arLocation, float afRadius) {
    FindObjectIterator_ctor_TESBoundObject(this, apForm, apRef, arLocation, afRadius);
  }
  ~FindObjectIterator() throw() { BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor(&ObjectArray); }
  char iteratorState[0x20];
  BSScrapArray<FindObjectData> ObjectArray;
  NiPoint3 SearchCenter;
  float fSearchRadius;
};

class CombatState;
class CombatController {
public:
  char pad00[0x48];
  CombatState* pTarget;
  CombatInventory *pInventory;
  CombatInventory *GetInventory() const { return pInventory; }
};
extern void BGSLoadedReferenceCollection_GatherObjects(BGSLoadedReferenceCollection *self,
                          FindObjectIterator &arIterator,
                          unsigned auiFindFlags) throw();
extern bool CombatInventory_HasItem(const CombatInventory *self,
                          const BGSObjectInstance &arItem) throw();
extern float CombatInventory_CalculateItemScore(const CombatInventory *self,
                           const BGSObjectInstance &arItem,
                           TESForm *apSecondaryItem) throw();
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern float fCombatAcquireObjectPickupSecondaryItemScoreMult_uValue_str;
extern float fCombatAcquireObjectMinimumOffensiveScoreMult_uValue_str;
extern float fCombatAcquireObjectScoreRatioMax_uValue_str;

class CombatRange {
public:
  float fMinRange, fMaxRange;
  float Interpolate(float fraction) const {
    return fMinRange + fraction * (fMaxRange - fMinRange);
  }
};
class CombatPath;
class CombatBehaviorFindObject {
public:
  class SearchData {
  public:
    CombatController *pCombatController;
    Actor *pAttacker;
    char pad10[0x48 - 0x10];
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    int CheckLocation(const BGSWorldLocation &arWorldLocation,
                      float afDistanceSquared) const throw();
  };
  class ObjectArrayT : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    unsigned BSTArray_Add_CombatBehaviorFindObject(CombatAcquireObject aP0, CombatAcquireObject aP1,
                           float aP2) throw();
  };
  ObjectArrayT ObjectArray;
  CombatPath* spPath;

protected:
  void EvaluateWeapon(TESObjectREFR *apWeaponRef,
                      const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                      float afDistanceSquared, const SearchData &arSearchData);
};

extern bool Actor_CanUseWeapon(const Actor *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          bool) throw();
extern bool CombatInventory_CheckCanEquip_BGSObjectInstance(const CombatInventory *,
                          const BGSObjectInstance &) throw();
extern unsigned ExtraDataList_GetAmmoCount(const ExtraDataList *) throw();
extern float fCombatAcquireWeaponFindAmmoDistance_uValue_str, fCombatAcquireWeaponMeleeScoreMult_uValue_str;

// src: PC_PDB_2019 0x1410cdf70
void CombatBehaviorFindObject::EvaluateWeapon(
    TESObjectREFR *apWeaponRef,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistanceSquared,
    const SearchData &arSearchData) {
  CombatAcquireObject ammoItem;
  if (apWeaponRef->IsFlagSet(23))
    return;
  if (arSearchData.bTargetUnreachable &&
      static_cast<unsigned char>(arWeapon.get()->weaponType - 7) > 2)
    return;
  if (arWeapon.get()->weaponType == 10 || arWeapon.get()->weaponType == 11)
    return;
  if (!Actor_CanUseWeapon(arSearchData.pAttacker, arWeapon, false) ||
      !CombatInventory_CheckCanEquip_BGSObjectInstance(arSearchData.pCombatController->GetInventory(), arWeapon))
    return;
  if (arSearchData.CheckLocation(apWeaponRef->GetWorldLocation(),
                                 afDistanceSquared) != 13)
    return;
  TESAmmo *ammo =
      arWeapon.get()->GetAmmo(static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.spInstanceData.ptr));
  int result = 13;
  if (ammo && !ExtraDataList_GetAmmoCount(apWeaponRef->extraList) &&
      !arSearchData.pCombatController->GetInventory()->HasItem(
          BGSObjectInstanceT<TESAmmo>(ammo))) {
    FindObjectIterator ammoIterator(ammo,
                                    arSearchData.pAttacker,
                                    apWeaponRef->Location, fCombatAcquireWeaponFindAmmoDistance_uValue_str);
    BGSLoadedReferenceCollection_GatherObjects(pLoadedReferenceCollection, ammoIterator,
                  (arSearchData.pAttacker->IsTeammate() ? 0 : 8) | 3);
    for (unsigned i = 0;
         i < ammoIterator.ObjectArray.size && !ammoItem.IsValid(); ++i) {
      NiPointer<TESObjectREFR> spammoRef;
      ObjectManager::GetSmartPointer(ammoIterator.ObjectArray[i].hRef,
                                     spammoRef);
      if (spammoRef.ptr) {
        if (arSearchData.CheckLocation(
                spammoRef.ptr->GetWorldLocation(),
                ammoIterator.ObjectArray[i].fDistanceSquared) != 0) {
          ammoItem = CombatAcquireObject(spammoRef.ptr->GetHandle(),
                                         spammoRef.ptr->GetModelBoundXYSize(),
                                         BGSObjectInstanceT<TESAmmo>(ammo));
        }
      }
    }
    result = ammoItem.IsValid() ? 13 : 10;
  }

  if (result != 13)
    return;
  float score = CombatInventory_CalculateItemScore(arSearchData.pCombatController->GetInventory(),
                              arWeapon, ammo);
  score *= static_cast<unsigned>(arWeapon.get()->weaponType + 1) <= 7
               ? fCombatAcquireWeaponMeleeScoreMult_uValue_str
               : 1.0f;
  const ObjectHandle ammoHandle = ammoItem.hRef;
  score *= ammoHandle.value && !(ammoHandle == apWeaponRef->GetHandle())
               ? fCombatAcquireObjectPickupSecondaryItemScoreMult_uValue_str
               : 1.0f;
  if (!(score > arSearchData.fCurrentOffensiveScore * fCombatAcquireObjectMinimumOffensiveScoreMult_uValue_str))
    return;
  float distance = arSearchData.AcquireRange.fMaxRange;
  float ratio = arSearchData.fCurrentOffensiveScore > 0.0f
                    ? score / arSearchData.fCurrentOffensiveScore
                    : 3.402823466e+38f;
  if (ratio < fCombatAcquireObjectScoreRatioMax_uValue_str) {
    distance = arSearchData.AcquireRange.Interpolate((ratio - 1.0f) /
                                                     (fCombatAcquireObjectScoreRatioMax_uValue_str - 1.0f));
  }
  if (afDistanceSquared > distance * distance)
    return;
  CombatAcquireObject weaponItem(apWeaponRef->GetHandle(),
                                 apWeaponRef->GetModelBoundXYSize(), arWeapon);
  ObjectArray.BSTArray_Add_CombatBehaviorFindObject(weaponItem, ammoItem, score);
}
}   // namespace ns_CombatBehaviorFindObject_EvaluateWeapon
