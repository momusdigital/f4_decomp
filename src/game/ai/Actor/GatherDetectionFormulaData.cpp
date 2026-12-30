#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "Setting.h"
#include <float.h>
#include "types/CombatGroup.h"
#include "types/BGSObjectVisibilityManager.h"
#include "types/PACKAGE_DATA.h"
#include "types/PlayerCoverData.h"
#include "enums/ACTOR_LOS_LOCATION.h"
#include "enums/DETECTION_FORMULA_TYPE.h"
#include "types/BGSEntryPoint.h"

enum RACE_SIZE : int;

struct DetectionFormulaData
{
    ACTOR_LOS_LOCATION eLOSLocation;
    float fTimeStamp;
    int iAmbush;
    RACE_SIZE iTargetRaceSize;
    int iTargetActionSound;
    float fLightLevel;
    float fModifiedLightLevel;
    float fVisualDetectionDistance;
    float fSoundDetectionDistance;
    float fPerception;
    float fBasePerception;
    float fBlindness;
    float fDeafness;
    float fTargetDistance;
    float fTargetAngle;
    float fTargetVerticalAngle;
    float fTargetAgility;
    float fTargetSneakSkill;
    float fTargetBaseStealth;
    float fTargetEquippedWeight;
    float fTargetMovementNoiseMult;
    float fTargetStealth;
    float fTargetVisibility;
    float fVisualDetectionLevel;
    float fSoundDetectionLevel;
    bool bLOS;
    bool b360LOS;
    bool bExterior;
    bool bAlert;
    bool bSleeping;
    bool bNightEye;
    bool bTargetMoving;
    bool bTargetRunning;
    bool bTargetSneaking;
    bool bTargetInvisible;
    bool bTargetInCover;
    bool bTargetObserved;
    bool bCombatTarget;
    bool bFlying;
};

extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakVisualCoverMod;
extern SettingT<GameSettingCollection> fDetectionViewCone;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceAngle;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult;
extern SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult;
extern SettingT<GameSettingCollection> fDetectionLOSDistanceAngle;
extern SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior;
extern SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior;
extern SettingT<GameSettingCollection> fDetectionCoverOffset;
extern SettingT<GameSettingCollection> fDetectionCoverVerticalOffset;
extern SettingT<GameSettingCollection> fDetectionCoverDistance;
extern SettingT<GameSettingCollection> fDetectionCoverVerticalHeight;
extern SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult;
extern SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult;
extern const float fDetectionDistanceHeightMult_uValue_str; // Height multiplier for detection distance
extern SettingT<GameSettingCollection> fDetectionObjectVisibilityMult;
extern SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset;
extern SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin;
extern SettingT<GameSettingCollection> iDetectionObjectVisibilityMax;
extern SettingT<GameSettingCollection> fDetectionNightEyeBonus;

class AiFormulas
{
  public:
    static bool GetInDetectionExterior(Actor* apActor);
    static float GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved);
};
class CombatAIFormulas
{
  public:
    static float Interpolate(float value, float minIn, float maxIn, float minOut, float maxOut);
};
class Sky
{
  public:
    static Sky* GetInstance();
    float GetVisibilityMult() const;
};
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern bool Actor_IsInActiveCombat(Actor const* self);
extern bool AIProcess_IsActorInsideAmbushArea(AIProcess* self, class Actor* apActor, class Actor* apTarget);
extern float AIProcess_GetActorLightLevel(AIProcess const* self);
extern float Actor_GetCurrentHeight(Actor const* self);
extern void Actor_CalculateViewDelta_float(Actor const* self, class NiPoint3 const& arPoint, float afHeight,
                          float& arfHeadingDelta, float& arfLookingDelta);
extern ACTOR_LOS_LOCATION Actor_CalculateLOS(Actor* self, class Actor* apTarget, float afFOV);
extern bool Actor_IsOnMount(Actor const* self);
extern float Actor_CalcEquippedWeight(Actor* self);
extern bool Actor_IsRunning(Actor const* self);
extern bool ActorState_DoGetMoveModeBits(ActorState const* self, unsigned short asBits);
extern float Actor_CalculateHeadingDelta(Actor const* self, class NiPoint3 const& arPoint);
// The entry selector is passed as a 32-bit integer before the variable arguments.
extern bool BGSEntryPoint_HandleEntryPoint(int entryPoint, class Actor* actor, ...);
extern unsigned int BGSObjectVisibilityManager_CalculateVisibilityCount(BGSObjectVisibilityManager* self, class NiPoint3 const& arStart,
                                  class NiPoint3 const& arEnd, unsigned int auiMaxCount);
extern bool Actor_GetHostileToActor(Actor* self, class Actor* apActor);
extern bool CombatUtilities_CalculateExactLOS(class Actor* apAttacker, class TESObjectREFR* apTarget,
                          class NiPoint3 const& arAttackerLOSLocation,
                          class NiPoint3 const& arTargetLOSLocation, int aiCollisionLayer);
extern float Actor_CalculateViewDelta(Actor const* self, class NiPoint3 const& arPoint);
extern BGSObjectVisibilityManager& BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();

struct RACE_DATA
{
    float fHeight[2];
    NiPoint3 kWeight[2];
    int iFlags;
    float fAccelerate;
    float fDecelerate;
    RACE_SIZE eRaceSize;
};
class TESRace
{
  public:
    unsigned char raceFields[0x180];
    RACE_DATA Data;
};
class TESPackage
{
  public:
    unsigned char packageFields[0x20];
    PACKAGE_DATA PackData;
};
class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

#include "NiPointer.h"

template <class Handle> class BSPointerHandleManager
{
  public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// The handle result goes into the caller's storage before it is read.
extern ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle*, Actor*);
extern bool Actor_GetMount(const Actor*, NiPointer<Actor>&);
// The process returns the address of the handle written through its second argument.
extern RefHandle* AIProcess_GetCurrentFurniture(const AIProcess*, RefHandle*);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle&, NiPointer<TESObjectREFR>&);

// The controller returns an interface whose second slot queries speed.
class IMovementQueryDeltas
{
  public:
    virtual ~IMovementQueryDeltas();
    virtual float GetSpeed() const;
};
class MovementControllerNPC
{
  public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void slot2();
    virtual IMovementQueryDeltas* GetInterface(const void*);
};
class PlayerCharacter : public Actor
{
  public:
    unsigned char playerFields[0x698 - 0x490];
    PlayerCoverData CoverData;
};
// The sit state and keyword calls use slots 36 and 1 of their respective interfaces.
struct SitStateView
{
    void* slots[36];
    int (*GetSitSleepState)(const ActorState*);
};
struct KeywordView
{
    virtual ~KeywordView();
    virtual bool HasKeyword(const BGSKeyword*, const void*) const;
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
#define V8(n) V4(n##a) V4(n##b)
// The actor calls use primary slots 242, 254 and 275.
class ActorVirtuals : public Actor
{
  public:
    V8(74) V8(82) V8(90) V8(98) V8(106) V8(114) V8(122) V8(130)
    V8(138) V8(146) V8(154) V8(162) V8(170) V8(178) V8(186) V8(194)
    V8(202) V8(210) V8(218) V8(226) V8(234)
    virtual CombatGroup* GetCombatGroup() const;
    V8(243)
    virtual void slot251();
    virtual void slot252();
    virtual void slot253();
    virtual bool IsInCombat() const;
    V8(255) V8(263) V4(271)
    virtual NiPoint3 CalculateLOSLocation(int location) const;
};
#undef V4
#undef V8
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSKeyword* DetectWhileSleepingKeywordDO_SC_pForm;
extern PlayerCharacter* pPlayer_2;
extern const char IMovementQueryDeltas_TypeString;
extern const float DEG_1_Actor;
extern float DEG_90_Actor, DEG_180_Actor, DEG_360_Actor;

static __forceinline __m128 ToVector(const NiPoint3& point)
{
    // Only the three position components are used. The last lane is padding.
    __m128 offset;
    offset.m128_f32[0] = point.x;
    offset.m128_f32[1] = point.y;
    offset.m128_f32[2] = point.z;
    return offset;
}
static __forceinline bool IsInCone(const Actor& actor, const NiPoint3& pos, float angle)
{
    return Actor_CalculateViewDelta(&actor, pos) < angle * 0.5f;
}
static __forceinline bool InCoverArc(Actor& target, const Actor& actor)
{
    float angle = DEG_180_Actor;
    return Actor_CalculateHeadingDelta(&target, actor.data.Location) < angle * 0.5f;
}
static __forceinline bool IsFlying(const Actor& actor)
{
    return actor.nFlyState != 0 && actor.nFlyState != 5;
}
static __forceinline bool HasCombatFlag(const Actor& actor)
{
    // The combat state bit belongs to the packed flags word.
    return ((reinterpret_cast<const unsigned&>(actor.m_uFlags) >> 14) & 1) != 0;
}
static __forceinline bool IsMoving(const Actor& actor)
{
    MovementControllerNPC* controller = actor.spMovementController.pPtr;
    bool moving = false;
    if (controller)
    {
        IMovementQueryDeltas* speed = controller->GetInterface(&IMovementQueryDeltas_TypeString);
        if (!speed)
            return false;
        moving = speed->GetSpeed() >= 5.0f;
    }
    return moving;
}
static __forceinline float GetValue(const Actor& actor, ActorValueInfo* info)
{
    return actor.GetActorValue(*info);
}

// The formula selector arrives as the fourth 32-bit argument.
// src: PC_PDB_2019 0x140dcb920
bool GatherDetectionFormulaData(Actor &arActor, Actor &arTarget, DetectionFormulaData &arDetectionData,
                                int aeFormulaType)
{

    ActorVirtuals &actor = static_cast<ActorVirtuals &>(arActor);
    ActorVirtuals &target = static_cast<ActorVirtuals &>(arTarget);
    ActorHandle htarget;
    NiPointer<Actor> spmount;
    if (&arTarget && !(arTarget.m_uiRefCount & 0x3ff))
        htarget.iBits = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&htarget, &arTarget);
    ActorHandle targetHandle = htarget;
    Actor *observerMount = Actor_GetMount(&actor, spmount) ? static_cast<Actor *>(spmount) : &actor;
    Actor *targetMount = Actor_GetMount(&target, spmount) ? static_cast<Actor *>(spmount) : &target;
    CombatGroup *group = actor.GetCombatGroup();

    auto &bExterior = arDetectionData.bExterior;
    auto &iTargetRaceSize = arDetectionData.iTargetRaceSize;
    auto &bFlying = arDetectionData.bFlying;
    auto &bAlert = arDetectionData.bAlert;
    auto &bCombatTarget = arDetectionData.bCombatTarget;
    auto &bTargetObserved = arDetectionData.bTargetObserved;
    auto &fSoundDetectionDistance = arDetectionData.fSoundDetectionDistance;
    auto &fPerception = arDetectionData.fPerception;

    bExterior = AiFormulas::GetInDetectionExterior(&actor);
    iTargetRaceSize = target.pRace->Data.eRaceSize;
    bFlying = IsFlying(*observerMount) || IsFlying(*targetMount);
    bAlert = Actor_IsInActiveCombat(&actor);
    bCombatTarget = bAlert && targetHandle == actor.hCurrentCombatTarget;
    bTargetObserved = bCombatTarget && group && group->GetTargetObserved(&target);
    bool suspectedLocation = bCombatTarget && group && group->IsTargetLocationSuspected(target);
    float distance = AiFormulas::GetDetectionDistance(iTargetRaceSize, bExterior, bFlying, bTargetObserved);
    if (&target != TESObjectREFR_pPlayerRefr && actor.IsInCombat() && !HasCombatFlag(actor) &&
        !bCombatTarget)
        distance *= fDetectionCombatNonTargetDistanceMult.Float();
    arDetectionData.fVisualDetectionDistance = fSoundDetectionDistance = distance;
    fPerception = GetValue(actor, ActorValue::QInstance().pPERCEPTION);
    arDetectionData.fBlindness = GetValue(actor, ActorValue::QInstance().pBLINDNESS);
    arDetectionData.fDeafness =
        aeFormulaType == DETECTION_RANGE || aeFormulaType == DETECTION_VISUAL_RANGE ? 100.0f : GetValue(actor, ActorValue::QInstance().pDEAFNESS);
    const ActorState *state = &actor;
    arDetectionData.bSleeping =
        (*reinterpret_cast<const SitStateView *const *>(state))->GetSitSleepState(state) == 7;
    if (arDetectionData.bSleeping)
    {
        RefHandle furniture;
        const RefHandle &handle = *AIProcess_GetCurrentFurniture(actor.pCurrentProcess, &furniture);
        NiPointer<TESObjectREFR> spfurn;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spfurn);
        TESObjectREFR *furn = spfurn;
        arDetectionData.bSleeping =
            !furn || !reinterpret_cast<const KeywordView *>(static_cast<IKeywordFormBase *>(furn))
                          ->HasKeyword(DetectWhileSleepingKeywordDO_SC_pForm, 0);
    }
    if (!aeFormulaType)
    {
        const __m128 &delta =
            _mm_sub_ps(_mm_load_ps(&target.data.Location.x), _mm_load_ps(&actor.data.Location.x));
        float x = delta.m128_f32[0];
        float z = delta.m128_f32[2] * fDetectionDistanceHeightMult_uValue_str;
        float lengthSquared = x * x + delta.m128_f32[1] * delta.m128_f32[1] + z * z;
        arDetectionData.fTargetDistance =
            lengthSquared < arDetectionData.fVisualDetectionDistance * arDetectionData.fVisualDetectionDistance
                ? sqrtf(lengthSquared)
                : FLT_MAX;
    }
    bool suspected = &target == TESObjectREFR_pPlayerRefr && group && group->GetTargetSuspected(&target);
    bool result;
    if (arDetectionData.fTargetDistance < arDetectionData.fVisualDetectionDistance)
    {
        BGSObjectInstance actorInstance(&actor, 0);

        TESPackage *package = actor.pCurrentProcess->CurrentPackage.pPackage;
        arDetectionData.iAmbush = package && package->PackData.cPackType == 9
                                      ? (AIProcess_IsActorInsideAmbushArea(actor.pCurrentProcess, &actor, &target) ? 1 : 2)
                                      : 0;
        arDetectionData.fModifiedLightLevel = arDetectionData.fLightLevel =
            AIProcess_GetActorLightLevel(target.pCurrentProcess);
        if (!aeFormulaType)
        {
            Actor_CalculateViewDelta_float(&actor, target.data.Location, Actor_GetCurrentHeight(&target), arDetectionData.fTargetAngle,
                          arDetectionData.fTargetVerticalAngle);
            arDetectionData.fTargetAngle = fabsf(arDetectionData.fTargetAngle);
            float mult;
            if (!suspected && !arDetectionData.bCombatTarget)
            {
                float threshold = fDetectionLOSDistanceAngle.Float() * DEG_1_Actor;
                if (arDetectionData.fTargetAngle > threshold)
                    mult = CombatAIFormulas::Interpolate(arDetectionData.fTargetAngle, threshold, DEG_180_Actor, 1.0f,
                                         arDetectionData.bExterior ? fDetectionLOSDistanceMultExterior.Float()
                                                                   : fDetectionLOSDistanceMultInterior.Float());
                else
                    mult = 1.0f;
            }
            else
                mult = 1.0f;
            if (arDetectionData.fVisualDetectionDistance * mult >= arDetectionData.fTargetDistance)
            {
                arDetectionData.eLOSLocation = Actor_CalculateLOS(&actor, &target, DEG_360_Actor);
                arDetectionData.b360LOS = arDetectionData.eLOSLocation != ACTOR_LOS_LOCATION_NONE;
                arDetectionData.bLOS =
                    arDetectionData.b360LOS &&
                    arDetectionData.fTargetAngle < fDetectionViewCone.Float() * DEG_1_Actor * 0.5f;
            }
        }
        if (arDetectionData.fDeafness < 100.0f)
        {
            arDetectionData.fTargetEquippedWeight =
                Actor_IsOnMount(&target)
                    ? 0.0f
                    : (target.fEquippedWeight >= 0 ? target.fEquippedWeight : Actor_CalcEquippedWeight(&target));
            arDetectionData.iTargetActionSound = target.iActionValue;
            arDetectionData.fTargetMovementNoiseMult =
                GetValue(target, ActorValue::QInstance().pMOVEMENT_NOISE_MULT);
        }
        if (aeFormulaType != DETECTION_RANGE)
        {
            arDetectionData.bTargetMoving = IsMoving(*targetMount);
            arDetectionData.bTargetRunning = Actor_IsRunning(targetMount);
        }
        arDetectionData.bTargetSneaking = target.nStance == 1 &&
                                                  (!ActorState_DoGetMoveModeBits(&target, 0x400) || PowerArmor::QActorInPowerArmor(target)) &&
                                                  !Actor_IsOnMount(&target)
                                              ? true
                                              : false;
        arDetectionData.bTargetInvisible =
            (target.ucFlags & 2) && GetValue(target, ActorValue::QInstance().pINVISIBILITY) >= 100.0f;

        arDetectionData.bTargetInCover =
            ((target.nStance >= 2 && target.nStance <= 5) ||
             (&target == TESObjectREFR_pPlayerRefr &&
              (pPlayer_2->CoverData.ePeekState || pPlayer_2->CoverData.fPeekTimer >= 0))) &&
            InCoverArc(target, actor);
        arDetectionData.fTargetSneakSkill = GetValue(target, ActorValue::QInstance().pSNEAK);
        arDetectionData.fTargetAgility = GetValue(target, ActorValue::QInstance().pAGILITY);
        BGSEntryPoint_HandleEntryPoint(0x39, &target, &actorInstance, &arDetectionData.fTargetSneakSkill);
        float fresult = 0;
        BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::IGNORE_RUNNING_DURING_DETECTION, &target, &fresult);
        if (fresult != 0)
        {
            arDetectionData.bTargetRunning = false;
            arDetectionData.bTargetMoving =
                arDetectionData.bTargetSneaking ? false : arDetectionData.bTargetMoving;
        }
        arDetectionData.bNightEye = GetValue(actor, ActorValue::QInstance().pNIGHT_EYE_BONUS) > 0;
        arDetectionData.fModifiedLightLevel *=
            arDetectionData.bNightEye ? fDetectionNightEyeBonus.Float() : 1.0f;
        float maxLight = (float)iLightLevelMax.uValue.i;
        if (arDetectionData.fModifiedLightLevel > maxLight)
            arDetectionData.fModifiedLightLevel = maxLight;
        BGSEntryPoint_HandleEntryPoint(0x2f, &target, &actorInstance, &arDetectionData.fModifiedLightLevel);
        if (!arDetectionData.bTargetInvisible && (target.ucFlags & 2))
            arDetectionData.fTargetVisibility *=
                (100.0f - GetValue(target, ActorValue::QInstance().pINVISIBILITY)) * 0.01f;
        arDetectionData.fTargetVisibility *= Sky::GetInstance()->GetVisibilityMult();
        if (!Actor_IsInActiveCombat(&actor) || (HasCombatFlag(actor) && !suspectedLocation))
        {
            if (arDetectionData.bLOS && &target == TESObjectREFR_pPlayerRefr && (aeFormulaType == DETECTION_FORMULA || aeFormulaType == DETECTION_VISUAL_RANGE))
            {
                NiPoint3 actorEyeLocation = actor.CalculateLOSLocation(1);

                int count = (int)BGSObjectVisibilityManager_CalculateVisibilityCount(&BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance(), actorEyeLocation,
                                               target.CalculateLOSLocation(arDetectionData.eLOSLocation),
                                               iDetectionObjectVisibilityMax.uValue.i);
                float visibility;
                if (count > 0)
                {
                    visibility = fDetectionObjectVisibilityMult.Float() -
                                 (count - 1) * fDetectionObjectVisibilityMultOffset.Float();
                    visibility = visibility > fDetectionObjectVisibilityMultMin.Float()
                                     ? visibility
                                     : fDetectionObjectVisibilityMultMin.Float();
                }
                else
                    visibility = 1.0f;
                arDetectionData.fTargetVisibility *= visibility;
                if (!arDetectionData.bTargetInCover && arDetectionData.bTargetSneaking &&
                    (arDetectionData.bCombatTarget || Actor_GetHostileToActor(&actor, &target)))
                {
                    float height = target.CalculateLOSLocation(2).z - target.data.Location.z;
                    const __m128 offset = ToVector(NiPoint3(0, 0, height));

                    const __m128 &sum = _mm_add_ps(_mm_load_ps(&target.data.Location.x), offset);
                    const NiPoint3 center(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
                    NiPoint3 targetPerpVec = (center - actorEyeLocation).UnitCross(NiPoint3::UNIT_Z);
                    NiPoint3 targetLocationArray[3] = {
                        center + targetPerpVec * fDetectionCoverOffset.Float(),
                        center - targetPerpVec * fDetectionCoverOffset.Float(),
                        center - NiPoint3(0, 0, fDetectionCoverVerticalOffset.Float())};
                    NiPoint3 targetVecArray[3] = {actorEyeLocation - targetLocationArray[0],
                                                  actorEyeLocation - targetLocationArray[1],
                                                  actorEyeLocation - targetLocationArray[2]};
                    float scale = fDetectionCoverDistance.Float() / targetVecArray[0].Length();
                    if (!CombatUtilities_CalculateExactLOS(&target, &actor, targetLocationArray[0],
                                       targetLocationArray[0] + scale * targetVecArray[0], -1) ||
                        !CombatUtilities_CalculateExactLOS(&target, &actor, targetLocationArray[1],
                                       targetLocationArray[1] + scale * targetVecArray[1], -1) ||
                        (center.z - actorEyeLocation.z > fDetectionCoverVerticalHeight.Float() &&
                         !CombatUtilities_CalculateExactLOS(&target, &actor, targetLocationArray[2],
                                        targetLocationArray[2] + fDetectionCoverVerticalDistanceMult.Float() *
                                                                     (targetVecArray[2] * scale),
                                        -1)))
                        arDetectionData.bTargetInCover = true;
                }
            }
            arDetectionData.fTargetVisibility *=
                arDetectionData.bTargetInCover ? fSneakVisualCoverMod.Float() : 1.0f;
            if (aeFormulaType != DETECTION_RANGE)
            {
                float radiansPerDegree;
                float angle = fDetectionVisualDistanceAngle.Float() * DEG_1_Actor;
                if (arDetectionData.fTargetAngle > angle)
                {
                    float adjustment =
                        CombatAIFormulas::Interpolate(arDetectionData.fTargetAngle, angle, DEG_90_Actor, 1.0f,
                                      arDetectionData.bExterior ? fDetectionVisualDistanceMultExterior.Float()
                                                                : fDetectionVisualDistanceMultInterior.Float());
                    radiansPerDegree = DEG_1_Actor;
                    arDetectionData.fVisualDetectionDistance *= adjustment;
                }
                else
                    radiansPerDegree = DEG_1_Actor;
                if (&target == TESObjectREFR_pPlayerRefr && !arDetectionData.bFlying)
                {
                    float upDegrees = fDetectionVisualDistanceAngleUpMin.Float();
                    float downDegrees = fDetectionVisualDistanceAngleDownMin.Float();
                    if (arDetectionData.fTargetVerticalAngle > upDegrees * radiansPerDegree ||
                        arDetectionData.fTargetVerticalAngle < -(downDegrees * radiansPerDegree))
                    {
                        if (arDetectionData.fTargetVerticalAngle > 0)
                        {
                            float maxDegrees = fDetectionVisualDistanceAngleUpMax.Float();
                            arDetectionData.fVisualDetectionDistance *= CombatAIFormulas::Interpolate(
                                arDetectionData.fTargetVerticalAngle, upDegrees * radiansPerDegree,
                                maxDegrees * radiansPerDegree, 1.0f, fDetectionVisualDistanceUpMult.Float());
                        }
                        else
                        {
                            float maxDegrees = fDetectionVisualDistanceAngleDownMax.Float();
                            arDetectionData.fVisualDetectionDistance *= CombatAIFormulas::Interpolate(
                                arDetectionData.fTargetVerticalAngle, -(downDegrees * radiansPerDegree),
                                -(maxDegrees * radiansPerDegree), 1.0f,
                                fDetectionVisualDistanceDownMult.Float());
                        }
                    }
                }
            }
        }
        arDetectionData.fVisualDetectionDistance *= arDetectionData.fTargetVisibility;
        result = true;
    }
    else if (suspected)
    {
        arDetectionData.eLOSLocation = Actor_CalculateLOS(&actor, &target, DEG_360_Actor);
        arDetectionData.b360LOS = arDetectionData.eLOSLocation != ACTOR_LOS_LOCATION_NONE;
        arDetectionData.bLOS = arDetectionData.b360LOS && IsInCone(actor, target.data.Location,
                                                                   fDetectionViewCone.Float() * DEG_1_Actor);
        result = false;
    }
    else
        return false;
    return result;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

