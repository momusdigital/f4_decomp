// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "NiRefObject.h"
#include <type_traits>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "shared/AStarSearchBase.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatEvent.h"
#include "shared/CombatEventT.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/NavMeshInfo.h"
#include "shared/OpLessThan.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "BSScrapArray.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "ActorState.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverData.h"
#include "types/CombatState.h"
#include "types/CombatInventoryItemDataMap.h"
#include "types/EquipSlotData.h"
#include "types/CombatEquipment.h"
#include "types/CombatEquippedItem.h"
#include "types/TESCombatStyle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatPathController.h"
#include "types/CombatUnreachableTarget.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatSuppressiveFireRequest.h"
#include "types/CombatActorHitEvent.h"
#include "IMovementState.h"
#include "types/CombatInventory.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorContextCover.h"
#include "types/BSFastNavmeshTriLocation.h"

// @f4 0x1411b9eb0  game/ai/combat/CombatBehaviorUseCover.cpp:263
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextCover_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
// CombatBehaviorContextCover::Update (0x1411b9eb0, 1566 bytes)
// src: PC_PDB_2019 0x1411b9eb0
//
// One update step of the cover the attacker is using. A cover location that no longer checks out
// fails the behaviour; otherwise the actor shuffles along its cover edge towards the place it can
// attack the target from. The attack offset is recalculated while the target's location is known and
// the actor is crouched behind the cover; the actor shuffles when the offset or the attack location
// moved far enough, the shuffle distance is clamped and signed by the direction of the move, and the
// location it ends at has to be reachable in a straight line and worth the animation. The cover's
// attack location is then kept up to date with what the animation moved to.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// The game time in seconds (AITimer::fTimer).
extern float AITimer_fTimer;

// The settings this step reads, by the address of their float value.
extern float fCombatCoverShuffleDistanceMin_uValue_str;   // fCombatCoverShuffleDistanceMin
extern float fCombatCoverShuffleDistanceMax_uValue_str;   // fCombatCoverShuffleDistanceMax
extern SettingT<GameSettingCollection> fCombatCoverUpdateTime;

// The origin the target location starts from.
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

// The null actor handle, BSUntypedPointerHandle<21, 5>::hNull.
class CombatBehaviorThread;

// The behaviour thread the engine keeps in thread-local storage; its slot sits 0x8f0 bytes into the
// module's thread-local block.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 AITimer  (gamebryo/game/ai/aitimer.h)
class AITimer
{
public:
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    // Move the deadline afTime seconds out without restarting the timer.
    void Postpone(float afTime) { fTargetTime = afTime + AITimer_fTimer - fStartTime; }

    float fStartTime;
    float fTargetTime;
};


// src: PC_PDB_2019 ActorStance  (shared/ai/actordefshared.h)
class ActorStance
{
public:
    ActorStance() {}
    ActorStance(const ActorStance& arOther, unsigned char aucModifier)
        : ucStance(arOther.ucStance), ucStanceModifier(aucModifier), bMirrored(arOther.bMirrored)
    {
    }
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// The stances an actor can be in. The cover code only names the two it tests for a range.
enum ACTOR_STANCE
{
    ACTOR_STANCE_STAND = 0,
    ACTOR_STANCE_COVER_FIRST = 2,
    ACTOR_STANCE_CROUCH = 4,
    ACTOR_STANCE_COVER_LAST = 5
};

// src: PC_PDB_2019 IMovementState / ActorState  (gamebryo/game/ai/actorstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
};

class ActorState : public IMovementState
{
public:
    bool IsHidingBehindCover() const throw();   // 0x1408986d0

    // The four stances the actor holds cover in, and the two of them it crouches in and attacks from
    // the edge of its cover in.
    bool IsCoverStance() const
    {
        return nStance >= ACTOR_STANCE_COVER_FIRST && nStance <= ACTOR_STANCE_COVER_LAST;
    }
    bool IsCrouchedCoverStance() const
    {
        return nStance >= ACTOR_STANCE_CROUCH && nStance <= ACTOR_STANCE_COVER_LAST;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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

    T* m_pObject;
};


class Actor;
class TESBoundObject;

// src: PC_PDB_2019 NI_OBJECT  (the 16 byte aligned point reference data uses)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 OBJ_REFR  (gamebryo/game/form/tesobjectrefr.h)
class __declspec(align(16)) OBJ_REFR
{
public:
    NiPoint3A Angle;                   // +0x00
    NiPoint3A Location;                // +0x10
    TESBoundObject* pObjectReference;  // +0x20
};

// src: PC_PDB_2019 TESObjectREFR  (the bases between TESForm and its own data are not described)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned __int64 unk030[0x12];   // +0x030
    OBJ_REFR data;                   // +0x0c0
    unsigned __int64 unk0f0[0x4];    // +0x0f0
};

extern bool Actor_IsPathing(const Actor* apActor) throw();   // Actor::IsPathing

// src: PC_PDB_2019 Actor  (gamebryo/game/actor.h)
class Actor : public TESObjectREFR
{
public:
    bool IsMovementAnimationDriven() const throw();                              // 0x140d89f00
    bool IsBlindFiring() const throw();                                          // 0x140e00d30
    ActorStance GetFullStance() const throw();                                   // 0x140db8e40
    BGSEquipIndex GetRangedWeaponEquipIndex() const throw();   // 0x140dfff60
    float GetFireLocationHorizontalOffset(BGSEquipIndex aEquipIndex,
                                          const ActorStance& arStance) const throw();   // 0x140e04a80

    unsigned __int64 unk110[0x3];   // +0x110
    ActorState State;               // +0x128
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21, 5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    unsigned int iBits;
};

class HandleManager;


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The null actor handle, BSUntypedPointerHandle<21, 5>::hNull.
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 BSPointerHandleManagerInterface<T, M>
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspObject) throw()
    {
        unsigned int iHandle = arHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & 0x1fffffu;
            unsigned int uiAge = iHandle & 0x3e00000u;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000u) || (rEntry.iBits & 0x3e00000u) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 CombatObject  (gamebryo/game/ai/combat/combatobject.h)
class CombatObject
{
public:
    virtual ~CombatObject();

    unsigned __int64 unk008;
};


// src: PC_PDB_2019 CombatCoverEdge  (gamebryo/game/ai/combat/combatcoverutilities.h)
class CombatCoverEdge
{
public:
    float GetOffset(const NiPoint3& arLocation) const throw();   // 0x1410086f0

    BSNavmeshEdgeHandle hEdge;               // +0x00
    NiPoint3 VertexArray[2];                 // +0x18
    NiPoint3 Normal;                         // +0x30
    NiPoint3 EdgeVector;                     // +0x3c
    float fLength;                           // +0x48
    unsigned int uiCoverKey;                 // +0x4c
    unsigned short usCoverEdgeIndexArray[2]; // +0x50
};


class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// src: PC_PDB_2019 CombatCoverLocation  (gamebryo/game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    CombatCoverEdge CoverEdge;               // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment; // +0x068
    NiPoint3 CoverLocation;                  // +0x080
    NiPoint3 AttackLocation;                 // +0x08c
    NiPoint3 ThreatLocation;                 // +0x098
    ActorHandle hActor;                      // +0x0a4
    int eActorStance;                        // +0x0a8
    int iFlags;                              // +0x0ac
    float fCoverOffset;                      // +0x0b0
    float fAttackOffset;                     // +0x0b4
    unsigned char ucMinHeight;               // +0x0b8
    unsigned char ucMaxHeight;               // +0x0b9
};

__forceinline float CalcAttackOffHelper(
    const CombatCoverLocation* apCL, bool abMirrored, float afAbsFireOffset,
    Actor* apAttacker, const NiPoint3& arTargetLoc);
class CombatCoverUtilities
{
public:
    static float CalculateCoverAttackOffset(const CombatCoverEdge& arEdge,
                                            const CombatCoverEdgeSegment& arSegment,
                                            const NiPoint3& arCoverLocation, float afCoverOffset,
                                            unsigned int auiFlags, float afAttackOffset,
                                            float afCoverRadius, const NiPoint3& arTargetLocation) throw();  // 0x14100d3d0
};

namespace CombatCoverActorUtilities
{
    float CalculateActorCoverRadius(Actor& arActor) throw();                                    // 0x1410110b0
    void SetCoverAimAngles(Actor* apActor, const CombatCoverLocation* apCoverLocation) throw(); // 0x141011a90
}

class CombatUtilities
{
public:
    static bool CheckStraightPathFast(TESObjectREFR* apReference, const NiPoint3& arStart,
                                      NiPoint3& arEnd, float afMaxSlope,
                                      float afRadius) throw();                             // 0x1410b49f0
    static float CalculateDistanceSquared(const TESObjectREFR* apReference,
                                          const NiPoint3& arLocation) throw();             // 0x1410b6b10
};

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data() {}
        __forceinline static Data Make(unsigned int auiData)
        {
            Data d;
            Data* ap[1] = { &d };
            ap[0]->uiData = auiData;
            return d;
        }

        union
        {
            float fData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (gamebryo/game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        MELEE_ATTACK = 0x0,
        COVER_SHUFFLE = 0x1d
    };

    // The game's own copies are non-throwing, so a scope that holds one needs no exception state.
    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();   // 0x140ff9600
    ~CombatAnimation() throw();                                                           // 0x140863280

    bool Check() throw();                                     // 0x140ff98b0
    bool ExecuteTween(const NiPoint3& arLocation) throw();    // 0x140ff98e0

    unsigned __int64 pNavMeshInfo[0x11];   // +0x000 (the action data and the clip data)
    int eState;                      // +0x088
};

// src: PC_PDB_2019 CombatState  (gamebryo/game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const throw();   // 0x14108d640
};


class CombatMovementEvent : public CombatEventT<CombatMovementEvent>
{
public:
    CombatMovementEvent(Actor* apActor, const NiPoint3& arLocation)
        : pActor(apActor), Location(arLocation)
    {
    }

    Actor* pActor;      // +0x00
    NiPoint3 Location;  // +0x08
};

// src: PC_PDB_2019 CombatEventSource / CombatController
class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent) throw();   // 0x1411c8a20

    unsigned __int64 pNavMeshInfo[0x9];   // +0x000
};

template <class T>
struct CombatHandlePtrProxy
{
    CombatHandlePtrProxy(T* apPointer, ActorHandle arhHandle)
        : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : arhHandle)
    {
    }
    T* pPointer;
    ActorHandle hHandle;
};

class CombatController : public CombatEventSource
{
public:
    bool Notify(const CombatMovementEvent& arEvent) throw() { return NotifyInternal(arEvent); }

    CombatState* pCombatState;                 // +0x048
    unsigned __int64 unk050[0x3];              // +0x050
    ActorHandle hAttacker;                     // +0x068
    unsigned __int64 unk070[0x21];             // +0x070
    NiPointer<Actor> spCachedAttacker;         // +0x178
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker); }
};

// src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController
{
public:
    unsigned __int64 pNavMeshInfo[0xd];              // +0x000
    CombatController* pCombatController;       // +0x068
};

// src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread
{
public:
    unsigned __int64 pNavMeshInfo[0x2b];             // +0x000
    CombatBehaviorController* pController;     // +0x158
};

inline CombatController* GetCombatController()
{
    return GetCurrentThread()->pController->pCombatController;
}

inline CombatState* GetCombatState()
{
    return GetCombatController()->pCombatState;
}

// The two fields of the attacker pointer the step keeps: the smart pointer that holds a resolved
// actor alive, and the actor to use.

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pPointer;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContext<TContext>
template <class TContext>
class CombatBehaviorContext
{
public:
    void Fail() throw();   // 0x1411d1270
};

// src: PC_PDB_2019 CombatBehaviorContextCover  (gamebryo/game/ai/combat/combatbehaviorusecover.h)
__forceinline float CalcAttackOffHelper(
    const CombatCoverLocation* apCL, bool abMirrored, float afAbsFireOffset,
    Actor* apAttacker, const NiPoint3& arTargetLoc)
{
    float fCoverOffset = apCL->fCoverOffset;
    float fCoverRadius = CombatCoverActorUtilities::CalculateActorCoverRadius(*apAttacker);
    return CombatCoverUtilities::CalculateCoverAttackOffset(
        apCL->CoverEdge, apCL->CoverEdgeSegment, apCL->CoverLocation, fCoverOffset,
        static_cast<unsigned int>(!abMirrored), afAbsFireOffset, fCoverRadius, arTargetLoc);
}
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    void Update();
    bool CheckCoverLocation(const CombatCoverLocation* apCoverLocation) const throw();   // 0x1411ba740

    CombatCoverLocation* pCoverLocation_raw;                      // +0x00
    CombatSuppressiveFireBehavior* pSuppressiveFireBehavior_raw;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411b9eb0
void CombatBehaviorContextCover::Update()
{
    if (UpdateTimer.Elapsed())
    {
        if (pCoverLocation_raw != nullptr && !CheckCoverLocation(pCoverLocation_raw))
        {
            Fail();
        }
        else
        {
            CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
            Actor* pAttacker = spattacker.pObject;

            if (pCoverLocation_raw != nullptr && pAttacker->State.IsCoverStance()
                && !Actor_IsPathing(pAttacker) && !pAttacker->IsMovementAnimationDriven()
                && (pAttacker->State.IsCrouchedCoverStance()
                    || (pAttacker->State.IsHidingBehindCover() && !pAttacker->IsBlindFiring())))
            {
                NiPoint3 targetLocation;
                targetLocation.x = NiPoint3_ZERO;
                targetLocation.y = NiPoint3_ZERO_y;
                targetLocation.z = NiPoint3_ZERO_z;

                bool bTargetKnown = GetCombatState()->GetTargetLastSuspectedLocation(targetLocation);

                ActorStance stance(pAttacker->GetFullStance(), 1);

                BGSEquipIndex equipIndex = pAttacker->GetRangedWeaponEquipIndex();

                float fAttackOffset;
                if (bTargetKnown && pAttacker->State.IsCrouchedCoverStance())
                {
                    float fFireOffset =
                        pAttacker->GetFireLocationHorizontalOffset(equipIndex, stance);
                    fAttackOffset = CalcAttackOffHelper(
                        pCoverLocation_raw, stance.bMirrored, fabsf(fFireOffset),
                        pAttacker, targetLocation);
                }
                else
                {
                    fAttackOffset = pCoverLocation_raw->fAttackOffset;
                }

                const NiPoint3& rLoc = pAttacker->data.Location;
                float fCurrentOffset =
                    pCoverLocation_raw->CoverEdge.GetOffset(rLoc);
                NiPoint3 attackLocation = pCoverLocation_raw->CoverLocation
                                 + pCoverLocation_raw->CoverEdge.EdgeVector
                                       * (fAttackOffset - pCoverLocation_raw->fCoverOffset);
                float fOffsetDelta = fabsf(fAttackOffset - fCurrentOffset);
                const NiPoint3* apLoc[1] = { &rLoc };
                float fLocationDeltaX = apLoc[0]->x - attackLocation.x;
                float fLocationDeltaY = apLoc[0]->y - attackLocation.y;

                if (fOffsetDelta > fCombatCoverShuffleDistanceMin_uValue_str
                    || fLocationDeltaX * fLocationDeltaX + fLocationDeltaY * fLocationDeltaY
                           > fCombatCoverShuffleDistanceMin_uValue_str * fCombatCoverShuffleDistanceMin_uValue_str)
                {
                    bool bForward = fAttackOffset >= fCurrentOffset;
                    CombatAnimation anim(pAttacker, CombatAnimation::COVER_SHUFFLE,
                                         ActionInput::Data::Make(static_cast<unsigned int>(bForward != stance.bMirrored)));
                    bool bAnimOk;
                    if (fCurrentOffset == fAttackOffset) { if (fCurrentOffset == fOffsetDelta) bAnimOk = anim.Check(); else bAnimOk = anim.Check(); } else bAnimOk = anim.Check();
                    if (bAnimOk)
                    {
                        if (fOffsetDelta >= fCombatCoverShuffleDistanceMax_uValue_str)
                            fOffsetDelta = fCombatCoverShuffleDistanceMax_uValue_str;
                        if (!bForward)
                            fOffsetDelta = -fOffsetDelta;

                        attackLocation = pCoverLocation_raw->CoverLocation
                                         + pCoverLocation_raw->CoverEdge.EdgeVector
                                               * (fOffsetDelta + fCurrentOffset
                                                  - pCoverLocation_raw->fCoverOffset);

                        if (CombatUtilities::CheckStraightPathFast(
                                pAttacker, pAttacker->data.Location, attackLocation, FLT_MAX,
                                fCombatCoverShuffleDistanceMin_uValue_str))
                        {
                            float fShuffleOffset =
                                pCoverLocation_raw->CoverEdge.GetOffset(attackLocation);
                            attackLocation = pCoverLocation_raw->CoverLocation
                                             + pCoverLocation_raw->CoverEdge.EdgeVector
                                                   * (fShuffleOffset
                                                      - pCoverLocation_raw->fCoverOffset);

                            float fMinShuffleDist = fCombatCoverShuffleDistanceMin_uValue_str;
                            if (CombatUtilities::CalculateDistanceSquared(pAttacker, attackLocation)
                                > fMinShuffleDist * fMinShuffleDist)
                            {
                                if (anim.ExecuteTween(attackLocation))
                                {
                                    GetCombatController()->Notify(
                                        CombatMovementEvent(pAttacker, attackLocation));

                                    if (pAttacker->State.IsCrouchedCoverStance())
                                    {
                                        CombatCoverLocation* pCoverLocation =
                                            pCoverLocation_raw;
                                        pCoverLocation->AttackLocation = attackLocation;
                                        pCoverLocation->fAttackOffset = fShuffleOffset;
                                        CombatCoverActorUtilities::SetCoverAimAngles(
                                            pAttacker, pCoverLocation);
                                    }
                                }
                            }
                        }
                    }
                }
            }

        }

        UpdateTimer.Postpone(fCombatCoverUpdateTime.uValue.f);
    }
}
}   // namespace ns_CombatBehaviorContextCover_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411badf0  game/ai/combat/CombatBehaviorUseCover.cpp:476
namespace ns_CombatBehaviorContextCover_CalcCoverAdvanceChance {
// src: PC_PDB_2019 0x1411badf0
// CombatBehaviorContextCover::CalcCoverAdvanceChance
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// How likely the actor in cover is to advance on its target.  Without a cover location there is no
// chance at all.  Otherwise the formula's base chance for the attacker is scaled by how far the
// target's last suspected location is: past the detection range the advance is certain, inside it
// the distance is mapped through the optimal range settings.  A threatened or invalid attack
// location (or an attack from cover that has already failed) moves the chance towards certainty.


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;


class CombatController;
class CombatInventoryItem;

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    CombatController* pCombatController;         // +0x000
    uint64_t InventoryArray[21];                 // +0x008
    uint64_t PrimaryItemArray[3];                // +0x0b0
    uint64_t SecondaryItemArray[3];              // +0x0c8
    uint64_t pEquipSlotArray;                    // +0x0e0
    uint64_t ItemDataMap[6];                     // +0x0e8
    uint64_t DefaultEquipmentArray[3];           // +0x118
    uint64_t DesiredEquipment[6];                // +0x130
    uint64_t CurrentEquipment[6];                // +0x160
    uint64_t EquippedItemArray[3];               // +0x190
    AITimer UpdateTimer;                         // +0x1a8
    float fMaxRange;                             // +0x1b0
    float fOptimalMinRange;                      // +0x1b4
    float fOptimalMaxRange;                      // +0x1b8
    float fActorExtents;                         // +0x1bc
    float fActorCollisionExtents;                // +0x1c0
    float fEffectiveDistanceMin;                 // +0x1c4
    float fEffectiveDistanceMax;                 // +0x1c8
    float fMaximumOffensiveRange;                // +0x1cc
    float fMaximumOptimalOffensiveRange;         // +0x1d0
    float fMinimumRange;                         // +0x1d4
    float fOptimalRangeMult;                     // +0x1d8
    float fDetectionRange;                       // +0x1dc
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};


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
    unsigned int uiSize;
};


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
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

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
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
    static CombatInventory* GetCombatInventory() { return GetCombatController()->pCombatInventory; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }
};

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123ba50 (maps a value from one range onto another, clamped)
    static float Interpolate(float afValue, float afFromMin, float afFromMax, float afToMin,
                             float afToMax);
    // src: PC_PDB_2019 0x14123bb50 (moves a value towards another by a fraction)
    static float Approach(float afFrom, float afTo, float afFraction);
};

// CombatAIFormulas::CalcCoverAdvanceChance: the attacker's own base chance to advance on cover.
// The shared symbol map has no name for this address, so it keeps its placeholder.
float CombatAIFormulas_CalcCoverAdvanceChance(Actor* apActor);

// How the distance to the target's last suspected location maps onto the advance chance, and the
// bonuses for an attack location the actor cannot use.
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus;
extern SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus;

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    float CalcCoverAdvanceChance() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411badf0
float CombatBehaviorContextCover::CalcCoverAdvanceChance() const
{
    float fChance = 0.0f;

    if (spCoverLocation.m_pObject)
    {
        CombatActorPtr spattacker;
        Actor* pattacker;
        Actor* pHeldAttacker;
        {
            const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
            CombatActorRef kAttacker;
            kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
            kAttacker.hActor = kAttacker.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
            pHeldAttacker = 0;
            spattacker.spActor.m_pObject = 0;
            pattacker = kAttacker.pActor;
            if (kAttacker.hActor.iBits)
            {
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                    kAttacker.hActor, spattacker.spActor);
                pHeldAttacker = spattacker.spActor.m_pObject;
                pattacker = pHeldAttacker;
                spattacker.pActor = pattacker;
            }
            else
            {
                spattacker.pActor = pattacker;
            }
        }

        if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
            fChance = CombatAIFormulas_CalcCoverAdvanceChance(pattacker);
        else
            fChance = CombatAIFormulas_CalcCoverAdvanceChance(pattacker);

        if (fChance > 0.0f)
        {
            NiPoint3 targetLocation;
            if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(
                    targetLocation))
            {
                const CombatInventory* const pInventory =
                    CombatBehaviorAccessors::GetCombatInventory();
                const float fDistanceSquared =
                    CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation);
                const float fDetectionRange = pInventory->fDetectionRange;

                if (fDistanceSquared > fDetectionRange * fDetectionRange)
                {
                    fChance = 1.0f;
                }
                else
                {
                    const float fOptimalRange = pInventory->fOptimalMinRange;
                    const float fDistance = sqrtf(fDistanceSquared);
                    fChance *= CombatAIFormulas::Interpolate(
                        fDistance
                            / (fOptimalRange < fDetectionRange ? fOptimalRange : fDetectionRange),
                        fCombatCoverAdvanceOptimalRangeMultMin.uValue.f,
                        fCombatCoverAdvanceOptimalRangeMultMax.uValue.f,
                        fCombatCoverAdvanceOptimalRangeChanceMin.uValue.f,
                        fCombatCoverAdvanceOptimalRangeChanceMax.uValue.f);
                }
            }

            if (bAttackLocationInvalid || ucAttackFromCoverFailedCount > 0)
                fChance = CombatAIFormulas::Approach(
                    fChance, 1.0f, fCombatCoverAdvanceInvalidAttackFailedBonus.uValue.f);
            else if (bAttackLocationThreatened)
                fChance = CombatAIFormulas::Approach(
                    fChance, 1.0f, fCombatCoverAdvanceThreatenedBonus.uValue.f);
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();
    }

    return fChance;
}
}   // namespace ns_CombatBehaviorContextCover_CalcCoverAdvanceChance

// @f4 0x1411bcf40  game/ai/combat/CombatBehaviorUseCover.cpp:1002
namespace ns_CombatBehaviorFindCover_Update {
// src: PC_PDB_2019 0x1411bcf40
// CombatBehaviorFindCover::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the cover search: the path the search is running on is updated first.  While a
// search is still held and its path has stopped working, the search result is taken (dropping
// both the search and its result) and the found cover is either pathed to straight away or
// suppressed first; a search whose path failed, or that produced nothing, fails the behaviour
// thread and delays the next search on the blackboard.  With no search running, a spent path
// fails the thread, a path waiting on suppressive fire is restarted, and otherwise the cover
// location this behaviour already has is re-checked every so often: cover that no longer holds,
// or a target that has moved out of the angle the cover was chosen for, fails the action.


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

// The game time, in seconds (AITimer::fTimer; its address is not in the published symbols).
extern float AITimer_fTimer;

// One degree in radians (DEG_1).
extern const float DEG_1_CombatBehaviorUseCover;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp& operator=(float afTimeStamp)
    {
        fTimeStamp = afTimeStamp;
        return *this;
    }

    float fTimeStamp;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return AITimer_fTimer - StartTime.fTimeStamp >= fTargetTime; }

    void Reset(float afTime)
    {
        StartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    AITimeStamp StartTime;
    float fTargetTime;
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

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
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
    NiPoint3 Position;                   // +0x0d0  the reference's own location
    unsigned int unk0dc;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};


class IMovementState
{
public:
    virtual ~IMovementState();
};


// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    // The path is still working while it is searching for, or waiting on, its route: the states
    // 1, 3, 7 and 9.
    __forceinline bool IsBusy() const
    {
        return eState == 1 || eState == 3 || eState == 7 || eState == 9;
    }

    // The path has been abandoned: whoever started it is free to start another one.
    __forceinline bool IsAbandoned() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                            // +0x010
    unsigned int eState;                           // +0x014
    unsigned int eLastState;                       // +0x018
    unsigned int eSpeed;                           // +0x01c
    AITimer RetryTimer;                            // +0x020
    AITimer WaitTimer;                             // +0x028
    NiPointer<CombatPathController> spPathController;   // +0x030
    CombatFlagsT<int> Flags;                       // +0x038
};

// The states a combat path moves through.
enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_SPENT = 5,
    COMBAT_PATH_STATE_FAILED = 6,
    COMBAT_PATH_STATE_SUPPRESSED = 8
};

class CombatCoverEdge;
class CombatCoverEdgeSegment;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    // The location suppressive fire is called down on, and the one the actor is sent to: an actor
    // that takes its cover sitting or sleeping (stances 2 to 5) stays at its attack location.
    __forceinline const NiPoint3& QThreatenedLocation() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }

    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatCoverSearch  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearch : public CombatObject
{
};

// src: PC_PDB_2019 CombatCoverSearchResult  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchResult : public CombatObject
{
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);   // 0x14100b600

    NiPointer<CombatCoverSearch> spCoverSearch;        // +0x010
    NiPointer<CombatCoverLocation> spCoverLocation;    // +0x018
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combatobject.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;             // 0x1409b4fc0

    NiPoint3 ThreatLocation;             // +0x010
    ActorHandle hSuppressor;             // +0x01c
    ActorHandle hRequester;              // +0x020
    AITimer WaitTimer;                   // +0x024
    int eType;                           // +0x02c
    CombatFlagsT<int> Flags;             // +0x030
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
template <class T>
class CombatBlackboardKey
{
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);    // 0x1409bb070
};

// The delay the cover search is held off for after it has failed.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatInventory;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type ControllerData;      // +0x000
    CombatInventory* pCombatInventory;                       // +0x050
    CombatBlackboard* pBlackboard;                           // +0x058
    CombatBehaviorController* pBehaviorController;           // +0x060
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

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

class CombatBehaviorTreeNode;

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

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker() { return GetCombatController()->spCachedAttacker.m_pObject; }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker, Actor*& arpHeld)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arpHeld = 0;
        arAttacker.spActor.m_pObject = 0;
        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpHeld = arAttacker.spActor.m_pObject;
            pAttacker = arpHeld;
            arAttacker.pActor = pAttacker;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        return pAttacker;
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget, Actor*& arpHeld)
    {
        arTarget.spActor.m_pObject = 0;
        arpHeld = 0;
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpHeld = arTarget.spActor.m_pObject;
            pTarget = arpHeld;
            arTarget.pActor = pTarget;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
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

class CombatSuppressiveFireRequest;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CheckCoverLocation(const CombatCoverLocation* apLocation) const;   // 0x1411ba740
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;               // 0x1411d2130

    __forceinline TContext& QContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,
                                          const TESObjectREFR* apSecond);     // 0x1410b6a90
    static float CalculateMovementAngle(const NiPoint3& arFrom, const NiPoint3& arTo,
                                        const NiPoint3& arTarget);            // 0x1410b8640
};

// How long the cover location this behaviour found is kept before it is checked again, and how
// long a failed search is held off for.
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax;

// The distance and the angle the target has to stay within for the cover to still hold.
extern SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance;
extern SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle;

// The cover was chosen for a target in one direction: it stops holding once the target has moved
// further around than the angle the setting allows.
__forceinline bool CheckTargetAngle(const NiPoint3& arAttackerLocation, const NiPoint3& arLocation,
                                    const NiPoint3& arTargetLocation)
{
    const float fMaxAngle = fCombatCoverCheckTargetAngle.uValue.f;
    return CombatUtilities::CalculateMovementAngle(arAttackerLocation, arLocation,
                                                   arTargetLocation) < fMaxAngle * DEG_1_CombatBehaviorUseCover;
}

// src: PC_PDB_2019 CombatBehaviorFindCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatCoverSearch> spCoverSearch;                         // +0x08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;             // +0x10
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x18
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x20
    AITimer CheckCoverLocationTimer;                                    // +0x28
    float fSearchRadius;                                                // +0x30

protected:
    void StartPath();                                                   // 0x1411bd800
};

// src: PC_PDB_2019 0x1411bcf40
void CombatBehaviorFindCover::Update()
{
    float fCheckTime;

    spPath->Update();

    if (spCoverSearch.m_pObject && (spPath->eLastState == 1 || spPath->eLastState == 7) &&
        !spPath->IsBusy())
    {
        CombatBehaviorContextCover& rContext = QContext();
        if (spPath->eState == COMBAT_PATH_STATE_FAILED ||
            !spCoverSearchResult->GetResult(spCoverLocation))
        {
            if (!rContext.spCoverLocation.m_pObject)
            {
                CombatBehaviorController* const pController =
                    CombatBehaviorThread::GetCurrentThread()->pController;
                AITimer kDelayTimer;
                kDelayTimer.Reset(fCombatCoverSearchFailedDelayMax.uValue.f);
                pController->pCombatController->pBlackboard->Set(CoverSearchFailedTimerKey, kDelayTimer);
            }

            CombatBehaviorAccessors::Fail();
            return;
        }

        spCoverSearch = 0;
        spCoverSearchResult = 0;
        if (spPath->IsAbandoned() ||
            !rContext.RequestSuppressiveFire(spCoverLocation->QThreatenedLocation(),
                                             spSuppressiveFireBehavior) ||
            (spSuppressiveFireBehavior->Flags.Flags & 1) != 0)
            StartPath();

        fCheckTime = fCombatCoverCheckCoverLocationInitialTime.uValue.f;
    }
    else
    {
        const unsigned int eState = spPath->eState;
        if (eState == COMBAT_PATH_STATE_SPENT || eState == COMBAT_PATH_STATE_FAILED)
        {
            CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
            pThread->SetFailed(eState == COMBAT_PATH_STATE_FAILED);
            pThread->Ascend();
            return;
        }

        if (eState == COMBAT_PATH_STATE_SUPPRESSED)
        {
            if (spCoverLocation.m_pObject &&
                (!spSuppressiveFireBehavior.m_pObject || spSuppressiveFireBehavior->CheckReady()))
                StartPath();
            return;
        }

        if (!CheckCoverLocationTimer.IsRunning())
            return;
        if (!CheckCoverLocationTimer.Elapsed() && !CheckTargetChanged())
            return;

        if (!GetContext()->CheckCoverLocation(spCoverLocation.m_pObject))
        {
            CombatBehaviorAccessors::Fail();
        }
        else
        {
        CombatActorPtr spattacker;
        CombatActorPtr sptarget;
        Actor* pHeldAttacker;
        Actor* pHeldTarget;
        Actor* const pattacker = CombatBehaviorAccessors::GetAttacker(spattacker, pHeldAttacker);
        Actor* const ptarget = CombatBehaviorAccessors::GetTarget(sptarget, pHeldTarget);

        const float fDistance = fCombatCoverCheckTargetDistance.uValue.f;
        if (CombatUtilities::CalculateDistanceSquared(pattacker, ptarget) <
            fDistance * fDistance)
        {
            const NiPoint3& rLocation = spCoverLocation->QThreatenedLocation();
            if (CheckTargetAngle(pattacker->Position, rLocation, ptarget->Position))
                CombatBehaviorAccessors::Fail();
        }

            if (pHeldTarget)
            {
                pHeldTarget->DecRefCount();
                pHeldAttacker = spattacker.spActor.m_pObject;
            }
            if (pHeldAttacker)
                pHeldAttacker->DecRefCount();
        }

        fCheckTime = fCombatCoverCheckCoverLocationUpdateTime.uValue.f;
    }

    CheckCoverLocationTimer.Reset(fCheckTime);
}
}   // namespace ns_CombatBehaviorFindCover_Update

// @f4 0x1411c0d30  game/ai/combat/CombatBehaviorUseCover.cpp:1843
namespace ns_CombatBehaviorAttackFromCover_Update {
// src: PC_PDB_2019 0x1411c0d30
// CombatBehaviorAttackFromCover::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the attack-from-cover behaviour.  While a path to the attack location is running, the
// path is updated: a failed path fails the thread, and a path still being built or followed is kept
// while the last attack is older than the behaviour has been waiting; otherwise the path is dropped.
// With no path running and an attack timer armed, the behaviour watches the attacker: once the
// attack time is up the timer is pushed out by the update time and the behaviour ends when the
// attacker has nothing left to shoot at - no attack for longer than the wait time, or a target that
// is far away and has stopped shooting back without aiming at the attacker from inside its range.
// Before the attack time is up only a gun state that cannot fire, or taking cover, ends it.  With no
// timer armed the behaviour ends when the wait timer is up, and arms the attack timer once the last
// attack is no older than the wait.



// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline void DecRefCount()
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
            DeleteThis();
    }

    // Release this object and take the actor another holder still has: the holder is read again
    // because the object may have been deleted while it was held.
    template <class T, class S>
    __forceinline void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
        {
            arpOut = arSource.spActor.m_pObject;
        }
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
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            T* const pOldObject = m_pObject;
            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.  The bound an unarmed
// timer's target time sits at is the same -FLT_MAX the timer's constructor writes.
extern float AITimer_fTimer;
extern const float real_ff7fffff;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() { }
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) { }

    float ElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};

class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > real_ff7fffff; }
    float ElapsedTime() const { return AITimer_fTimer - fStartTime; }
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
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
    NiPoint3 Position;                   // +0x0d0
    unsigned int unk0dc;
    uint64_t data_pObjectReference;
    uint64_t unk0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};



// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    enum GUN_STATE
    {
        GUN_STATE_FIRING = 4
    };

    bool IsHidingBehindCover() const;        // 0x1408986d0

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// The equip index an attack from cover is started with.  Its address is not in the shared symbol
// map, so it keeps its placeholder name.
extern const BGSEquipIndex BGSEquipIndex_INVALID;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afConeAngle) const;    // 0x140dab700
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                     // 0x140e00b50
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut) throw();

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};


// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    ActorHandle hActor;                                 // +0x10
    unsigned int eState;                                // +0x14
    unsigned int eLastState;                            // +0x18
    unsigned int eSpeed;                                // +0x1c
    AITimer RetryTimer;                                 // +0x20
    AITimer WaitTimer;                                  // +0x28
    NiPointer<CombatPathController> spPathController;   // +0x30
    CombatFlagsT<int> Flags;                            // +0x38
};

// The states a combat path moves through: a path that is no longer searching or moving is spent,
// and a failed one fails the action that created it.
enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_FAILED = 6
};


// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    AITimeStamp GetLastAttackTime() const { return fLastAttackTimeStamp; }
    AITimeStamp GetLastAttackedTime() const { return fLastAttackedTimeStamp; }

    uint64_t UnreachableTargetArray[3];          // +0x00
    uint64_t pCombatController;
    bool bTargetDetected;                        // +0x20
    bool bTargetLost;                            // +0x21
    bool bTargetKnown;                           // +0x22
    bool bTargetSuspected;                       // +0x23
    bool bTargetInvestigated;                    // +0x24
    bool bTargetConfirmed;                       // +0x25
    bool bTargetLOS;                             // +0x26
    bool bTarget360LOS;                          // +0x27
    bool bTargetObstructed;                      // +0x28
    int eTargetLOSLocation;                      // +0x2c
    NiPoint3 TargetLastSeenLocation;             // +0x30
    NiPoint3 TargetLastVisibleLocation;          // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp;        // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp;    // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;  // +0x50
    float fTargetVisibility;                     // +0x54
    AITimeStamp fLastAttackTimeStamp;            // +0x58
    AITimeStamp fLastAttackedTimeStamp;          // +0x5c
    AITimeStamp fLastDamagedTimeStamp;           // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp;     // +0x64
    AITimeStamp fPathStartedTimeStamp;           // +0x68
    bool bInitializing;                          // +0x6c
    bool bFleeing;                               // +0x6d
    unsigned char cStartingConfidence;           // +0x6e
    unsigned char cCurrentConfidence;            // +0x6f
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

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
    uint64_t pCombatGroup;
    CombatState* pCombatState;                       // +0x048
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078;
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
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};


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
        return bLocal ? (const_cast<char*>(aLocal)) : pHeap;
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

// The holder of an actor a behaviour step only hands on: the smart pointer that keeps a resolved
// actor alive, and the pointer that is written for the length of the step and never read back.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

struct CombatActorPtrHeldD
{
    ~CombatActorPtrHeldD()
    {
        Actor* p = spActor.m_pObject;
        if (p)
            p->DecRefCount();
    }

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

    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }

    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }

    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        arpResolved = arAttacker.spActor.m_pObject;
        return arAttacker.pActor;
    }

    __forceinline static Actor* GetTarget(CombatActorPtrHeld& arTarget, Actor*& arpResolved)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            pTarget = arpResolved;
            arTarget.pActor = arpResolved;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The resolve of the attacker the attack timer is armed for: the holder is released by the
    // step's own tail, so this one does not publish it.
    __forceinline static Actor* GetAttackerForAttackTime(CombatActorPtrHeld& arAttacker,
                                                         Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }

    static void Ascend() { CombatBehaviorThread::GetCurrentThread()->Ascend(); }
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA,
                                          const TESObjectREFR* apRefB);                // 0x1410b6a90
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget,
                               float afRangeModifier);                                 // 0x1410b8420
};

class CombatAIFormulas
{
public:
    static float CalcCoverAttackTime(Actor* apAttacker) throw();                               // 0x14123cd80
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    enum TYPE
    {
        TYPE_NONE = 0
    };

    // The request is being served while it is held by its suppressor, and by its requester too
    // when that is somebody else.
    bool IsServed() const
    {
        return hSuppressor.iBits != 0 &&
               m_uiRefCount >= 1u + (hSuppressor.iBits != hRequester.iBits);
    }

    NiPoint3 ThreatLocation;        // +0x10
    ActorHandle hSuppressor;        // +0x1c
    ActorHandle hRequester;         // +0x20
    AITimer WaitTimer;              // +0x24
    TYPE eType;                     // +0x2c
    CombatFlagsT<int> Flags;        // +0x30
};


// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};


// The angle a target must have the attacker inside of to count as aiming at it.
// src: PC_PDB_2019 0x145ada214 (DEG_30_CombatBehaviorUseCover)
extern const float DEG_30_CombatBehaviorUseCover;

// How long a path is kept once an attack is due, how long the behaviour waits for an attack, how
// often the attack is reconsidered, and the distance and the quiet time a target must be past
// before the attack from cover is given up.
extern SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void Update();

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c0d30
void CombatBehaviorAttackFromCover::Update()
{
    if (spPath.m_pObject)
    {
        spPath->Update();

        if (spPath->eState == COMBAT_PATH_STATE_FAILED)
        {
            CombatBehaviorAccessors::Fail();
            return;
        }

        const CombatPath* __restrict pPath = spPath.m_pObject;
        if (pPath->eState - 1 <= 3 &&
            CombatBehaviorAccessors::GetCombatState()->GetLastAttackTime().ElapsedTime() >=
                WaitTimer.ElapsedTime() + fCombatCoverAttackCheckAttackTime.uValue.f)
            return;

        spPath = 0;
        return;
    }

    if (AttackTimer.IsRunning())
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        Actor* const pattacker = CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker);

        if (AttackTimer.Elapsed())
        {
            AttackTimer.fTargetTime = fCombatCoverAttackUpdateTime.uValue.f + AITimer_fTimer -
                                      AttackTimer.fStartTime;

            const CombatSuppressiveFireBehavior* const pBehavior =
                GetContext()->spSuppressiveFireBehavior.m_pObject;

            if ((!pBehavior || !pBehavior->IsServed()) &&
                !pattacker->IsStartingAttack(BGSEquipIndex_INVALID))
            {
                CombatController* const pCombatController =
                    CombatBehaviorAccessors::GetCombatController();

                if (pCombatController->pCombatState->GetLastAttackTime().ElapsedTime() >=
                    fCombatCoverAttackMaxWaitTime.uValue.f)
                {
                    CombatBehaviorAccessors::Ascend();
                }
                else
                {
                    CombatActorPtrHeld sptarget;
                    Actor* pResolvedTarget = 0;
                    Actor* const ptarget =
                        CombatBehaviorAccessors::GetTarget(sptarget, pResolvedTarget);

                    const float fMinDistance = fCombatCoverAttackStopTargetMinDistance.uValue.f;

                    if (CombatUtilities::CalculateDistanceSquared(pattacker, ptarget) >
                        fMinDistance * fMinDistance)
                    {
                        if (!(pCombatController->pCombatState->GetLastAttackedTime().ElapsedTime() >=
                              fCombatCoverAttackStopAttackedTime.uValue.f) ||
                            (ptarget->IsPointInAimCone(pattacker->Position, DEG_30_CombatBehaviorUseCover) &&
                             CombatUtilities::IsInAttackRange(ptarget, pattacker, 0.0f)))
                        {
                            CombatBehaviorAccessors::Ascend();
                        }
                    }

                    if (pResolvedTarget)
                        pResolvedTarget->DecRefCountThen(pResolvedAttacker, spattacker);
                }
            }
        }
        else if (pattacker->nGunState == ActorState::GUN_STATE_FIRING ||
                 pattacker->IsHidingBehindCover())
        {
            if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                CombatBehaviorAccessors::Ascend();
            else
                CombatBehaviorAccessors::Ascend();
        }

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();

        return;
    }

    if (WaitTimer.Elapsed())
    {
        CombatBehaviorAccessors::Ascend();
        return;
    }

    if (!(CombatBehaviorAccessors::GetCombatState()->GetLastAttackTime().ElapsedTime() >
          WaitTimer.ElapsedTime()))
    {
        const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
        const CombatActorRef kRef(CombatBehaviorAccessors::GetCachedAttacker(), hController);
        CombatActorPtrHeldD spattacker;
        spattacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
            spattacker.pActor = spattacker.spActor.m_pObject;
        }
        else
        {
            spattacker.pActor = kRef.pActor;
        }

        AttackTimer.Reset(CombatAIFormulas::CalcCoverAttackTime(spattacker.pActor));
    }
}
}   // namespace ns_CombatBehaviorAttackFromCover_Update

// @f4 0x1411c13b0  game/ai/combat/CombatBehaviorUseCover.cpp:1935
namespace ns_CombatBehaviorAttackFromCover_ProcessEvent_CombatActorHitEvent {
// src: PC_PDB_2019 0x1411c13b0
// CombatBehaviorAttackFromCover::ProcessEvent
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// The attacker was hit while attacking from cover.  Only an actor that is actually firing or
// reloading reacts: once its attack has run, or it has already waited out most of its attack wait
// time, it may decide to stop attacking.  If it does, it either blind fires once more (and pushes
// the attack out by a random time) or lets whichever timer is still running expire now.




// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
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



// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder name
// the pack resolves by address: the resolve only reads the handle it is given and writes the smart
// pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, and the target time that means "not
// running" (-FLT_MAX), are static members of AITimer; their addresses are not in the shared symbol
// map, so they keep their placeholder names.
extern const float AITimer_fTimer;
extern const float real_ff7fffff;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        const float fCurrentTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
        fStartTime = fCurrentTime;
    }

    void Expire() { fTargetTime = -1.0f; }

    float fStartTime;
    float fTargetTime;
};


class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};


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


// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    T iFlags;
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

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(unsigned int auiData) { uiData = auiData; }

        union
        {
            float fData;
            int iData;
            volatile unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_BlindFire = 0x16
    };

    // src: PC_PDB_2019 0x140ffa0d0
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData);
};

// src: PC_PDB_2019 CombatAIFormulas  (game/ai/combat/combataiformulas.h)
class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123ba30
    static float Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax);

    // src: PC_PDB_2019 0x14123cdf0
    static float CalcCoverAttackStopChance(Actor* apAttacker);
};

// src: PC_PDB_2019 BSRandom  (bscore/bsrandom.h)
namespace BSRandom
{
    float Float(float afMin, float afMax);      // 0x141b12e50
    float Float0To1();                          // 0x141b12ec0
}

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CanBlindFire() const;                                         // 0x1411bb680

    NiPointer<CombatCoverLocation> spCoverLocation;                    // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                               // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                        // +0x20
    bool bAttackLocationThreatened;                                    // +0x21
    bool bAttackLocationInvalid;                                       // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatPath;


// How far into its wait the actor must be before it reconsiders attacking, the chance band for one
// more blind fire, and the time band the attack is pushed out by.
extern SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void ProcessEvent(const CombatActorHitEvent&);

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c13b0
void CombatBehaviorAttackFromCover::ProcessEvent(const CombatActorHitEvent&)
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatActorPtr spattacker;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    Actor* pHeldAttacker = 0;
    Actor* pAttacker = kRef.pActor;
    spattacker.spActor.m_pObject = 0;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pHeldAttacker = spattacker.spActor.m_pObject;
        pAttacker = pHeldAttacker;
        spattacker.pActor = pAttacker;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    // Only an actor that is firing or reloading reacts to being hit.
    if (pAttacker->nGunState == 6 || pAttacker->nGunState == 8)
    {
        const float fNotRunning = real_ff7fffff;
        if (AttackTimer.fTargetTime > fNotRunning
            || (WaitTimer.fTargetTime > fNotRunning
                    ? (AITimer_fTimer - WaitTimer.fStartTime) / WaitTimer.fTargetTime
                    : 0.0f)
                > fCombatCoverAttackStopWaitTimePercent.uValue.f)
        {
            const float fStopChance = CombatAIFormulas::CalcCoverAttackStopChance(pAttacker);
            if (BSRandom::Float0To1() <= fStopChance)
            {
                const float fBlindFireChance = CombatAIFormulas::Interpolate(
                    AttackTimer.fTargetTime > fNotRunning
                        ? (AITimer_fTimer - AttackTimer.fStartTime) / AttackTimer.fTargetTime
                        : 0.0f,
                    fCombatCoverAttackStopBlindFireChanceMax.uValue.f,
                    fCombatCoverAttackStopBlindFireChanceMin.uValue.f);
                if (BSRandom::Float0To1() <= fBlindFireChance && GetContext()->CanBlindFire())
                {
                    if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                        CombatAnimation::Execute(pAttacker, CombatAnimation::ANIM_BlindFire,
                                                 ActionInput::Data(0));
                    else
                        CombatAnimation::Execute(pAttacker, CombatAnimation::ANIM_BlindFire,
                                                 ActionInput::Data(0));
                    AttackTimer.fTargetTime =
                        BSRandom::Float(fCombatCoverAttackStopBlindFireTimeMin.uValue.f,
                                        fCombatCoverAttackStopBlindFireTimeMax.uValue.f)
                        + AITimer_fTimer - AttackTimer.fStartTime;
                }
                else if (AttackTimer.fTargetTime > fNotRunning)
                {
                    AttackTimer.Expire();
                }
                else
                {
                    WaitTimer.Expire();
                }
            }
        }
    }

    if (!pHeldAttacker)
        return;

    pHeldAttacker->DecRefCount();
}
}   // namespace ns_CombatBehaviorAttackFromCover_ProcessEvent_CombatActorHitEvent

// @f4 0x1411c1d00  game/ai/combat/CombatBehaviorUseCover.cpp:2104
namespace ns_CombatBehaviorWaitBehindCover_Update {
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
  char referenceAndActorState[0x104];
  unsigned movementFlags;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);

struct CombatState {
  char targetInformation[0x48];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp GetLastSeen() const { return fTargetLastSeenTimeStamp; }
};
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
extern const float fCombatCoverWaitCheckLOSTime_uValue_str, fCombatCoverWaitRetryTime_uValue_str;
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
class CombatAimController;
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float interval) {
    fStartTime = AITimer_fTimer;
    fTargetTime = interval;
  }
};
struct CombatBehaviorContextCover;
template <class Context> struct CombatBehaviorContextAction {};
class CombatSuppressiveFireRequest;
class CombatBehaviorWaitBehindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,
                                     CombatSuppressiveFireRequest> {
public:
  NiPointer<CombatAimController> spAimController;
  NiPointer<CombatPath> spPath;
  AITimer WaitTimer;
  void Update();
};

// src: PC_PDB_2019 0x1411c1d00
void CombatBehaviorWaitBehindCover::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      CombatBehaviorThread_SetFailed(thread, true);
      CombatBehaviorThread_Ascend(thread);
    } else if (!spPath.ptr->Running()) {
      spPath.Reset();
      WaitTimer.Start(WaitTimer.fTargetTime);
    }
  } else {
    float elapsed = AITimer_fTimer - WaitTimer.fStartTime;
    if (elapsed >= WaitTimer.fTargetTime ||
        (elapsed >= fCombatCoverWaitCheckLOSTime_uValue_str &&
         AITimer_fTimer -
                 CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState
                     ->GetLastSeen()
                     .fTimeStamp <
             elapsed - fCombatCoverWaitCheckLOSTime_uValue_str)) {
      CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      ActorRef spattacker(
          ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
      Actor *retained = spattacker.held;
      if ((spattacker.actor->movementFlags & 0x3c000) == 0x10000)
        WaitTimer.fTargetTime =
            fCombatCoverWaitRetryTime_uValue_str + AITimer_fTimer - WaitTimer.fStartTime;
      else
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
      if (retained)
        retained->handle.release();
    }
  }
}
static_assert(offsetof(CombatBehaviorWaitBehindCover, spPath) == 16,
              "path layout");
}   // namespace ns_CombatBehaviorWaitBehindCover_Update

// @f4 0x1411c5310  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_CombatBehaviorContextCover {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c5310
template<> template<>
CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan >::operator bool() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Operand1.Function)() < Operand2;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_CombatBehaviorContextCover

// @f4 0x1411c5370  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_OpLessThan {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCover {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1411c5370
template<> template<>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan > >::operator bool() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Expression.Operand1.Function)() < Expression.Operand2;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_OpLessThan

// @f4 0x1411c62a0  game/ai/combat/CombatBehaviorExpression.h:24
namespace ns_OpLessThan_Apply_bool {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpLessThan {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x1411c62a0
template<>
bool OpLessThan::Apply<bool, CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float >(const CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>& arValue1, const float& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*arValue1.Function)() < arValue2;
}
}   // namespace ns_OpLessThan_Apply_bool

// @f4 0x1411ce4a0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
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
class CombatNavmeshSearchNode {
public:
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
template<class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
  float tunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const {
    if (edge.surface.triangle == 0xffff)
      return tunnelCost;
    return Base::price(parent, location, edge, length);
  }
};
class CombatPathingGoalPolicyFindFlankCover {
public:
  char state[24];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyFindFlankCover &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyFindFlankCover::heuristic(const CombatNavmeshSearchNode &location) const {
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1411ce4a0
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.location.depth;
  float lengthSoFar = arNode.location.distance;
  Coverage covered = classify(*this->settings, arNode.location.position);
  CombatNavmeshSearchNode location(arNode.location);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float scale = arNode.location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  float cost = this->heuristic(location) * scale;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode.parent ? arNode.parent : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(parent->location.position));
    float segment =
        this->price(parent->location, location, segmentKey, length);
    if (segment < real_7f7fffff) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->parent = parent;
      node->entry = arNode.entry;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411ce740  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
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
class CombatNavmeshSearchNode {
public:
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
template<class Node, class Edge> class AStarNode {
public:
  float cost, heuristic;
  Node location;
  Edge entry;
  unsigned __int64 key;
  AStarNode *parent;
  AStarNode **previous;
  AStarNode *next;
  AStarNode(const CombatNavmeshSearchNode &value)
      : cost(0), heuristic(0), location(value), key(0), parent(0), previous(0),
        next(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};

class CombatPathingGoalPolicyFindFlankCover {
public:
  char state[24];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyFindFlankCover &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyFindFlankCover::heuristic(const CombatNavmeshSearchNode &location) const {
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1411ce740
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.location.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.location.depth;
  float lengthSoFar = arNode.location.distance;
  Coverage covered = classify(*this->settings, arNode.location.position);
  CombatNavmeshSearchNode location(arNode.location);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float scale = arNode.location.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  float cost = this->heuristic(location) * scale;
  if (cost < real_7f7fffff) {
    SearchNode *parent = arNode.parent ? arNode.parent : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(parent->location.position));
    float segment =
        this->price(parent->location, location, segmentKey, length);
    if (segment < real_7f7fffff) {
      location.distance = parent->location.distance + length;
      ++location.depth;
      float accumulated = parent->cost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->cost = accumulated + segment;
      node->heuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->parent = parent;
      node->entry = arNode.entry;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411ce9c0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};


template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usEdge == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[0x18];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {};

// src: PC_PDB_2019 0x1411ce9c0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& rParent = apParentNode->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParentNode;
        pNew->kEdge = arLink;
    }
    return pNew;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411ceb00  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavmesh;
    uint16_t usEdge;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t uiFlags;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavmesh = o.pNavmesh;
        usEdge = o.usEdge;
        uiFlags = o.uiFlags;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 kPoint;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t unk04;
    NodeT kNode;
    uint64_t unk28;
    EdgeT kEdge;
    uint64_t unk48;
    AStarNode* pParent;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[0x18];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {};

// src: PC_PDB_2019 0x1411ceb00
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& rParent = apParentNode->kNode;
    NiPoint3 diff = rParent.kPoint - arNode.kPoint;
    float fCost = kSearchPolicy.CalculateCost(rParent, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uiKey = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pNew =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uiKey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pNew) {
        pNew->pParent = apParentNode;
        pNew->kEdge = arLink;
    }
    return pNew;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411cf900  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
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
// A full page holds 84 ordered key and node pairs and 85 children.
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
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];
  float fallback;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fallback
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchFindFlankCover {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[3];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(TunnelSearchFindFlankCover::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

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
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(TunnelSearchFindFlankCover *search,
                          SearchNode *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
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
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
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
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411cfc90  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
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
// A full page holds 84 ordered key and node pairs and 85 children.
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
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {
  void *context[3];

};
struct Frontier {
  char pool[0x40];
  SearchIndex index;
};
struct TunnelSearchFindFlankCover {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *limits;
  char settings[0x58];
  struct GoalPolicy {
    void *context[3];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(TunnelSearchFindFlankCover::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(SearchIndex *, const PathKey &, SearchNode *const &);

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
// src: RTTI on the calling combat tunnel search specialization.
SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(TunnelSearchFindFlankCover *search,
                          SearchNode *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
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
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->location, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->cost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) SearchNode : 0;
            node->key = key;
            node->cost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->location = arNode;
            node->location.distance = distance;
            node->heuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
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
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d02f0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_OpLessThan {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    E Condition;
    bool bFailOnFalse;
    virtual void Enter(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411d02f0
template<>
void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan > > >::Enter(CombatBehaviorThread* apThread) const {
    if ((CurrentBehaviorContext<CombatBehaviorContextCover>()->*Condition.Expression.Operand1.Function)() < Condition.Expression.Operand2) {
        apThread->Descend(0);
    } else {
        if (bFailOnFalse)
            apThread->eStatus = 1;
        apThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_OpLessThan

// @f4 0x1411d0f40  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Exit {
extern "C" const float real_ff7fffff;

// src: PDB 1.10.155 (ThreadCombatState, combat blackboard timer table)
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union CombatTimerStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

struct CombatTimerArray
{
    unsigned char* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    CombatTimerStorage storage;
};

struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
};


struct CombatBehaviorThread
{
    CombatBehaviorStack stack;
    char pad10[0x110];
    unsigned uiStackPosition;
};

extern "C" __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

extern "C" void CombatBehaviorContextCover_SetAttackFromCoverResult(__int64 context, char result);     // CombatBehaviorContextCover::SetAttackFromCoverResult
extern "C" void CombatBehaviorAttackFromCover_dtor(void* object);                     // CombatBehaviorAttackFromCover::~CombatBehaviorAttackFromCover

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Exit  // src: PDB 1.10.155
void __fastcall CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Exit(void* self, CombatBehaviorThread* apThread)
{
    unsigned char* argument = apThread->stack.pBuffer + apThread->uiStackPosition;
    ThreadCombatState* state = CombatBehaviorController_pCurrentThread;

    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned index = (unsigned)timerIndex;
    CombatBehaviorContextCover_SetAttackFromCoverResult((__int64)(timers->base + entries[index].offset),
                  ((float*)argument)[4] > real_ff7fffff);

    CombatBehaviorAttackFromCover_dtor(apThread->stack.pBuffer + (apThread->stack.uiSize - 32));
    apThread->stack.uiSize -= 32;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Exit

// @f4 0x1411d0fd0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Exit {

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack Stack;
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
    CombatBehaviorStack Stack;
    unsigned char executionState[0x110];
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    ObjectPtr GetCurrent() const { return ContextPtr; }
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

class CombatBehaviorAttackFromCover;
extern void CombatBehaviorContextCover_SetAttackFromCoverResult(CombatBehaviorContextCover*, bool);
extern void CombatBehaviorAttackFromCover_dtor(CombatBehaviorAttackFromCover*);
class CombatPath;
class CombatBehaviorAttackFromCover {
public:
    unsigned eventSinks;
    AITimer WaitTimer;
    AITimer AttackTimer;
    CombatPath* spPath;
    ~CombatBehaviorAttackFromCover() { CombatBehaviorAttackFromCover_dtor(this); }
};
class CombatBehaviorBlindFireFromCover : public CombatBehaviorAttackFromCover {};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

extern const float real_ff7fffff;

template <>
// src: PC_PDB_2019 0x1411d0fd0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Exit(CombatBehaviorThread* apThread) const {
    CombatBehaviorBlindFireFromCover* behavior = reinterpret_cast<CombatBehaviorBlindFireFromCover*>(
        apThread->Stack.pBuffer + apThread->uiStackPosition);
    ObjectPtr current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.pThread;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextCover_SetAttackFromCoverResult(reinterpret_cast<CombatBehaviorContextCover*>(frames->Stack.pBuffer + entries[current.uiStackIndex].stackOffset),
                  behavior->AttackTimer.fTargetTime > real_ff7fffff);
    CombatBehaviorBlindFireFromCover* last = reinterpret_cast<CombatBehaviorBlindFireFromCover*>(
        apThread->Stack.pBuffer + (apThread->Stack.uiSize - static_cast<unsigned>(sizeof(*behavior))));
    last->~CombatBehaviorBlindFireFromCover();
    apThread->Stack.uiSize -= sizeof(*behavior);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Exit

// @f4 0x1411d22b0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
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
extern int BSTArray_ForEach_lambda_0d7a2012(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_0d7a2012(this, visitor) == 1;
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
class CombatCoverSearch;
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
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411d22b0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindFlankCover,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(progress->flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411d28a0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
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
extern int BSTArray_ForEach_lambda_0d7a2012(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_0d7a2012(this, visitor) == 1;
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
class CombatCoverSearch;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411d28a0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover,
                          CombatPathingSearchPolicyStandard>::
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  progress->flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d3cc0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x1411d3cc0
extern "C" float fCombatSearchLocationLOSGoalHeuristic_uValue_str;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};



struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {}
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};


class BSPathingCell;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingCell* pUpdatingPath;
};


class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};


class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};





class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = 3.402823466e+38f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const {
        if (arNode.ucGoalIndex != 1 && !CheckAngle(arNode.Location)) {
            return RESULT_NONE;
        }
        return CombatPathingGoalPolicyFindCover::IsGoal(arNode);
    }
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? fCombatSearchLocationLOSGoalHeuristic_uValue_str
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};





struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};


class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindFlankCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindFlankCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411d3d90  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1411d3d90
extern "C" float fCombatSearchLocationLOSGoalHeuristic_uValue_str;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};



struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {}
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};


class BSPathingCell;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingCell* pUpdatingPath;
};


class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};


class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};





class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = 3.402823466e+38f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const {
        if (arNode.ucGoalIndex != 1 && !CheckAngle(arNode.Location)) {
            return RESULT_NONE;
        }
        return CombatPathingGoalPolicyFindCover::IsGoal(arNode);
    }
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t aGoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? fCombatSearchLocationLOSGoalHeuristic_uValue_str
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};





struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};


class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
    __forceinline RESULT IsGoal(const CombatNavmeshSearchNode& arNode) {
        RESULT res = RESULT_NONE;
        if (spTargetLocationSearch.m_pObject) {
            if (spTargetLocationSearch.m_pObject->eState != 3) {
                return RESULT_NONE;
            }
            res = RESULT_GOAL;
        } else {
            res = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? RESULT_GOAL : RESULT_NONE;
        }
        if (res == RESULT_GOAL) {
            spSearchData.m_pObject->uiGoalIndex = static_cast<uint32_t>(pSearch->pLastSearchedNode->iKey) & 0xFU;
        }
        return res;
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyFindFlankCover::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* pLast = pLastSearchedNode;
        if (CombatPathingGoalPolicyFindFlankCover::RetryGoal(pLast->NodeData, pLast->fHeuristic)) {
            SearchQueue.AddNode(pLast);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d6300  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFindFlankCover {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover(void* self);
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
    uint8_t pad1c0[0x44];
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
    int ret = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover(this);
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

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6c20  game/ai/combat/CombatBehaviorUseCover.cpp:1590
namespace ns_CombatChangePositionPathController_Update {
// src: PC_PDB_2019 0x1411d6c20

extern uint8_t IMovementQueryPathFollowing_TypeString;
extern float DEG_90_CombatBehaviorUseCover;
extern float fCombatCoverChangePositionTurnSpeed_uValue_str;
extern float DEG_1_CombatBehaviorUseCover;
extern float appTimer_fDelta;
extern float xmm_80000000800000008000000080000000;

struct Actor;


struct IMovementQueryPathFollowing
{
    virtual void unk00() = 0;
    virtual void QLastGoalReached() = 0;
    virtual void QLastPathInterrupted() = 0;
    virtual void QCurrentPathParameter() = 0;
    virtual void IsPathing() = 0;
    virtual void IsMoving() = 0;
    virtual void GetCurrentRequest() = 0;
    virtual void GetCurrentPath() = 0;
    virtual void GetCurrentGoalAndRadius() = 0;
    virtual void GetDistanceToCurrentGoal() = 0;
    virtual void HasCurrentGoalAngle() = 0;
    virtual void CalculateAnticipatedLocation() = 0;
    virtual void CalculateAnticipatedLocationAndDirection() = 0;
    virtual void CalculateMaximumSpeedToFollowPath() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void FindClosestPointOnPath() = 0;
    virtual void GetDistanceToParameter() = 0;
    virtual void GetDistanceToStoppingPoint() = 0;
    virtual void GetStoppingPoint() = 0;
    virtual void GetNextAction() = 0;
    virtual void GetNumNodesRemaining() = 0;
    virtual void GetNextNode() = 0;
    virtual void GetLastNode() = 0;
    virtual void GetLastNodeIndex() = 0;
    virtual void IterateOverNextNodes() = 0;
    virtual bool getPoint(NiPoint3* point) = 0;
};

struct MovementControllerNPC
{
    virtual void unk00() = 0;
    virtual void RegisterInterface() = 0;
    virtual void unk10() = 0;
    virtual IMovementQueryPathFollowing* find(const uint8_t* key) = 0;
};

struct Wrapper
{
    MovementControllerNPC* iface;
};

struct NiRefObject
{
    virtual void unk00() {}
    virtual void release() {}
    long m_uiRefCount;

    void decrement()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            release();
    }
};

struct Actor
{
    virtual void v000() = 0; virtual void GetFormComponentType() = 0; virtual void InitializeDataComponent() = 0; virtual void ClearDataComponent() = 0; virtual void InitComponent() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void InitializeData() = 0; virtual void ClearData() = 0; virtual void Load() = 0;
    virtual void LoadPartial() = 0; virtual void LoadEdit() = 0; virtual void CreateDuplicateForm() = 0; virtual void AddChange() = 0; virtual void RemoveChange() = 0; virtual void FindInFileFast() = 0; virtual void CheckSaveGame() = 0; virtual void SaveGame() = 0; virtual void LoadGame() = 0; virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0; virtual void Revert() = 0; virtual void InitItemImpl() = 0; virtual void GetRevertFile() = 0; virtual void GetDescriptionOwnerFile() = 0; virtual void GetSavedFormType() = 0; virtual void GetFormDetailedString() = 0; virtual void GetKnown() = 0; virtual void GetRandomAnim() = 0; virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0; virtual void IsHeadtrackMarker() = 0; virtual void GetDangerous() = 0; virtual void QHasCurrents() = 0; virtual void GetObstacle() = 0; virtual void QIsLODLandObject() = 0; virtual void GetOnLocalMap() = 0; virtual void GetMustUpdate() = 0; virtual void SetOnLocalMap() = 0; virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0; virtual void SetAltered() = 0; virtual void SaveObjectBound() = 0; virtual void LoadObjectBound() = 0; virtual void SavePreviewTransform() = 0; virtual void LoadPreviewTransform() = 0; virtual void IsBoundObject() = 0; virtual void IsObject() = 0; virtual void IsMagicItem() = 0; virtual void IsWater() = 0;
    virtual void v050() = 0; virtual void v051() = 0; virtual void GetRefCount() = 0; virtual void GetTextForParsedSubTag() = 0; virtual void Copy() = 0; virtual void BelongsInGroup() = 0; virtual void CreateGroupData() = 0; virtual void GetFormEditorIDLength() = 0; virtual void GetFormEditorID() = 0; virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0; virtual void IsParentFormTree() = 0; virtual void IsFormTypeChild() = 0; virtual void LoopingActivate() = 0; virtual void Activate() = 0; virtual void SetFormID() = 0; virtual void GetObjectTypeName() = 0; virtual void QAvailableInGame() = 0; virtual void GetObjectTemplate() = 0; virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0; virtual void GetFilledSlots() = 0; virtual void GetFilledSlotsImpl() = 0; virtual void GetDesirability() = 0; virtual void Predestroy() = 0; virtual void PreModelLoaderQueueing() = 0; virtual void v076() = 0; virtual void v077() = 0; virtual void IsTalking() = 0; virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0; virtual void UpdateSoundCallBack() = 0; virtual void SetDialoguewithPlayer() = 0; virtual void AddDynamicIdleCRC() = 0; virtual void GetPreviousDynamicIdleCRCS() = 0; virtual void GetFullLODRef() = 0; virtual void SetFullLODRef() = 0; virtual void GetSequencer() = 0; virtual void QCanUpdateSync() = 0; virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0; virtual void CheckForCurrentAliasPackage() = 0; virtual void GetCurrentScene() = 0; virtual void SetCurrentScene() = 0; virtual void UpdateInDialogue() = 0; virtual void GetExclusiveBranch() = 0; virtual void SetExclusiveBranch() = 0; virtual void StopCurrentDialogue() = 0; virtual void FadeCurrentDialogue() = 0; virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0; virtual void SetActorCause() = 0; virtual void GetActorCause() = 0; virtual void GetActorWidthOrRefDiameter() = 0; virtual void GetActorHeightOrRefBound() = 0; virtual void GetStartingAngle() = 0; virtual void GetStartingLocation() = 0; virtual void SetStartingPosition() = 0; virtual void UpdateRefLight() = 0; virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0; virtual void AddWornItem() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void SetEquipStateLocked() = 0; virtual void SendContainerChangedEvent() = 0; virtual void UnequipArmorFromSlot() = 0; virtual void RemoveAllObjectsWorn() = 0; virtual void PostRemoveWornObject() = 0; virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0; virtual void AdjustItemWeight() = 0; virtual void AddObjecttoContainer() = 0; virtual void GetLookingAtLocation() = 0; virtual void GetMagicCaster() = 0; virtual void GetMagicTarget() = 0; virtual void IsChild() = 0; virtual void GetTemplateActorBase() = 0; virtual void SetTemplateActorBase() = 0; virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0; virtual void ClampToGround() = 0; virtual void DetachHavok() = 0; virtual void InitHavok() = 0; virtual void Load3D() = 0; virtual void Release3DRelatedData() = 0; virtual void Set3D() = 0; virtual void ShouldBackgroundClone() = 0; virtual void IsReadyForAttach() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void GetFullyLoaded3D() = 0; virtual void Is3rdPersonVisible() = 0; virtual void PopulateGraphProjectsToLoad() = 0; virtual void GetTESModel() = 0; virtual void GetVisualsRace() = 0; virtual void GetPhysicsTransform() = 0; virtual void GetBoundMin() = 0; virtual void GetBoundMax() = 0; virtual void GetBehaviorRootNameOverrides() = 0;
    virtual void GetBehaviorRootNameReplacement() = 0; virtual void GetBehaviorRootData() = 0; virtual void OnHeadInitialized() = 0; virtual void InitNonNPCAnimation() = 0; virtual void CheckAndFixSkinAndBoneOrder() = 0; virtual void ModifyAnimationUpdateData() = 0; virtual void ShouldSaveAnimationOnUnloading() = 0; virtual void ShouldSaveAnimationOnSaving() = 0; virtual void ShouldPerformRevert() = 0; virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void GetCurrentBiped() = 0; virtual void SetBiped() = 0; virtual void AttachWeapon() = 0; virtual void RemoveWeapon() = 0; virtual void CreateInventoryList() = 0; virtual void DestroyInventoryList() = 0; virtual void SetRunsInLow() = 0;
    virtual void SetObjectReference() = 0; virtual void MoveHavok() = 0; virtual void GetLinearVelocity() = 0; virtual void ApplyMovementDelta() = 0; virtual void SetActionComplete() = 0; virtual void SetMovementComplete() = 0; virtual void Disable() = 0; virtual void ResetInventory() = 0; virtual void GetCurrent3D() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void OnAddCellPerformQueueReference() = 0; virtual void DoMoveToHigh() = 0; virtual void TryMoveToMiddleLow() = 0; virtual void TryChangeSkyCellActorsProcessLevel() = 0; virtual void SetDisplayGeometry() = 0; virtual void TryUpdateActorLastSeenTime() = 0; virtual void SaveGameTest() = 0;
    virtual void GetSaveParentCell() = 0; virtual void SetParentCell() = 0; virtual void IsDead() = 0; virtual void ProcessInWater() = 0; virtual void ApplyCurrent() = 0; virtual void GetDecalGroup() = 0; virtual void InitDefaultWornImpl() = 0; virtual void HasKeywordHelper() = 0; virtual void PlayPickUpSound() = 0;
    virtual float getCurrent() = 0;

    uint8_t QLastGoalReached[0x18];
    NiRefObject counter;
    uint8_t GetCurrentRequest[0x98];
    float data_Angle_z;
};

struct CombatChangePositionPathController
{
    uint8_t unk00[0x18];
    uint32_t uiDirection;
};

struct CombatPath
{
    uint8_t unk00[0x10];
    uint32_t hActor;
};

struct ResolveResult
{
    Actor* node;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, ResolveResult* result);
Wrapper* Actor_QMovementControllerNPC(Actor* node);
float NiPoint3_GetZAngleFromVector(NiPoint3* point);
float GetAngleDelta_BGSProcedureActivate(float current, float delta);
void TESObjectREFR_SetAngleOnReferenceZ(Actor* node, float value, float other);


struct Temp
{
    NiPoint3 point;
    unsigned char gap[4];
    Actor* node;
    unsigned char tail[8];
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, Actor** result);
Wrapper* Actor_QMovementControllerNPC(Actor* node);
float NiPoint3_GetZAngleFromVector(NiPoint3* point);
float GetAngleDelta_BGSProcedureActivate(float current, float delta);
void TESObjectREFR_SetAngleOnReferenceZ(Actor* node, float value);

void CombatChangePositionPathController_Update(CombatChangePositionPathController* controller, CombatPath* source)
{
    uint32_t handle = source->hActor;
    Temp pathTangent;
    pathTangent.node = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &pathTangent.node);
    Actor* node = pathTangent.node;
    if (!node)
        return;
    Wrapper* wrapper = Actor_QMovementControllerNPC(node);
    IMovementQueryPathFollowing* target = wrapper->iface->find(&IMovementQueryPathFollowing_TypeString);
    if (!target)
        goto release;
    if (!target->getPoint(&pathTangent.point))
        goto release;
    if (pathTangent.point.x == 0.0f && pathTangent.point.y == 0.0f)
        goto release;
    {
        __m128 signv = _mm_load_ss(&xmm_80000000800000008000000080000000);
        __m128 offv = _mm_load_ss(&DEG_90_CombatBehaviorUseCover);
        if (controller->uiDirection)
            offv = _mm_xor_ps(offv, signv);
        float adjusted = NiPoint3_GetZAngleFromVector(&pathTangent.point) + _mm_cvtss_f32(offv);
        float current = node->getCurrent();
        float value = GetAngleDelta_BGSProcedureActivate(current, adjusted);

        __m128 a = _mm_load_ss(&fCombatCoverChangePositionTurnSpeed_uValue_str);
        __m128 b = _mm_load_ss(&DEG_1_CombatBehaviorUseCover);
        a = _mm_mul_ss(a, b);
        __m128 c = _mm_load_ss(&appTimer_fDelta);
        a = _mm_mul_ss(a, c);
        float limf = _mm_cvtss_f32(a);
        float neglimf = _mm_cvtss_f32(_mm_xor_ps(a, signv));

        if (value > limf)
            value = limf;
        else if (value < neglimf)
            value = neglimf;
        value += node->data_Angle_z;
        TESObjectREFR_SetAngleOnReferenceZ(node, value);
    }
release:
    node->counter.decrement();
}
}   // namespace ns_CombatChangePositionPathController_Update
