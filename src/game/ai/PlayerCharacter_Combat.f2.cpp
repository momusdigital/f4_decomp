// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "NiPoint3A.h"
#include "AIProcess.h"
#include "Actor.h"
#include "NiPointer.h"
#include "types/NiCamera.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x140efc210  game/ai/PlayerCharacter_Combat.cpp:533
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateGunBlocked {
#define NIPOINT3_SPECIAL_MEMBERS



class PlayerCharacter;

class NiRefObject {
public:
    virtual void slot0();
    virtual void DeleteThis();
    unsigned m_uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    char pad[0x20];
    NiRefObject refObj;
    char pad2[0xd0 - 0x20 - sizeof(NiRefObject)];
    NiPoint3 location;
};

extern void Actor_GetAimVector(PlayerCharacter const *self, class NiPoint3 & arAimVector);
extern void NiCamera_ViewPointToRay(NiCamera const *self, float fVx, float fVy, class NiPoint3 & kOrigin, class NiPoint3 & kDir);
extern float CalculatePickHitFraction(class NiPoint3 const & arLocation, class NiPoint3 const & arVector, bool abProjectileLOS);
extern bool Actor_IsPointInAimCone(PlayerCharacter const *self, class NiPoint3 const & arPoint, float afFOV);
extern float TESObjectREFR_GetDistanceSqFromReference(PlayerCharacter const *self, TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool Actor_ChangeGunState(PlayerCharacter *self, int aeGunState);
extern void PlayCoverSound(bool abEnteringCover);

struct SmartPtr;
__declspec(noalias) bool ResolveHandle(const unsigned *, SmartPtr &);
struct SmartPtr {
    TESObjectREFR *p;
    __forceinline SmartPtr(const unsigned *ahHandle) : p(0) { ResolveHandle(ahHandle, *this); }
};

struct CamHolder {
    char pad[0x140];
    NiCamera *camera;
};
extern CamHolder *Main_spWorldRoot;
struct Flag40 {
    char pad[0x40];
    int value;
};
extern Flag40 *BSTSingletonSDMBase_pinstanceS_VATS;
struct DialogueData {
    char pad[0x14];
    unsigned handle;
    char pad2[0x4c - 0x18];
    bool active;
};
extern DialogueData *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern float fPlayerCoverGunBlockedDistance_uValue_str;
extern float real_3f800000;
extern float fPlayerDialogueGunDownAimConeAngle_uValue_str;
extern float DEG_1_PlayerCharacter_Combat;
extern const float fPlayerDialogueGunDownDistance_uValue_str;
extern float fPlayerCoverGunDownDelayTime_uValue_str;
extern float fPlayerCoverGunUpDelayTime_uValue_str;

struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    float peekTimer;
    float updateTimer;
    float blockedTimer;
    int peekState;
    bool gunBlocked;
};

class IAnimationGraphManagerHolder {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16();
    virtual bool GetVar(unsigned id, bool *out);
};

struct ActorStateFlags2 {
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

class PlayerCharacter {
public:
    virtual void slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot005();
    virtual void slot006();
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
    virtual void slot050();
    virtual void slot051();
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
    virtual void slot076();
    virtual void slot077();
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
    virtual void slot112();
    virtual void slot113();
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
    virtual void slot139();
    virtual void slot140();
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
    virtual void slot161();
    virtual void slot162();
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
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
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
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual float GetCurrentEyeLevel();
    char pad0[0x48 - 8];
    IAnimationGraphManagerHolder holder;
    char pad0b[0xd0 - 0x48 - sizeof(void*)];
    NiPoint3A location;
    char pad1[0x134 - 0xe0];
    ActorStateFlags2 state2;
    char pad2[0x698 - 0x138];
    PlayerCoverData CoverData;
    void UpdateGunBlocked(float afUpdateTime);
    NiPoint3 GetCoverPos(float z) const;
};
extern PlayerCharacter *pPlayer_2;
inline NiPoint3 PlayerCharacter::GetCoverPos(float z) const {
        const NiPoint3 &s = CoverData.peekState ? CoverData.peekLocation : CoverData.coverLocation;
        return NiPoint3(s.x, s.y, z - pPlayer_2->location.z + s.z);
}

__forceinline bool IsWithin(TESObjectREFR *ref, float r) {
    return TESObjectREFR_GetDistanceSqFromReference(pPlayer_2, ref, false, false, true) < r * r;
}

// src: PC_PDB_2019 0x140efc210
void PlayerCharacter::UpdateGunBlocked(float afUpdateTime) {
    NiPoint3 location, vector;
    float range = fPlayerCoverGunBlockedDistance_uValue_str;
    if (BSTSingletonSDMBase_pinstanceS_VATS->value) {
        Actor_GetAimVector(pPlayer_2, vector);
        location = pPlayer_2->location;
        location.z += pPlayer_2->GetCurrentEyeLevel();
    } else {
        NiCamera_ViewPointToRay(Main_spWorldRoot->camera, 0.0f, 0.0f, location, vector);
        PlayerCharacter *pc = pPlayer_2;
        location.z = pc->GetCurrentEyeLevel() + pc->location.z;
    }
    vector.x *= range;
    vector.y *= range;
    vector.z *= range;
    location = CoverData.peekTimer >= 0.0f ? GetCoverPos(location.z)
        : location;
    bool bgunDown = !(CalculatePickHitFraction(location, vector, true) >= real_3f800000);
    if (!bgunDown && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->active) {
        unsigned hRef = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->handle;
        SmartPtr spdialogueRef(&hRef);
        TESObjectREFR *ref = spdialogueRef.p;
        bgunDown = ref && Actor_IsPointInAimCone(pPlayer_2, ref->location, DEG_1_PlayerCharacter_Combat * fPlayerDialogueGunDownAimConeAngle_uValue_str) &&
                   IsWithin(ref, fPlayerDialogueGunDownDistance_uValue_str);
        if (ref)
            ref->refObj.DecRefCount();
    }
    float t = bgunDown == CoverData.gunBlocked ? afUpdateTime + CoverData.blockedTimer : 0.0f;
    CoverData.gunBlocked = bgunDown;
    CoverData.blockedTimer = t;
    bool var = false;
    const ActorStateFlags2 &st = state2;
    if (st.nGunState != 6 && st.nGunState != 8) {
        if (holder.GetVar(0x18, &var) && CoverData.gunBlocked != var) {
            float thresh = CoverData.gunBlocked ? fPlayerCoverGunDownDelayTime_uValue_str : fPlayerCoverGunUpDelayTime_uValue_str;
            if (CoverData.blockedTimer >= thresh || afUpdateTime == 0.0f) {
                Actor_ChangeGunState(this, CoverData.gunBlocked ? 2 : 0);
                PlayCoverSound(!CoverData.gunBlocked);
            }
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateGunBlocked
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140efc560  game/ai/PlayerCharacter_Combat.cpp:568
namespace ns_PlayerCharacter_CanEnterIronSights {
class ActorStance {
public:
    bool a, b, c;
    ActorStance(bool x, bool y, bool z) : a(x), b(y), c(z) {}
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 Cross(const NiPoint3 &o) const { return NiPoint3(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float len = Length();
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv; y *= inv; z *= inv;
            return len;
        }
        x = 0.0f; y = 0.0f; z = 0.0f;
        return 0.0f;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    __m128 Load() const { return _mm_load_ps(&x); }
};

extern NiPoint3 NiPoint3_UNIT_Z;
extern NiPoint3 NiPoint3_ZERO;
extern SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance;
extern SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount;
extern SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount;
extern SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck;

class PlayerCharacter;
extern bool PlayerCharacter_CanUseCover(PlayerCharacter const *self);
extern void PlayerCharacter_UpdateGunBlocked(PlayerCharacter *self, float afUpdateTime);
extern void GetLineOfFireData(float afDistance, class NiPoint3 & arLocation, class NiPoint3 & arVector);
extern float Actor_GetStanceEyeLevel(PlayerCharacter const *self, class ActorStance const & arStance);
extern float CalculatePickHitFraction(class NiPoint3 const & arLocation, class NiPoint3 const & arVector, bool abProjectileLOS);
extern bool AIProcess_IsInCombatFurniture(AIProcess const *self);

struct GlobalFlags {
    char pad[0x8a];
    bool flag;
};
extern GlobalFlags *BSTSingletonSDMBase_pinstanceS_PlayerControls;

struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    float peekTimer;
    float updateTimer;
    float blockedTimer;
    int peekState;
    bool gunBlocked;
};

class PlayerCharacter {
public:
    virtual void slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot005();
    virtual void slot006();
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
    virtual void slot050();
    virtual void slot051();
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
    virtual void slot076();
    virtual void slot077();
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
    virtual void slot112();
    virtual void slot113();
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
    virtual void slot139();
    virtual void slot140();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();
    char pad0[0xd0 - 8];
    NiPoint3A location;
    char pad1[0x134 - 0xe0];
    unsigned stateFlags;
    char pad2[0x300 - 0x138];
    AIProcess *currentProcess;
    char pad3[0x698 - 0x308];
    PlayerCoverData CoverData;
    bool CanEnterIronSights();
};

// src: PC_PDB_2019 0x140efc560
bool PlayerCharacter::CanEnterIronSights() {
    bool bResult = true;
    if (PlayerCharacter_CanUseCover(this)) {
        PlayerCharacter_UpdateGunBlocked(this, 0.0f);
        if (CoverData.gunBlocked) {
            NiPoint3 location, vector;
            GetLineOfFireData(fPlayerCoverPeekLOFDistance.uValue.f, location, vector);
            NiPoint3 sideways = vector.Cross(NiPoint3_UNIT_Z);
            sideways.Unitize();
            CoverData.peekState = 0;
            if ((stateFlags & 0x3800) == 0x800) {
                ActorStance stance(false, true, false);
                if (CalculatePickHitFraction(NiPoint3(location.x, location.y, Actor_GetStanceEyeLevel(this, stance) + this->location.z), vector, true) >= 1.0f)
                    CoverData.peekState = 1;
            }
            unsigned count = CoverData.peekState == 1 ? iPlayerCoverPeekOverIntervalCount.uValue.u : iPlayerCoverPeekIntervalCount.uValue.u;
            NiPoint3A offset(0.0f, 0.0f, fPlayerCoverMoveHeightCheck.uValue.f);
            __m128 sum = _mm_add_ps(this->location.Load(), offset.Load());
            NiPoint3 checkMovementLocation(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
            float buffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float total = (float)count * fPlayerCoverPeekIntervalDistance.uValue.f + buffer;
            float leftMax = CalculatePickHitFraction(checkMovementLocation, sideways * total, false) * total - buffer;
            float rightBuffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float rightMax = CalculatePickHitFraction(checkMovementLocation, -sideways * total, false) * total - rightBuffer;
            NiPoint3 far = NiPoint3_ZERO;
            for (unsigned i = 1; i <= count; ++i) {
                if (CoverData.peekState > 1)
                    break;
                float dist = (float)i * fPlayerCoverPeekIntervalDistance.uValue.f;
                NiPoint3 step = sideways * dist;
                far = sideways * (fPlayerCoverPeekBufferDistance.uValue.f + dist);
                if (!(dist > leftMax) && CalculatePickHitFraction(location + step, vector, true) >= 1.0f &&
                    CalculatePickHitFraction(location + far, vector, true) >= 1.0f) {
                    CoverData.peekState = 3;
                } else if (!(dist > rightMax) && CalculatePickHitFraction(location - step, vector, true) >= 1.0f &&
                           CalculatePickHitFraction(location - far, vector, true) >= 1.0f) {
                    CoverData.peekState = 2;
                }
            }
            if (CoverData.peekState != 0) {
                CoverData.coverLocation = this->location;
                CoverData.peekLocation = CoverData.peekState == 1 ? CoverData.coverLocation
                                       : CoverData.peekState == 3 ? far + CoverData.coverLocation
                                                                  : CoverData.coverLocation - far;
                CoverData.peekTimer = -FLT_MAX;
            } else {
                bResult = false;
            }
        }
    } else if (currentProcess && AIProcess_IsInCombatFurniture(currentProcess)) {
        if (Is3rdPersonVisible())
            bResult = false;
    }
    if (BSTSingletonSDMBase_pinstanceS_PlayerControls->flag)
        bResult = false;
    return bResult;
}
}   // namespace ns_PlayerCharacter_CanEnterIronSights

// @f4 0x140eff740  game/ai/PlayerCharacter_Combat.cpp:1085
namespace ns_PlayerCharacter_UpdateImageSpaceIronsights {

class ImageSpaceModifierInstance : public NiRefObject {
public:
    void SetPermanent() { flags |= 1; }

private:
    unsigned char modifierState[0x24 - sizeof(NiRefObject)];
    unsigned int flags;
};

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstance {
public:
    enum DepthOfFieldMode : int {};
    static ImageSpaceModifierInstanceDOF* Trigger(float, float, float, float, DepthOfFieldMode, float, float);

    unsigned char depthOfFieldState[0x68 - sizeof(ImageSpaceModifierInstance)];
    float strength;
};


class Actor {
protected:
    enum GunState { kGunRaised = 6, kGunRaisedAlternate = 8 };
    unsigned char actorData[0x134];
    unsigned int actorState;
};

class PlayerCharacter : public Actor {
public:
    void UpdateImageSpaceIronsights(float targetStrength);

private:
    unsigned char playerData[0xa20 - sizeof(Actor)];
    NiPointer<ImageSpaceModifierInstanceDOF> ironsightsModifier;
};

extern float fIronSightsDOFStrength_uValue_str;
extern float fIronSightsDOFRange_uValue_str;
extern ImageSpaceModifierInstanceDOF::DepthOfFieldMode iIronSightsDOFMode_uValue_str;
extern float appTimer_fDelta; // Frame time.
extern float fIronSightsDOFMaxDist_uValue_str; // Maximum strength.
extern float fIronSightsDOFRateOfChange_uValue_str; // Strength change rate.
extern float fIronSightsDOFMinMult_uValue_str; // Minimum transition factor.

// src: PC_PDB_2019 0x140eff740
void PlayerCharacter::UpdateImageSpaceIronsights(float afPickDistance)
{
    const unsigned int gunState = (actorState >> 14) & 0xf;
    const unsigned int raisedState = gunState - kGunRaised;
    if ((raisedState & ~(kGunRaisedAlternate - kGunRaised)) == 0) {
        if (!ironsightsModifier) {
            ironsightsModifier = ImageSpaceModifierInstanceDOF::Trigger(0.0f, fIronSightsDOFRange_uValue_str, 0.0f, 0.0f,
                                                                        iIronSightsDOFMode_uValue_str, fIronSightsDOFStrength_uValue_str, 0.0f);
            if (ironsightsModifier)
                ironsightsModifier->SetPermanent();
        }
        if (ironsightsModifier) {
            const float current = ironsightsModifier->strength;
            float elapsed = appTimer_fDelta;
            if (!(afPickDistance > current))
                elapsed = -elapsed;
            const float maximum = fIronSightsDOFMaxDist_uValue_str;
            elapsed *= fIronSightsDOFRateOfChange_uValue_str;
            const float scale = maximum > 0.0f ? maximum : 1.0f;
            const float minimum = fIronSightsDOFMinMult_uValue_str;
            float fraction = current / scale;
            if (minimum > fraction)
                fraction = minimum;
            fraction *= fraction;
            float remaining = fabsf(afPickDistance - current);
            const float lower = -remaining;
            const float step = (fraction + minimum) * elapsed;
            if (!(step > remaining)) {
                if (step < lower)
                    remaining = lower;
                else
                    remaining = step;
            }
            float strength = remaining + current;
            if (strength > maximum)
                strength = maximum;
            else if (strength < 0.0f)
                strength = 0.0f;
            ironsightsModifier->strength = strength;
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateImageSpaceIronsights

// @f4 0x140effb60  game/ai/PlayerCharacter_Combat.cpp:335
namespace ns_ShouldDisplayHUDMarker {
// src: PC_PDB_2019 0x140effb60

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor
{
    template <class T> T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    void* GetCurrentProcess()
    {
        typedef void* (*Query)(Actor*);
        return Field<Query*>(0)[0x460 / sizeof(Query)](this);
    }
    bool IsDead(bool notEssential)
    {
        typedef bool (*Query)(Actor*, bool);
        return Field<Query*>(0)[0x600 / sizeof(Query)](this, notEssential);
    }
    uint32_t GetLifeState() { return (Field<uint32_t>(0x130) >> 17) & 15; }
    NiRefObject& HandleCount() { return Field<NiRefObject>(0x20); }
};

struct ActorHandle
{
    ActorHandle(const ActorHandle& other) : bits(other.bits) {}
    uint32_t bits;
};

struct ActorPointer
{
    ActorPointer() : pActor(0) {}
    Actor* pActor;
};

extern Actor* pPlayer_2;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, ActorPointer& actor);
bool ActorUtils_IsReconScopeTarget(const Actor& actor);
const NiPoint3& Actor_GetLocationOnActor(Actor* actor);
bool Actor_IsInCombatWithActor(Actor* actor, Actor* target);

bool ShouldDisplayHUDMarker(ActorHandle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare)
{
    bool display = false;
    ActorPointer spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, spactor);
    Actor* actor = spactor.pActor;
    if (actor)
    {
        if (actor->GetCurrentProcess() && !actor->IsDead(false))
        {
            if (ActorUtils_IsReconScopeTarget(*actor))
            {
                display = true;
            }
            else if (actor->GetLifeState() != 3)
            {
                const NiPoint3& location = Actor_GetLocationOnActor(actor);
                const float dx = location.x - arPlayerPos.x;
                const float dy = location.y - arPlayerPos.y;
                const float dz = location.z - arPlayerPos.z;
                if (dx * dx + dy * dy + dz * dz < aCompassDistSquare && Actor_IsInCombatWithActor(actor, pPlayer_2))
                    display = true;
            }
        }
        actor->HandleCount().Release();
    }
    return display;
}
}   // namespace ns_ShouldDisplayHUDMarker

// @f4 0x140f012f0  game/ai/PlayerCharacter_Combat.cpp:249
namespace ns_PlayerEvaluateCombatFunctor_operator_call_Actor {
// src: PC_PDB_2019 0x140f012f0
// The player's combat evaluation functor: a live combatant that is close enough
// and can detect the player is added to the player's combat list.

extern void* pPlayer_2;
extern unsigned int hPlayer_2;
extern float AITimer_fTimer;
extern float fCombatActiveCombatantLastSeenTime_uValue_str;
extern float fCombatActiveCombatantAttackRangeDistance_uValue_str;

bool CombatUtilities_IsInAttackRange(const void* apActor, const void* apTarget, float afRange);
int Actor_RequestDetectionLevel(const void* apPlayer, void* apActor, int aePriority);
void PlayerCharacter_AddActorToPlayerCombatList(const void* apPlayer, void* apActor);

struct CombatValue
{
    char m_pad00[0x48];
    float fValue; // 0x48
};

struct CombatState
{
    char m_pad00[0x48];
    CombatValue* pValue; // 0x48
};

class Actor
{
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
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
    virtual void V50();
    virtual void V51();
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
    virtual void V76();
    virtual void V77();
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
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool IsInCombat();

    char m_pad08[0x320];
    CombatState* pState; // 0x328
    char m_pad330[0x50];
    unsigned int uiFormID; // 0x380
};

class PlayerEvaluateCombatFunctor
{
public:
    int iCount; // 0x00

    void operator()(Actor* apCombatant);
};

void PlayerEvaluateCombatFunctor::operator()(Actor* apCombatant)
{
    if (apCombatant->IsInCombat())
    {
        if (apCombatant->uiFormID == hPlayer_2)
        {
            unsigned int uiValue = *(const unsigned int*)&apCombatant->pState->pValue->fValue;

            float fDistance = AITimer_fTimer - *(const float*)&uiValue;
            if (fDistance < fCombatActiveCombatantLastSeenTime_uValue_str)
            {
                if (CombatUtilities_IsInAttackRange(apCombatant, pPlayer_2, fCombatActiveCombatantAttackRangeDistance_uValue_str))
                    ++iCount;
            }

            if (Actor_RequestDetectionLevel(pPlayer_2, apCombatant, DETECTION_PRIORITY_NORMAL) > 0)
                PlayerCharacter_AddActorToPlayerCombatList(pPlayer_2, apCombatant);
        }
    }
}
}   // namespace ns_PlayerEvaluateCombatFunctor_operator_call_Actor
