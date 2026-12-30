// Functions of shared/ai/BGSProcedureUseMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14070d8a0  shared/ai/BGSProcedureUseMagic.cpp:617
// A point (NiPoint3).
struct NiPoint3A {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    NiPoint3A& operator-=(const NiPoint3A& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};

// A reference: form flags at +0x10 (bit 11: deleted), its type at +0x1A and its position at +0xD0; slot 192 (vtable
// offset 0x600) says whether it is dead, slot 199 (vtable offset 0x638) gives its heading.
class Actor {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk050();
    virtual void Unk051();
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
    virtual void Unk076();
    virtual void Unk077();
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
    virtual void Unk112();
    virtual void Unk113();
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
    virtual void Unk139();
    virtual void Unk140();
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
    virtual void Unk161();
    virtual void Unk162();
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
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool unk);   // 192
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float GetHeading();       // 199

    char unk08[0x08];       // 08
    uint32_t iFormFlags;         // 10
    char unk14[0x06];       // 14
    uint8_t cFormType;       // 1A
    char unk1B[0xB5];       // 1B
    NiPoint3A data_Location;     // D0
};

// The search result: its state at +0x10.
struct D8A0Result {
    char unk00[0x10];   // 00
    uint32_t state;     // 10
};

// What the visitor captures: the searching actor, the actor to skip, the squared range and the result.
struct D8A0Capture {
    Actor* self;          // 00
    Actor** skip;         // 08
    float* rangeSquared;    // 10
    D8A0Result* result;     // 18
};

extern float TWOPI_BGSProcedureUseMagic;  // two pi
extern float DEG_TO_RAD_BGSProcedureUseMagic;  // degrees to radians
extern float fAIAimBlockedToleranceDegrees_uValue_str;  // the facing angle setting (degrees)

float NiPoint3_GetZAngleFromVector(const NiPoint3A* direction);  // the heading of a direction

// Whether a bit is set.
inline bool D8A0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// The reference as an actor (form type 0x41), or NULL.
inline Actor* D8A0AsActor(Actor* ref)
{
    return ref->cFormType == 0x41 ? ref : NULL;
}

// Wraps an angle difference into [-pi, pi].
__forceinline float D8A0WrapAngle(float angle)
{
    if (angle != 0.0f) {
        if (angle < 0.0f) {
            if (angle > -3.14159265f) {
                angle = -angle;
            } else {
                angle += TWOPI_BGSProcedureUseMagic;
            }
        } else if (angle > 3.14159265f) {
            angle = TWOPI_BGSProcedureUseMagic - angle;
        }
    }
    return angle;
}

// src: reasoned name (a visitor that looks for an actor in front; the real name is not known yet).
// For a live, undeleted actor other than the searcher and the skipped one, within range: when it lies within the
// facing angle of the searcher's heading, marks the result found (state 2) and stops the visit (returns 0, else 1).
uint32_t BGSProcedureUseMagic_lambda_3dd6173c_operator_call(D8A0Capture* capture, Actor* arRef)
{
    uint32_t keepGoing = 1;
    Actor* actor = D8A0AsActor(arRef);
    if (actor && actor != capture->self && actor != *capture->skip && !D8A0Bit(actor->iFormFlags, 11) &&
        !actor->IsDead(false)) {
        NiPoint3A toDetectedActor = actor->data_Location;
        toDetectedActor -= capture->self->data_Location;
        if (!(toDetectedActor.x * toDetectedActor.x + toDetectedActor.y * toDetectedActor.y + toDetectedActor.z * toDetectedActor.z >= *capture->rangeSquared)) {
            if (toDetectedActor.x != 0.0f || toDetectedActor.y != 0.0f) {
                const float heading = NiPoint3_GetZAngleFromVector(&toDetectedActor);
                const float angle = fabsf(D8A0WrapAngle(heading - capture->self->GetHeading()));
                if (angle < DEG_TO_RAD_BGSProcedureUseMagic * fAIAimBlockedToleranceDegrees_uValue_str) {
                    capture->result->state = 2;
                    keepGoing = 0;
                }
            }
        }
    }
    return keepGoing;
}
