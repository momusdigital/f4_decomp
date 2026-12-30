// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "NiAVObject.h"
#include "shared/CFilter.h"
#include "shared/FindMatchingEdgeFunctorUseHandles.h"
#include "BSHandleRefObject.h"
#include "IMovementInterface.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "AIProcess.h"
#include "types/BGSAttackData.h"
#include "types/VATS.h"
#include "types/BGSProjectileData.h"
#include "types/EquippedItem.h"
#include "types/BGSWorldLocation.h"

// @f4 0x1410ae1c0  game/ai/combat/CombatUtilities.cpp:140
namespace ns_CombatUtilities_GetFacingTarget {
// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle manager's entry table


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (name); a counted pointer kept next to the plain one, looked up from a handle.
template <class T>
class CombatHandlePtr
{
public:
    // Q14: the lookup needs a handle of its own, since it clears a stale one. The copy is made here member by
    // member, as the engine's handle copy constructor does; the shared handle type has no copy constructor, and
    // its whole-object copy gives the handle copies wider stack slots than the game's.
    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
        hObject.iBits = ahObject.iBits;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};


// The body point a line-of-sight test aims at. This function passes 2 and 3; the names and the other values are
// descriptive and not checked against the symbols.
enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_NONE = 0,
    ACTOR_LOS_LOCATION_EYE = 1,
    ACTOR_LOS_LOCATION_HEAD = 2,
    ACTOR_LOS_LOCATION_TORSO = 3,
    ACTOR_LOS_LOCATION_FEET = 4,
    ACTOR_LOS_LOCATION_COUNT = 5
};

// Virtual slot 192 of Actor: whether the actor is dead. src: reasoned from 0x1410ae1c0.
inline bool IsDead(const Actor* apActor, bool abNotEssential)
{
    typedef bool (*IsDeadFunction)(const Actor*, bool);
    return (*reinterpret_cast<IsDeadFunction* const*>(apActor))[192](apActor, abNotEssential);
}

// Virtual slot 140 of Actor: its loaded 3D. src: reasoned from 0x1410ae1c0.
inline void* Get3D(const Actor* apActor)
{
    typedef void* (*Get3DFunction)(const Actor*);
    return (*reinterpret_cast<Get3DFunction* const*>(apActor))[140](apActor);
}

// Virtual slot 275 of Actor: the point that line-of-sight tests aim at. The point comes back through the second
// parameter, as a member function's returned object does. src: reasoned from 0x1410ae1c0.
inline const NiPoint3& CalculateLOSLocation(const Actor* apActor, NiPoint3& arResult, ACTOR_LOS_LOCATION aeLocation)
{
    typedef NiPoint3* (*CalculateLOSLocationFunction)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
    return *(*reinterpret_cast<CalculateLOSLocationFunction* const*>(apActor))[275](apActor, &arResult, aeLocation);
}

// src: PC_PDB_2019 (names and parameters)
bool Actor_IsOnMount(const Actor* apActor);                             // Actor::IsOnMount
float Actor_GetForwardLength(const Actor* apActor);                            // Actor::GetForwardLength
bool Actor_GetMount(const Actor* apActor, NiPointer<Actor>& arMount);  // Actor::GetMount
bool Actor_GetHostileToActor(Actor* apActor, Actor* apTarget);                  // Actor::GetHostileToActor
NiPoint3& Actor_GetActorRotation(const Actor* apActor, NiPoint3& arRotation);  // Actor::GetActorRotation

// src: PC_PDB_2019 0x1410b8e40
bool CalculateLOSInternal(Actor* apActor, const NiPoint3& arStart, const NiPoint3& arEnd, unsigned __int64 auiLayers,
                          NiPoint3* apHitPoint, TESObjectREFR** appHitRef, float* apHitFraction);

// src: PC_PDB_2019 (the high-process handle array at its offset)
class ProcessLists
{
public:
    char unknown00[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};


// src: PC_PDB_2019 (name). The mask table is reasoned from 0x1410ae1c0, which reads entry 30; its name is
// descriptive.
class bhkCollisionFilter
{
public:
    char unknown00[0x1a0];
    unsigned __int64 iLayerFlagA[64];
};

extern Actor* TESObjectREFR_pPlayerRefr;              // the player reference
extern Actor* pPlayer_2;              // the player character
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;         // the null handle
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;       // src: PC_PDB_2019 (ProcessLists instance pointer)
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;               // src: PC_PDB_2019 (VATS instance pointer)
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter; // src: PC_PDB_2019 (bhkCollisionFilter instance pointer)

extern SettingT<INISettingCollection> fMountedAttackRangeMultiplier;               // src: PC_PDB_2019
extern SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty;         // src: PC_PDB_2019
extern SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty;   // src: PC_PDB_2019

// src: PC_PDB_2019 (class and member names; the nested proxy's two members at their offsets)
class CombatUtilities
{
public:
    // A squared distance and the length to add to whatever it is compared with. The constructor and the
    // comparison are reasoned from 0x1410ae1c0 and 0x140e0d5d0.
    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float afDistanceSquared, float afOffsetDistance) :
            fDistanceSquared(afDistanceSquared), fOffsetDistance(afOffsetDistance) {}

        bool operator<=(float afDistance) const
        {
            float fDistance = afDistance + fOffsetDistance;
            return fDistanceSquared <= fDistance * fDistance;
        }

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410ae1c0, 0x1410b04d0, 0x1410b0570, 0x1410b6b90 and 0x140e0d5d0
    static Actor* GetFacingTarget(Actor* apAttacker, float afRadius, BGSAttackData* apAttackData);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData,
                                          float afAngleMult, float* apDelta, bool abStriking);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation,
                                          const NiPoint3& arAttackerRotation, const NiPoint3& arTargetLocation,
                                          BGSAttackData* apAttackData, float afAngleMult, float* apDelta, bool abStriking);
    static float CalculateMeleeDistanceSquared(const Actor* apAttacker, const NiPoint3& arAttackerLocation,
                                               const Actor* apTarget, const NiPoint3& arTargetLocation);
    static CheckDistanceProxy CheckMeleeRange(const Actor* apAttacker, const Actor* apTarget);

    // The three helpers below are the bodies of GetAttackerTargetExtents (0x1410aea20), the two-actor
    // CalculateMeleeDistanceSquared (0x1410b6b70) and CheckMeleeRange (0x140e0d5d0), reasoned from those
    // functions. The game compiles them into GetFacingTarget where the target is the combat target or the
    // player, so they are written out here under names of their own.
    static float AttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget)
    {
        float fTargetLength = apTarget ? Actor_GetForwardLength(apTarget) : 0.0f;
        return Actor_GetForwardLength(apAttacker) + fTargetLength;
    }

    static float MeleeDistanceSquared(const Actor* apAttacker, const Actor* apTarget)
    {
        return CalculateMeleeDistanceSquared(apAttacker, apAttacker->data.Location, apTarget, apTarget->data.Location);
    }

    static CheckDistanceProxy MeleeRange(const Actor* apAttacker, const Actor* apTarget)
    {
        return CheckDistanceProxy(MeleeDistanceSquared(apAttacker, apTarget), AttackerTargetExtents(apAttacker, apTarget));
    }
};

// The actor's combat target; the player reference has none. src: reasoned from 0x1410ae1c0.
inline ActorHandle GetCurrentCombatTarget(const Actor* apActor)
{
    return apActor == TESObjectREFR_pPlayerRefr ? ActorHandle(BSUntypedPointerHandle_21_5_hNull) : ActorHandle(apActor->hCurrentCombatTarget);
}

// src: PC_PDB_2019 0x1410ae1c0
Actor* CombatUtilities::GetFacingTarget(Actor* apAttacker, float afRadius, BGSAttackData* apAttackData)
{
    CombatHandlePtr<Actor> sptarget(GetCurrentCombatTarget(apAttacker));
    if (Actor_IsOnMount(apAttacker))
    {
        afRadius *= fMountedAttackRangeMultiplier.Float();
    }

    // Q14: one exit, with the answer kept in a variable that starts null; returning from inside the branches
    // gives the same instructions with two registers exchanged.
    Actor* pResult = 0;
    if (sptarget)
    {
        // An attacker with a combat target faces that target or nobody.
        if (IsTargetWithinStrikeAngle(apAttacker, sptarget, apAttackData, 1.0f, 0, true)
            && MeleeRange(apAttacker, sptarget) <= afRadius)
        {
            pResult = sptarget;
        }
    }
    else
    {
        Actor* pBestTarget = 0;
        float fBestDelta = FLT_MAX;
        NiPointer<Actor> spmount;
        Actor_GetMount(apAttacker, spmount);

        // Of the high-process actors in reach, take the one closest to the strike direction. Dead actors count
        // only for the player (and never during VATS playback); dead and non-hostile actors are ranked lower.
        for (uint32_t uiIndex = 0; uiIndex < BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.size; ++uiIndex)
        {
            CombatHandlePtr<Actor> spactor(static_cast<const ActorHandle*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.data)[uiIndex]);
            if (spactor
                && !(BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 && IsDead(spactor, false))
                && spactor != apAttacker
                && !(IsDead(spactor, false) && apAttacker != pPlayer_2)
                && Get3D(spactor)
                && spmount != spactor
                && CheckMeleeRange(apAttacker, spactor) <= afRadius)
            {
                float fdelta = FLT_MAX;
                bool bFacing = IsTargetWithinStrikeAngle(apAttacker, spactor, apAttackData, 1.0f, &fdelta, true);
                fdelta += bFacing
                    ? (IsDead(spactor, false)
                        ? fCombatMeleeStrikeAngleDeadPenalty.Float()
                        : (Actor_GetHostileToActor(spactor, apAttacker) ? 0.0f : fCombatMeleeStrikeAngleNonHostilePenalty.Float()))
                    : 0.0f;
                if (bFacing && fdelta <= fBestDelta)
                {
                    pBestTarget = spactor;
                    fBestDelta = fdelta;
                }
            }
        }

        // The player is not in the high-process array and is tried last.
        if (apAttacker != pPlayer_2)
        {
            Actor* pPlayer = pPlayer_2;
            float fPlayerDelta = FLT_MAX;
            NiPoint3 kRotation;
            bool bFacing = IsTargetWithinStrikeAngle(apAttacker, pPlayer, apAttacker->data.Location,
                                                     Actor_GetActorRotation(apAttacker, kRotation), pPlayer->data.Location,
                                                     apAttackData, 1.0f, &fPlayerDelta, true);
            if (MeleeRange(apAttacker, pPlayer_2) <= afRadius && bFacing)
            {
                if (fBestDelta >= fPlayerDelta)
                {
                    pBestTarget = pPlayer_2;
                }
            }
        }

        // The player's own choice also needs a clear line from the player's head to the target's torso, unless
        // what blocks the line is the target itself.
        if (pBestTarget && apAttacker == TESObjectREFR_pPlayerRefr)
        {
            Actor* pPlayer = pPlayer_2;
            NiPoint3 kTargetLocation;
            NiPoint3 kPlayerLocation;
            const NiPoint3& rTargetLocation = CalculateLOSLocation(pBestTarget, kTargetLocation, ACTOR_LOS_LOCATION_TORSO);
            const NiPoint3& rPlayerLocation = CalculateLOSLocation(pPlayer, kPlayerLocation, ACTOR_LOS_LOCATION_HEAD);
            TESObjectREFR* pHitRef = 0;
            if (!CalculateLOSInternal(pPlayer, rPlayerLocation, rTargetLocation,
                                      BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->iLayerFlagA[30] & 0xFFFFFFFFFE2FAECFui64, 0, &pHitRef, 0)
                && pHitRef != pBestTarget)
            {
                pBestTarget = 0;
            }
        }
        pResult = pBestTarget;
    }
    return pResult;
}
}   // namespace ns_CombatUtilities_GetFacingTarget

// @f4 0x1410ae6b0  game/ai/combat/CombatUtilities.cpp:221
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CalculateAnticipatedMeleeAttackResult {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !data->DecRef())
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
};


// Both member calls return a class through caller storage in the second argument.
extern BGSWorldLocation *TESObjectREFR_GetWorldLocation(const TESObjectREFR *self, BGSWorldLocation *result);
extern BGSObjectInstanceT<TESObjectWEAP> *Actor_GetCurrentMeleeAttackWeapon(const Actor *self, BGSObjectInstanceT<TESObjectWEAP> *result);
extern const NiPointer<BGSAttackData> &Actor_GetCurrentAttackData(const Actor *self);

extern bool Actor_IsStartingMeleeAttack(const Actor *self);
extern float Actor_GetForwardLength(const Actor *self);
extern float fCombatAnticipateAttackStrikeAngleMult_uValue_str;
extern float fCombatAnticipateAttackReachMult_uValue_str;
extern float fCombatAnticipateTime_uValue_str;

class CombatUtilities {
public:
  static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData,
                                        float afAngleMult, float *afDelta, bool abStriking);
  static float GetWeaponReach(Actor *apAttacker, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  static float CalculateAnticipatedDistanceSquared(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
  static bool CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget);
};

// src: PC_PDB_2019 0x1410ae6b0
bool CombatUtilities::CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget)
{
  if (Actor_IsStartingMeleeAttack(apAttacker)) {
    float fAngleMult = fCombatAnticipateAttackStrikeAngleMult_uValue_str;
    if (IsTargetWithinStrikeAngle(apAttacker, apTarget, Actor_GetCurrentAttackData(apAttacker), fAngleMult, 0, false)) {
      float fReachMult = fCombatAnticipateAttackReachMult_uValue_str;
      float fReach;
      {
        BGSObjectInstanceT<TESObjectWEAP> weapon;
        fReach = GetWeaponReach(apAttacker, *Actor_GetCurrentMeleeAttackWeapon(apAttacker, &weapon)) * fReachMult;
      }
      const float fTargetLength = apTarget ? Actor_GetForwardLength(apTarget) : 0.0f;
      const float fAttackerLength = Actor_GetForwardLength(apAttacker);
      const float fBodyLength = fAttackerLength + fTargetLength;
      const float currentRange = fBodyLength + fReach;

      BGSWorldLocation attackerLocation;
      TESObjectREFR_GetWorldLocation(apAttacker, &attackerLocation);
      BGSWorldLocation targetLocation;
      TESObjectREFR_GetWorldLocation(apTarget, &targetLocation);
      const float fDistanceSquared = attackerLocation.GetDistanceSquared(targetLocation);
      if (fDistanceSquared < currentRange * currentRange)
        return true;

      const float anticipatedRange = fBodyLength + fReach;
      if (CalculateAnticipatedDistanceSquared(apAttacker, apTarget, fCombatAnticipateTime_uValue_str) < anticipatedRange * anticipatedRange)
        return true;
      return false;
    }
    return false;
  }
  return false;
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedMeleeAttackResult
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x1410b0dc0  game/ai/combat/CombatUtilities.cpp:584
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CalculateProjectileLOS_float {
// src: PC_PDB_2019 0x1410b0dc0
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS


enum COL_LAYER
{
    COL_LAYER_UNKNOWN000 = 0,
};

class hknpBSWorld;


// src: PC_PDB_2019 0x1410b0dc0
class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld; // 0x60
};

// src: PC_PDB_2019 0x1410b0dc0
class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 0x1410b0dc0
struct LOADED_REF_DATA
{
    uint8_t pad00[0x20];
    uint16_t usFlags; // 0x20
};

// src: PC_PDB_2019 0x1410b0dc0
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    static TESObjectREFR* GetPlayerReference() { return pPlayerRefr; }

    bool HasLoadedDataFlag(unsigned int auiFlag) const
    {
        if (pLoadedData)
            return (pLoadedData->usFlags & auiFlag) != 0;
        return false;
    }

    uint8_t pad08[0xB0];
    TESObjectCELL* pParentCell; // 0xB8
    uint8_t padC0[0x30];
    LOADED_REF_DATA* pLoadedData; // 0xF0

private:
    static TESObjectREFR* pPlayerRefr;
};

// src: PC_PDB_2019 0x1410b0dc0
class Actor : public TESObjectREFR
{
public:
    unsigned int GetCurrentCollisionGroup() const;
};


// src: PC_PDB_2019 0x1410b0dc0
class BGSProjectile
{
public:
    COL_LAYER GetCollisionLayer() const;
    bool CollidesWithSmallTransparentLayer() const;

    uint8_t pad00[0xC0];
    BGSProjectileData Data; // 0xC0
};

// src: PC_PDB_2019 0x1410b0dc0
class bhkCollisionFilter
{
public:
    uint8_t pad00[0x1A0];
    uint64_t LayerBitfields[0x40]; // 0x1A0
};

// bhkCollisionFilter singleton instance
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
// World-to-Havok unit scale factor (fBS2HkScaleSC)
extern const float fBS2HkScaleSC_CombatUtilities;
// Ballistic gravity scale factor
extern float CombatUtilities_fWorldGravity;
// Ballistic projectile path pick segment counts
extern SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments;
extern SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer;
// NI_HALF_PI
extern const float NI_HALF_PI_CombatUtilities;

// src: PDB 1.10.155
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

class hknpCollisionFilter;

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}

    hkcdRay m_ray;    // 0x20
    hkUint32 m_flags; // 0x50
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155; Havok 2014.1.0 SDK
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f; // HK_REAL_MAX
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpClosestHitCollector.h
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

// src: PC_PDB_2019 0x1410b0dc0
class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    ProjectileLOSCollector(const hknpBSWorld* apWorld, float afForce);
    virtual void addHit(const hknpCollisionResult& arResult);

    const hknpBSWorld* pWorld; // 0x90
    float fProjectileForce;    // 0x98
};

// Havok 2014.1.0 SDK hkcdRay::setEndPoints
inline void SetRayEndPoints(hkcdRay& arRay, hkVector4fParameter aStart, hkVector4fParameter aEnd)
{
    hkVector4f d;
    d.setSub(aEnd, aStart);
    d.setXYZ_W(d, hkVector4f::getConstant<HK_QUADREAL_1>());
    d.zeroIfTrue(d.equalZero());
    arRay.m_direction = d;
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    invDirection.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    arRay.m_invDirection = invDirection;
    arRay.m_origin = aStart;
}

inline hkVector4f NiPoint3ToHkVector(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector.m_quad.m128_f32[0] = arPoint.x * fBS2HkScaleSC_CombatUtilities;
    kVector.m_quad.m128_f32[1] = arPoint.y * fBS2HkScaleSC_CombatUtilities;
    kVector.m_quad.m128_f32[2] = arPoint.z * fBS2HkScaleSC_CombatUtilities;
    kVector.m_quad.m128_f32[3] = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x1410b0dc0
class bhkPickData
{
public:
    bhkPickData() : bFlag0DC(true), bFlag0DD(true), bFlag0DE(false) {}

    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
    {
        SetRayEndPoints(RayCastQuery.m_ray, NiPoint3ToHkVector(arStart), NiPoint3ToHkVector(arEnd));
    }

    float GetHitFraction() const;

    hknpRayCastQuery RayCastQuery;           // 0x0
    hknpCollisionResult Result;              // 0x60
    hkRefPtr<hkReferencedObject> spShape;    // 0xC0
    uint64_t uiCustomCollideLayers;          // 0xC8
    hknpCollisionQueryCollector* pCollector; // 0xD0
    unsigned int eCollectorType;             // 0xD8
    bool bFlag0DC;
    bool bFlag0DD;
    bool bFlag0DE;
};

// src: PC_PDB_2019 0x1410b0dc0
class CombatUtilities
{
public:
    static bool CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, float afProjectileSpeed,
                                       const NiPoint3& arStartLocation, const NiPoint3& arTargetedPoint,
                                       NiPoint3* apHitLocation, TESObjectREFR** apRefHit, float* apDistanceFraction);
    static NiAVObject* CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, bhkPickData& arPickData);
};

// Checks whether a straight or ballistic projectile path from arStartLocation to arTargetedPoint is unobstructed,
// outputting the hit reference, hit location, and path fraction if blocked.
bool CombatUtilities::CalculateProjectileLOS(Actor* apActor, BGSProjectile* apProjectile, float afProjectileSpeed,
                                             const NiPoint3& arStartLocation, const NiPoint3& arTargetedPoint,
                                             NiPoint3* apHitLocation, TESObjectREFR** apRefHit,
                                             float* apDistanceFraction)
{
    NiAVObject* pHitObject = 0;
    if (apActor->pParentCell && apActor->pParentCell->GetbhkWorld())
    {
        hknpBSWorld* pHavokWorld = apActor->pParentCell->GetbhkWorld()->pWorld;
        if (pHavokWorld)
        {
            CFilter kFilter;
            kFilter.uiFilter = 6;
            COL_LAYER eLayer = apProjectile ? apProjectile->GetCollisionLayer() : (COL_LAYER)6;
            uint64_t uiFilter = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->LayerBitfields[eLayer];
            uiFilter |= 1ULL << 30;
            uiFilter &= ~(apProjectile && apProjectile->CollidesWithSmallTransparentLayer() ? 0x1C15160ULL : 0x15C15160ULL);

            if (apActor->HasLoadedDataFlag(1))
                kFilter.uiFilter = apActor->GetCurrentCollisionGroup();
            kFilter.uiFilter <<= 16;

            float fGravity;
            if (apProjectile)
            {
                bool bHasGravityFlag = ((apProjectile->Data.iFlags >> 17) & 1) != 0;
                fGravity = (bHasGravityFlag ? 1.0f : apProjectile->Data.fGravity) * CombatUtilities_fWorldGravity;
            }
            else
            {
                fGravity = 0.0f;
            }

            bhkPickData pickData;
            ProjectileLOSCollector collector(pHavokWorld, apProjectile ? apProjectile->Data.fForce : 0.0f);
            pickData.pCollector = &collector;
            pickData.RayCastQuery.m_filterData.m_collisionFilterInfo = kFilter.uiFilter;
            pickData.eCollectorType = 1;
            pickData.uiCustomCollideLayers = uiFilter;

            unsigned int uiSegmentCount = 1;
            unsigned int uiSegment = 1;
            NiPoint3 currentPoint = arStartLocation;
            NiPoint3 segmentPoint = arTargetedPoint;
            if (fGravity == 0.0f)
            {
                pickData.SetStartEnd(currentPoint, segmentPoint);
                pHitObject = CalculateProjectileLOS(apActor, apProjectile, pickData);
            }
            else
            {
                NiPoint3 targetVector = segmentPoint - currentPoint;
                float fSinElevation = targetVector.z / targetVector.Length();
                float fElevation;
                if (-1.0f < fSinElevation)
                {
                    if (fSinElevation < 1.0f)
                        fElevation = asinf(fSinElevation);
                    else
                        fElevation = NI_HALF_PI_CombatUtilities;
                }
                else
                {
                    fElevation = -NI_HALF_PI_CombatUtilities;
                }
                targetVector.z = 0.0f;
                float fHorizontalLength = targetVector.Length();
                float fAzimuth = 0.0f;
                if (targetVector.x != 0.0f || targetVector.y != 0.0f)
                    fAzimuth = targetVector.GetUnclampedZAngleFromVector();

                uiSegmentCount = apActor == TESObjectREFR::GetPlayerReference()
                                     ? iBallisticProjectilePathPickSegmentsPlayer.uValue.u
                                     : iBallisticProjectilePathPickSegments.uValue.u;
                float fStep = fHorizontalLength / (float)uiSegmentCount;
                float fStepX = sinf(fAzimuth) * fStep;
                float fStepY = cosf(fAzimuth) * fStep;
                float fTanElevation = tanf(fElevation);
                float fCosElevation = cosf(fElevation);
                if (uiSegmentCount > 0)
                {
                    float fSpeedSq = afProjectileSpeed * afProjectileSpeed;
                    float fDenom = fSpeedSq * fCosElevation * fCosElevation * 2.0f;
                    for (unsigned int i = 0; i < uiSegmentCount; ++i)
                    {
                        uiSegment = i + 1;
                        segmentPoint = arStartLocation;
                        segmentPoint.x += fStepX * uiSegment;
                        float fDistance = uiSegment * fStep;
                        segmentPoint.y += uiSegment * fStepY;
                        segmentPoint.z += fDistance * fTanElevation - (fDistance * fGravity * fDistance) / fDenom;
                        pickData.SetStartEnd(currentPoint, segmentPoint);
                        pHitObject = CalculateProjectileLOS(apActor, apProjectile, pickData);
                        if (pHitObject)
                            break;
                        currentPoint = segmentPoint;
                        collector.reset();
                        pickData.RayCastQuery.m_filterData.m_collisionFilterInfo = kFilter.uiFilter;
                    }
                }
            }

            if (pHitObject)
            {
                if (apRefHit)
                    *apRefHit = TESObjectREFR::FindReferenceFor3D(pHitObject);

                if (apHitLocation)
                {
                    segmentPoint -= currentPoint;
                    segmentPoint *= pickData.GetHitFraction();
                    *apHitLocation = currentPoint + segmentPoint;
                }

                if (apDistanceFraction)
                {
                    float fDistanceFraction;
                    if (uiSegmentCount == 1)
                    {
                        fDistanceFraction = pickData.GetHitFraction();
                    }
                    else
                    {
                        float fSegmentFraction = 1.0f / (float)uiSegmentCount;
                        fDistanceFraction = pickData.GetHitFraction() * fSegmentFraction;
                        fDistanceFraction += (uiSegment - 1) * fSegmentFraction;
                    }
                    *apDistanceFraction = fDistanceFraction;
                }
            }
        }
    }
    return !pHitObject;
}
}   // namespace ns_CombatUtilities_CalculateProjectileLOS_float
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410b5890  game/ai/combat/CombatUtilities.cpp:2353
namespace ns_CombatUtilities_CheckStraightPathNavmeshFast {
extern const __m128 DirectX_g_XMInfinity;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    bool operator==(const NiPoint3& p) const { return x == p.x && y == p.y && z == p.z; }
};

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __forceinline __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(__m128 a) { put(a); }
    __m128 get() const { return _mm_load_ps(&x); }
    void put(__m128 a) { _mm_store_ps(&x, a); }
    void Unitize()
    {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        unit = _mm_and_ps(unit, nonzero);
        put(_mm_and_ps(unit, finite));
    }
    NiPoint3A operator*(float f) const { return _mm_mul_ps(_mm_set1_ps(f), get()); }
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A operator+(const NiPoint3& p) const { return NiPoint3A(x + p.x, y + p.y, z + p.z); }
};

inline float NiMax(float a, float b)
{
    if (a > b)
        return a;
    return b;
}
inline float NiMin(float a, float b)
{
    if (a < b)
        return a;
    return b;
}

class Actor;
class BSNavmeshInfo;

class TESObjectREFR {
public:
    void* vtbl;
    char formData[0x1a - 8];
    unsigned char formType;
    char refData[0xd0 - 0x1b];
    NiPoint3 location;
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    unsigned char GetTraversalFlags() const;
    bool FightsInWater() const;
    bool GoesOverWater() const;
    float GetFloatHeight() const;
    bool IsFlyer() const { return (*(bool (***)(const Actor*))this)[90](this); }
};
extern float Actor_GetForwardLength(Actor const* self);
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR const* self);

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x28];
    BSNavmeshTriangle* triangles;
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;
};
extern BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh const* self);

class BSNavmeshInfo {
public:
    char pad0[0x40];
    BSNavmesh* navmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Check() = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fMaxHeight;
    float fMinHeight;
    unsigned char flags;
    FindTriangleForLocationTraversableFilter(unsigned char aFlags, float a, float b);
    virtual bool Check();
};

class BSPathingLocation {
public:
    NiPoint3 Location;
    BSNavmeshInfo* pNavmeshInfo;
    char pad18[0x10];
    unsigned short sTriangle;
    char pad2a[6];

    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation(const NiPoint3&, const BSNavmeshInfo*, unsigned short);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshInfo();
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arRetLocation) const;
    float GetNavMeshHeightOffset();
    bool HasNavMeshData() const;
    bool IsWithinHeight(float afMaxHeight) { return GetNavMeshHeightOffset() < afMaxHeight; }
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};
extern TES* tes_2;

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
};


class CombatNavmeshSearch;
class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* a;
    CombatPathingRequest* b;
    bool c0;
    bool c1;
    bool d;
    bool e;
    bool f;
    CombatPathingSearchPolicyStandard() : a(0), b(0), c0(false), c1(false), d(true), e(false), f(false) {}
    void Setup(Actor* apActor);
};

namespace CombatNavmeshUtilities {
struct CheckStraightPathLineOfSightFilter {
    CombatPathingSearchPolicyStandard policy;
    CheckStraightPathLineOfSightFilter(TESObjectREFR* apRef) { policy.Setup(apRef->AsActor()); }
};
struct CheckNavmeshLineOfSightFilter : FindMatchingEdgeFunctorUseHandles {
};
}

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& s, const NiPoint3& g) : rStartLocation(s), rGoalLocation(g) {}
};
extern bool BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);
extern bool BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);

static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CheckStraightPathLineOfSightFilter(&r, m, f, o);
}
static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CheckNavmeshLineOfSightFilter(&r, m, f, o);
}

namespace CombatNavmeshUtilities {
template <class Filter>
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                    const Filter& arFilter, FindMatchingEdgeFunctorUseHandles& arMatcher)
{
    bool clear = false;
    if (arStart.ResolveNavMeshInfo() && arStart.HasNavMeshData()) {
        BSFastNavmeshEdgeLocation start;
        start.navmesh = arStart.pNavmeshInfo->navmesh;
        start.triangle = arStart.sTriangle;
        start.location = arStart.Location;
        BSNavmeshRaycast raycast(start, arEnd);
        start.edge = -1;
        BSFastNavmeshEdgeLocation hit;
        clear = Cast(raycast, arMatcher, arFilter, hit);
        if (hit.navmesh->triangles[hit.triangle].traversalFlags & 4) {
            hit.location.z = NiMax(hit.location.z, NiMin(arEnd.z, tes_2->GetWaterHeight(hit.location)));
        } else if (!clear) {
            hit.navmesh->ComputeTriangleZForLocation(hit.triangle, hit.location, hit.location.z);
        }
        arIntersection = BSPathingLocation(hit.location, BSNavmesh_QNavmeshInfo(hit.navmesh), hit.triangle);
    } else {
        arIntersection = arStart;
    }
    return clear;
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                           const CheckStraightPathLineOfSightFilter& arFilter)
{
    FindMatchingEdgeFunctorUseHandles matcher;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, arFilter, matcher);
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection)
{
    CheckNavmeshLineOfSightFilter filter;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, filter, filter);
}
}

extern float fCombatPathingStraightPathRadiusMin_uValue_str;
extern const float real_7f7fffff;

class CombatUtilities {
public:
    static bool CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation,
                                             float afMinDistance);
};

// src: PC_PDB_2019 0x1410b5890
bool CombatUtilities::CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation,
                                                   NiPoint3& arEndLocation, float afMinDistance)
{
    Actor* pActor = apRef->AsActor();
    BSPathingLocation startPathingLocation((pActor && pActor->location == arStartLocation)
                                               ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor)
                                               : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(arStartLocation, apRef));
    NiPoint3A moveVector(arEndLocation - arStartLocation);
    moveVector.z = 0.0f;
    moveVector.Unitize();
    float fRadius = NiMax(pActor ? Actor_GetForwardLength(pActor) : TESObjectREFR_GetModelBoundSize(apRef), fCombatPathingStraightPathRadiusMin_uValue_str);
    bool bResult = false;
    NiPoint3A extendedEndLocation = moveVector * fRadius + arEndLocation;
    FindTriangleForLocationTraversableFilter filter(pActor ? pActor->GetTraversalFlags() : 3,
                                                    (pActor && pActor->IsFlyer()) ? real_7f7fffff : 180.0f, 64.0f);
    BSFastNavmeshTriLocation startTriangleLocation;
    if (startPathingLocation.ResolveNavMeshInfo(filter) && startPathingLocation.GetFastNavMeshTriLocation(startTriangleLocation) &&
        startPathingLocation.IsWithinHeight(filter.fMaxHeight)) {
        if (!(startTriangleLocation.navmesh->triangles[startTriangleLocation.triangle].traversalFlags & 4) ||
            (pActor && (pActor->FightsInWater() || pActor->GoesOverWater()))) {
            float fMinDistanceSq = afMinDistance < 0.0f ? real_7f7fffff : (fRadius + afMinDistance) * (fRadius + afMinDistance);
            BSPathingLocation intersection;
            CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter losFilter(apRef);
            float fDistanceSq = real_7f7fffff;
            if (!CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, extendedEndLocation, intersection, losFilter)) {
                float dx = startPathingLocation.Location.x - intersection.Location.x;
                float dy = startPathingLocation.Location.y - intersection.Location.y;
                fDistanceSq = dx * dx + dy * dy;
            }
            if (fDistanceSq >= fMinDistanceSq) {
                if (fDistanceSq < real_7f7fffff)
                    arEndLocation = moveVector * (sqrtf(fDistanceSq) - fRadius) + arStartLocation;
                BSPathingLocation intersection2;
                bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(intersection, arEndLocation, intersection2);
                if (!bResult)
                    bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, arEndLocation, intersection2);
                arEndLocation = intersection2.Location;
                arEndLocation.z += pActor ? pActor->GetFloatHeight() : 0.0f;
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_CheckStraightPathNavmeshFast

// @f4 0x1410b6080  game/ai/combat/CombatUtilities.cpp:2416
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CheckStraightPathObstacles {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T>
class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

static __forceinline NiPointer<Actor> LookupActor(const ActorHandle &arHandle) {
  ActorHandle ahActor = arHandle;
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
  return spActor;
}

// A resolved handle: the reference the lookup took, and the raw pointer.
struct ActorHandlePointer {
  NiPointer<Actor> spActor;
  Actor *pActor;
  __forceinline ActorHandlePointer(const ActorHandle &arHandle) : spActor(LookupActor(arHandle)), pActor(spActor.m_pObject) {}
};

class ProcessLists {
public:
  unsigned char pad_0000[0x40];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray; // 0x40

  unsigned int GetHighActorCount() const { return HighActorHandleArray.size; }
  const ActorHandle &GetHighActor(unsigned int auiIndex) const { return static_cast<const ActorHandle *>(HighActorHandleArray.data)[auiIndex]; }
};

struct ActorMethods {
  void *baseMethods[192];
  bool (*IsDead)(Actor *, bool);
};

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_Sphere;

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape(unsigned char aucType, unsigned char aucFlags) : usID(0), ucType(aucType), Flags(aucFlags) {}
  Shape(const Shape &arShape) { *this = *&arShape; }
};

class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fRadius;
  Capsule(const NiPoint3 &arOrigin, const NiPoint3 &arAxis, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0), Origin(arOrigin), Axis(arAxis), fRadius(afRadius) {
    fLengthSquared = Axis.x * Axis.x + Axis.y * Axis.y + Axis.z * Axis.z;
  }
};

template <class T>
class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
  SweptShape(const T &arShape, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_Sphere, 2), mShape(arShape), Translation(arTranslation) {}
};

bool CalculateIntersection(const SweptShape<Sphere> &arSweptSphere1, const SweptShape<Sphere> &arSweptSphere2, float &arfIntersection);
}

extern bool CombatMathUtilities_CheckIntersection_Capsule_Sphere(const CombatMathUtilities::Capsule &arCapsule, const CombatMathUtilities::Sphere &arSphere);
extern float Actor_GetWidth(const Actor *apActor);
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR *apRef);
extern float Actor_GetRadius(const Actor *apActor);

struct ObstacleClosure {
  CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> &movingSphere;
  float &fminIntersectionMult;
  bool &bresult;
  float &afMinDistance;
  float &fdistance;
};

struct ForEachClosure {
  unsigned int *peResult;
  const ObstacleClosure *pFunctor;
};

struct StaticAvoidNodeMap {
  unsigned int pad_0000;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned char pad_000c[0x28 - 0xc];
  bool empty() const { return uiCapacity - uiFree == 0; }
};

extern void BSTScatterTableBase_ForEachImpl_lambda_89419d57(const StaticAvoidNodeMap *apThis, const ForEachClosure &arFunctor);

struct BSSafeSleep {
  unsigned uiAttempts;
  BSSafeSleep() : uiAttempts(0) {}
  void Wait() {
    if (uiAttempts < 10000) {
      ++uiAttempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

// BSSpinLock::Lock as the game inlines it here (BSSpinLock.h declares it out of line).
static __forceinline void LockInline(BSSpinLock &arLock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&arLock.lockCount;
  if (arLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange(count, 1, 0))
      sleeper.Wait();
    arLock.owningThread = thread;
    _mm_mfence();
  }
}

class StaticAvoidNodeManager {
public:
  unsigned char pad_0000[0x20];
  StaticAvoidNodeMap Map;  // 0x20
  BSSpinLock Lock;         // 0x48

  __forceinline void ForEach(const ObstacleClosure &arFunctor) {
    unsigned int eresult = 1;
    if (!Map.empty()) {
      LockInline(Lock);
      ForEachClosure functor = {&eresult, &arFunctor};
      BSTScatterTableBase_ForEachImpl_lambda_89419d57(&Map, functor);
      Lock.Unlock();
    }
  }
};

extern StaticAvoidNodeManager *BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor *pPlayer_2;
extern SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance;
extern const __m128 DirectX_g_XMInfinity;
extern const float real_7f7fffff;
extern const float real_3f000000;

static __forceinline float GetLength3(const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(1, 2, 1, 2));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vMask = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
  return _mm_cvtss_f32(_mm_and_ps(vMask, vLength));
}

static __forceinline float Dot3(const NiPoint3A &arA, const NiPoint3A &arB) {
  __m128 vDot = _mm_mul_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x));
  __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  return _mm_cvtss_f32(vDot);
}

static __forceinline NiPoint3 Scale3(const NiPoint3A &arVector, float afScale) {
  __declspec(align(16)) NiPoint3A result;
  _mm_store_ps(&result.x, _mm_mul_ps(_mm_set_ps1(afScale), _mm_load_ps(&arVector.x)));
  return result;
}

class CombatUtilities {
public:
  static void CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
  static bool CheckStraightPathObstacles(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b6080
bool CombatUtilities::CheckStraightPathObstacles(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance) {
  using namespace CombatMathUtilities;

  bool bresult = true;
  Actor *pactor = apRef->cFormType == 65 ? static_cast<Actor *>(apRef) : 0;
  float fwidth = pactor ? Actor_GetWidth(pactor) * real_3f000000 : TESObjectREFR_GetModelBoundSize(apRef);

  __declspec(align(16)) NiPoint3A moveVector;
  *static_cast<NiPoint3 *>(&moveVector) = arEndLocation - arStartLocation;
  float fdistance = GetLength3(moveVector);
  float ftime = fdistance / afSpeed;
  ftime = ftime < 10.0f ? ftime : 10.0f;

  Sphere sphere(arStartLocation, fwidth);
  SweptShape<Sphere> movingSphere(sphere, moveVector);
  Capsule movementCapsule(arStartLocation, moveVector, fwidth + fCombatPathingStraightPathCheckDistance.uValue.f);
  float fminIntersectionMult = real_7f7fffff;

  ProcessLists *pprocessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
  for (unsigned int i = 0; i < pprocessLists->GetHighActorCount() + 1 && bresult; ++i) {
    NiPointer<Actor> spactor(i < pprocessLists->GetHighActorCount() ? ActorHandlePointer(pprocessLists->GetHighActor(i)).pActor : pPlayer_2);
    Actor *pother = spactor.m_pObject;
    if (pother && pother != apRef && !(*reinterpret_cast<ActorMethods **>(pother))->IsDead(pother, true)) {
      __declspec(align(16)) NiPoint3A actorVec;
      _mm_store_ps(&actorVec.x, _mm_sub_ps(_mm_load_ps(&pother->data.Location.x), _mm_load_ps(&apRef->data.Location.x)));
      if (Dot3(actorVec, moveVector) > 0.0f) {
        Sphere actorSphere(pother->data.Location, Actor_GetRadius(pother));
        if (CombatMathUtilities_CheckIntersection_Capsule_Sphere(movementCapsule, actorSphere)) {
          NiPoint3 anticipatedLocation;
          CalculateAnticipatedLocation(pother, ftime, anticipatedLocation);
          float fintersectionMult = -1.0f;
          SweptShape<Sphere> actorMovingSphere(actorSphere, anticipatedLocation - actorSphere.Center);
          if (CalculateIntersection(movingSphere, actorMovingSphere, fintersectionMult)) {
            fminIntersectionMult = fminIntersectionMult < fintersectionMult ? fminIntersectionMult : fintersectionMult;
            bresult = afMinDistance >= 0.0f && fintersectionMult * fdistance >= afMinDistance;
          }
        }
      }
    }
  }

  if (bresult) {
    ObstacleClosure functor = {movingSphere, fminIntersectionMult, bresult, afMinDistance, fdistance};
    BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager->ForEach(functor);
  }

  if (bresult && fminIntersectionMult < real_7f7fffff)
    arEndLocation = Scale3(moveVector, fminIntersectionMult) + arStartLocation;
  return bresult;
}
}   // namespace ns_CombatUtilities_CheckStraightPathObstacles
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410b9320  game/ai/combat/CombatUtilities.cpp:1625
namespace ns_CalculateAnticipatedPathLocationAndDirection {
// src: PDB 1.10.155 (the function's name, parameter and local names; class, member, method and parameter names,
//      layouts; NiPoint3::ZERO and DEG_1)


// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};


// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion)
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

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};



// src: PDB 1.10.155 (base, virtual slots 0-12, QClassType)
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3&) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3&, NiPoint3&) const;

    // IMovementQueryPathFollowing::TypeString (src: PDB 1.10.155), the name the interface is registered under, which
    // the shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryPathFollowing_TypeString;

inline const BSFixedString& IMovementQueryPathFollowing::QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}


// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
};

// src: PDB 1.10.155 (GetMount, QMovementControllerNPC, GetLookAtTarget, GetActorRotation)
class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>&) const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool GetLookAtTarget(NiPoint3& arPoint) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
};

// src: PDB 1.10.155 (names and parameter names)
namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arActorRotation, NiPoint3& arVector);
    void ApplyActorRotationInverse(const NiPoint3& arActorRotation, NiPoint3& arVector);
}

// src: PDB 1.10.155 (name and parameter names)
float GetAngleDelta(float afStartAngle, float afTargetAngle);

// src: PDB 1.10.155 (NiAbs and its parameter), as the game's copy of it (0x1400dab70) is
inline float NiAbs(float fValue)
{
    return fabs(fValue);
}

// src: f4decomp symbol map
extern SettingT<INISettingCollection> fBackPedalAngle;

// NiPoint3::ZERO and DEG_1 (src: PDB 1.10.155), read through their placeholders since the shared map does not name
// them here.
extern const NiPoint3 NiPoint3_ZERO;
extern const float DEG_1_CombatUtilities;

// src: PC_PDB_2019 0x1410b91a0 (function name, parameter name); src: PDB 1.10.155 (local name)
// The actor that moves for this one: its mount while it rides, else itself.
static Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? spmount : apActor;
}

// CalculateAnticipatedPathLocationAndDirection (src: PDB 1.10.155; file-static in the original, which the shared map
// does not name). Where the actor is expected to be after afTime along the path it follows, and the direction it
// moves in: asks the path-following interface of the moving actor (its mount while it rides). When the actor looks
// at a target more than the back-pedal angle away from that direction, the direction is reversed. A rider's location
// is the mount's, moved by the rider's offset from the mount, and the direction is turned from the mount's rotation
// to the rider's.
bool CalculateAnticipatedPathLocationAndDirection(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3& arDirection)
{
    bool bResult = false;
    Actor* pActor = GetControllingActor(apActor);
    if (pActor && pActor->QMovementControllerNPC().GetPtr())
    {
        IMovementQueryPathFollowing* pPathFollowing =
            pActor->QMovementControllerNPC()->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing && pPathFollowing->CalculateAnticipatedLocationAndDirection(afTime, arLocation, arDirection))
        {
            NiPoint3 lookAtTarget = NiPoint3_ZERO;
            if (pActor->GetLookAtTarget(lookAtTarget) && (arDirection.x != 0.0f || arDirection.y != 0.0f))
            {
                NiPoint3 vec = lookAtTarget - arLocation;
                float fdirectionAngle = arDirection.GetZAngleFromVector();
                float flookAngle = fdirectionAngle;
                if (vec.x != 0.0f || vec.y != 0.0f)
                    flookAngle = vec.GetUnclampedZAngleFromVector();
                arDirection *= NiAbs(GetAngleDelta(flookAngle, fdirectionAngle)) > fBackPedalAngle.uValue.f * DEG_1_CombatUtilities
                                   ? -1.0f
                                   : 1.0f;
            }

            if (apActor != pActor)
            {
                arLocation += apActor->data.Location - pActor->data.Location;
                NiPoint3 actorRotation;
                ActorUtils::ApplyActorRotationInverse(pActor->GetActorRotation(actorRotation), arDirection);
                ActorUtils::ApplyActorRotation(apActor->GetActorRotation(actorRotation), arDirection);
            }

            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CalculateAnticipatedPathLocationAndDirection

// @f4 0x1410b9b60  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_303410dd_lambda_45b2f58a {

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* GetCurrentProcess() const {
        struct ProcessField { AIProcess* pCurrentProcess; };
        return reinterpret_cast<const ProcessField*>(
            reinterpret_cast<const char*>(this) + 0x300)->pCurrentProcess;
    }
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&);
    static bool IsActorUsingUnarmed(Actor*);
    static float CalculateItemAccurateRange(Actor&, TESObjectREFR*, const BGSObjectInstance&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct OffensiveItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};

struct AccurateItemRange {
    Actor& actor;
    TESObjectREFR*& target;
    float operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::CalculateItemAccurateRange(actor, target, item, 0);
    }
};

struct AccurateAttackRangeVisitor {
    const OffensiveItemFilter& item;
    const AccurateItemRange& range;
    float& result;
};

namespace BSContainer { enum ForEachResult { Continue, Stop }; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor&) const;
};

typedef BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess*);
extern "C" const EquippedItems* AIProcess_GetEquippedItemArray(AIProcess*);

template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor*, TESObjectREFR*, const ItemFunctor&, const RangeFunctor&);

// src: PC_PDB_2019 0x1410b9b60
template<>
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const OffensiveItemFilter& arItemFunctor,
                          const AccurateItemRange& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->GetCurrentProcess()) {
        AIProcess* process = apActor->GetCurrentProcess();
        {
            AccurateAttackRangeVisitor visitor = { arItemFunctor, arRangeFunctor, frange };
            BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
            if (const EquippedItems* items = AIProcess_GetEquippedItemArray(process))
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace ns_CalculateActorRange_lambda_303410dd_lambda_45b2f58a

// @f4 0x1410b9df0  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a {
class AIProcess;
class TESObjectWEAP : public TESForm {
public:
    signed char WeaponType() const {
        return reinterpret_cast<const signed char*>(this)[0x2cf];
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatRange {
public:
    float minimum;
    float maximum;
};

class CombatUtilities {
public:
    static bool IsActorUsingUnarmed(Actor*);
    static void CalculateItemRanges(Actor*, const BGSObjectInstance&, CombatRange&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct MeleeItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return item.object->cFormType == 43 &&
            static_cast<unsigned>(static_cast<TESObjectWEAP*>(item.object)->WeaponType() + 1) <= 7;
    }
};

struct MeleeRangeFunctor {
    Actor*& actor;

    float operator()(const BGSObjectInstance& item) const {
        Actor* currentActor = actor;
        CombatRange range;
        range.minimum = 0.0f;
        range.maximum = 0.0f;
        CombatUtilities::CalculateItemRanges(currentActor, item, range, 0);
        return range.maximum;
    }
};

struct EquippedRangeVisitor {
    const MeleeItemFilter& filter;
    const MeleeRangeFunctor& calculate;
    float& range;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void ForEach(const EquippedRangeVisitor&);
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray();
};

// src: PC_PDB_2019 0x1410b9df0
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const MeleeItemFilter& arItemFunctor,
                          const MeleeRangeFunctor& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->CurrentProcess()) {
        AIProcess* process = apActor->CurrentProcess();
        {
            EquippedRangeVisitor visitor = {arItemFunctor, arRangeFunctor, frange};
            BSAutoLock<BSSpinLock> guard(process->AIProcess_GetEquippedItemArrayLock());
            if (auto items = process->AIProcess_GetEquippedItemArray())
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace ns_CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a

// @f4 0x1410ba080  game/ai/combat/CombatUtilities.cpp:3213
namespace ns_CalculateActorRange_lambda_563a82c3_lambda_ba5e8452 {
class AIProcess;
class TESObjectWEAP : public TESForm {
public:
    signed char WeaponType() const {
        return reinterpret_cast<const signed char*>(this)[0x2cf];
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatRange {
public:
    float minimum;
    float maximum;
};

class CombatUtilities {
public:
    static bool IsActorUsingUnarmed(Actor*);
    static void CalculateItemRanges(Actor*, const BGSObjectInstance&, CombatRange&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

// src: reasoned name; this instance's item test: any weapon whose type is not 8.
struct WeaponItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return item.object->cFormType == 43 &&
            static_cast<TESObjectWEAP*>(item.object)->WeaponType() != 8;
    }
};

struct WeaponRangeFunctor {
    Actor*& actor;

    float operator()(const BGSObjectInstance& item) const {
        Actor* currentActor = actor;
        CombatRange range;
        range.minimum = 0.0f;
        range.maximum = 0.0f;
        CombatUtilities::CalculateItemRanges(currentActor, item, range, 0);
        return range.maximum;
    }
};

struct EquippedRangeVisitor {
    const WeaponItemFilter& filter;
    const WeaponRangeFunctor& calculate;
    float& range;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void ForEach(const EquippedRangeVisitor&);
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray();
};

// src: PC_PDB_2019 0x1410ba080 (the CalculateActorRange instance with this filter; sibling 0x1410b9df0 is the melee one)
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const WeaponItemFilter& arItemFunctor,
                          const WeaponRangeFunctor& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->CurrentProcess()) {
        AIProcess* process = apActor->CurrentProcess();
        {
            EquippedRangeVisitor visitor = {arItemFunctor, arRangeFunctor, frange};
            BSAutoLock<BSSpinLock> guard(process->GetEquippedItemArrayLock());
            if (auto items = process->GetEquippedItemArray())
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace ns_CalculateActorRange_lambda_563a82c3_lambda_ba5e8452
