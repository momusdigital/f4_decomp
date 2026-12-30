// Functions of game/ai/combat/AimModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "NiPoint2.h"
#include "IMovementInterface.h"

// @f4 0x1408422f0  game/ai/combat/AimModel.cpp:103
namespace ns_AimModel_Update {

// src: reasoned name (the zero point the recoil diminish spring pulls toward)
extern const NiPoint2 NiPoint2_ZERO;

namespace BSSpring
{
    // src: PC_PDB_2019 BSSpring::SpringState<NiPoint2> (size 0x14)
    template <class T>
    struct SpringState
    {
        T Position;              // 0x00
        T Velocity;              // 0x08
        float fSpringConstant;   // 0x10

        void Simulate(float afDeltaTime, const T& aTarget);
    };
}

// src: PC_PDB_2019 BGSAimModel::Data (size 0x40); field names: reasoned names (offsets from the reads below)
class BGSAimModel
{
public:
    struct Data
    {
        float fAimModelMinConeDegrees;              // 0x00
        float fAimModelMaxConeDegrees;              // 0x04
        float fAimModelConeIncreasePerShot;         // 0x08
        float fAimModelConeDecreasePerSec;          // 0x0c
        uint32_t uiAimModelConeDecreaseDelayMs;     // 0x10
        float fAimModelConeSneakMultiplier;         // 0x14
        float fAimModelRecoilDiminishSpringForce;   // 0x18
        float fAimModelRecoilDiminishSightsMult;    // 0x1c
        float fAimModelRecoilMaxDegPerShot;         // 0x20
        float fAimModelRecoilMinDegPerShot;         // 0x24
        float fAimModelRecoilHipMult;               // 0x28
        uint32_t uiAimModelRecoilShotsForRunaway;   // 0x2c
        float fAimModelRecoilArcDeg;                // 0x30
        float fAimModelRecoilArcRotateDeg;          // 0x34
        float fAimModelConeIronSightsMultiplier;    // 0x38
        float fAimModelBaseStability;               // 0x3c
    };
};

// src: reasoned names (the two sighted gun states)
enum GUN_STATE
{
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRE_SIGHTED = 8
};

// src: PC_PDB_2019 IMovementState (bspathfinding/imovementstate.h, size 0x8); DoGetSprinting is slot 31 and the
// movement speed getter slot 5, as the calls below read them


struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
protected:
    virtual float DoGetMovementSpeed() const = 0;   // slot 5 (+0x28)
public:
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
protected:
    virtual bool DoGetSprinting() const = 0;   // slot 31 (+0xf8)
public:
    virtual void unresolved_vfunc_32();

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool GetSprinting() const { return DoGetSprinting(); }
    float NormalizeSpeed(float afSpeed) const;
};

// src: PC_PDB_2019 ActorState (game/ai/actorstate.h, size 0x10)
class ActorState : public IMovementState
{
public:
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>(nGunState); }

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;   // 0xc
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

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: reasoned name (the player character)
extern Actor* TESObjectREFR_pPlayerRefr;

extern SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult;
extern SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs;
extern SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs;
extern SettingT<GameSettingCollection> fAimModelRecoilSpringForce;

// src: PC_PDB_2019 AimModel (size 0xa0)
class AimModel
{
public:
    void Update(float afDeltaSec);

    BGSAimModel::Data AimModelData;                          // 0x00
    BSSpring::SpringState<NiPoint2> RecoilSpring;            // 0x40
    BSSpring::SpringState<NiPoint2> RecoilDiminishSpring;    // 0x54
    NiPoint2 TargetRecoilRad;                                // 0x68
    NiPoint2 CurrentRecoilRad;                               // 0x70
    NiPoint2 PrevRecoilRad;                                  // 0x78
    NiPoint2 PreShotAimRad;                                  // 0x80
    Actor& rActor;                                           // 0x88
    float fFireConeSize;                                     // 0x90
    float fLastShotDeltaMs;                                  // 0x94
    unsigned int uiContinuousShots;                          // 0x98
};

// src: PC_PDB_2019 0x1408422f0
void AimModel::Update(float afDeltaSec)
{
    fLastShotDeltaMs += afDeltaSec * 1000.0f;
    if (fLastShotDeltaMs > static_cast<float>(AimModelData.uiAimModelConeDecreaseDelayMs))
    {
        float fNewCone = fFireConeSize - afDeltaSec * AimModelData.fAimModelConeDecreasePerSec;
        if (fNewCone < 0.0f)
            fNewCone = 0.0f;
        fFireConeSize = fNewCone;
    }

    float fMovementCone;
    if (rActor.GetSprinting())
    {
        fMovementCone = 1.0f;
    }
    else
    {
        fMovementCone = rActor.NormalizeSpeed(rActor.GetMovementSpeed()) * 0.5f;
        if (fMovementCone > 1.0f)
            fMovementCone = 1.0f;
        else if (fMovementCone < 0.0f)
            fMovementCone = 0.0f;
    }

    if (&rActor == TESObjectREFR_pPlayerRefr)
    {
        if (rActor.GetGunState() == GUN_STATE_SIGHTED || rActor.GetGunState() == GUN_STATE_FIRE_SIGHTED)
            fMovementCone *= fAimModelPlayerMovementIronSightsConeMult.uValue.f;
    }

    fFireConeSize = fMovementCone > fFireConeSize ? fMovementCone : fFireConeSize;

    if (fLastShotDeltaMs > static_cast<float>(uAimModelContinuousShotBreakMs.uValue.u))
        uiContinuousShots = 0;

    if (fLastShotDeltaMs > static_cast<float>(uAimModelRecoilDecreaseDelayMs.uValue.u))
    {
        float fSightsMult = 1.0f;
        if (rActor.GetGunState() == GUN_STATE_SIGHTED || rActor.GetGunState() == GUN_STATE_FIRE_SIGHTED)
            fSightsMult = AimModelData.fAimModelRecoilDiminishSightsMult;
        RecoilDiminishSpring.fSpringConstant = AimModelData.fAimModelRecoilDiminishSpringForce * fSightsMult;
        RecoilDiminishSpring.Position = TargetRecoilRad;
        RecoilDiminishSpring.Simulate(afDeltaSec, NiPoint2_ZERO);
        TargetRecoilRad = RecoilDiminishSpring.Position;
    }

    // Q14: the spring constant is set before the position (statement order; the game loads the setting first)
    RecoilSpring.fSpringConstant = fAimModelRecoilSpringForce.uValue.f;
    RecoilSpring.Position = CurrentRecoilRad;
    RecoilSpring.Simulate(afDeltaSec, TargetRecoilRad);
    CurrentRecoilRad = RecoilSpring.Position;
}
}   // namespace ns_AimModel_Update

// @f4 0x140842f90  game/ai/combat/AimModel.cpp:248
namespace ns_AimModel_ApplyAimAdjust {
class NiPoint2 {
public:
  float x, y;
  float SqrLength() const { return x * x + y * y; }
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
};


class Actor {
public:
  float GetLooking() const;
  virtual void V000();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void V005();
  virtual void V006();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void V050();
  virtual void V051();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void V076();
  virtual void V077();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void V112();
  virtual void V113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void V139();
  virtual void V140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void V161();
  virtual void V162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void V179();
  virtual void V180();
  virtual void V181();
  virtual void V182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual float GetAimHeading() const;
};
class PlayerCharacter : public Actor {};

extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;

template <class T> inline T Clamp(T v, T lo, T hi) { return v > hi ? hi : (v < lo ? lo : v); }

class AimModel {
public:
  char AimModelData[0x40];
  char RecoilSpring[0x14];
  char RecoilDiminishSpring[0x14];
  NiPoint2 TargetRecoilRad;
  NiPoint2 CurrentRecoilRad;
  NiPoint2 PrevRecoilRad;
  NiPoint2 PreShotAimRad;
  Actor &rActor;
  float fFireConeSize;
  float fLastShotDeltaMs;
  unsigned int uiContinuousShots;

  void ApplyAimAdjust(NiPoint2 &arRecoilEulerRad);
};

// src: PC_PDB_2019 0x140842f90
void AimModel::ApplyAimAdjust(NiPoint2 &arRecoilEulerRad) {
  arRecoilEulerRad = CurrentRecoilRad - PrevRecoilRad;
  if (&rActor == TESObjectREFR_pPlayerRefr) {
    float pitch = -pPlayer_2->GetLooking();
    float heading = pPlayer_2->GetAimHeading();
    float currentSq = CurrentRecoilRad.SqrLength();
    float targetSq = TargetRecoilRad.SqrLength();
    if (currentSq < 0.0001f && targetSq < 0.0001f) {
      PreShotAimRad.x = heading;
      PreShotAimRad.y = pitch;
    } else if (targetSq < currentSq) {
      NiPoint2 delta;
      delta.x = heading - PreShotAimRad.x;
      delta.y = pitch - PreShotAimRad.y;
      float rx = TargetRecoilRad.x > 0.0f ? Clamp(delta.x / TargetRecoilRad.x, 0.0f, 1.0f) : 0.0f;
      float ry = TargetRecoilRad.y > 0.0f ? Clamp(delta.y / TargetRecoilRad.y, 0.0f, 1.0f) : 0.0f;
      TargetRecoilRad.x *= rx;
      TargetRecoilRad.y *= ry;
      CurrentRecoilRad.x *= rx;
      CurrentRecoilRad.y *= ry;
    }
  }
  PrevRecoilRad = CurrentRecoilRad;
}
}   // namespace ns_AimModel_ApplyAimAdjust
