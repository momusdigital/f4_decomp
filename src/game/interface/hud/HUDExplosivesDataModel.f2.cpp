// Functions of game/interface/hud/HUDExplosivesDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "NiPoint3A.h"
#include "shared/ArrayEqualFunctor.h"

// @f4 0x140a30ef0  game/interface/hud/HUDExplosivesDataModel.cpp:74
namespace ns_HUDExplosivesDataModel_lambda_e0dea8c4_operator_call {

class BGSExplosion
{
public:
    float GetRadius() const { return *(const float*)(this + 0x128); }
};

class BGSProjectile;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot028();
    virtual void Slot030();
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
    virtual void Slot190();
    virtual void Slot198();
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
    virtual void Slot260();
    virtual void Slot268();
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
    virtual void Slot380();
    virtual void Slot388();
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
    virtual void Slot458();
    virtual void Slot460();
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
    virtual void Slot508();
    virtual void Slot510();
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
    virtual void Slot598();
    virtual void Slot5A0();
    virtual void Slot5A8();
    virtual void Slot5B0();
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
    virtual void IsMissileProjectile();
    virtual bool IsProjectile() const;
    virtual void IsFlameProjectile();
    virtual void IsBeamProjectile();
    virtual void IsFogProjectile();
    virtual void IsBarrierProjectile();
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D();
    virtual void UpdateImpl();
    virtual void ProcessImpacts();
    virtual void Update3D();
    virtual bool IsLiveGrenade() const;
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
public:
    BGSProjectile* GetProjectileBase() const;

    enum
    {
        kFlagBit_Destroyed = 9,
        kFlagBit_Disarmed = 25
    };

    const NiPoint3A& GetLocation() const { return *(const NiPoint3A*)((const char*)this + 0xd0); }
    float GetExplosionTimer() const { return *(const float*)((const char*)this + 0x230); }
    unsigned __int64 GetFlags() const { return *(const unsigned __int64*)((const char*)this + 0x260); }
    bool IsDestroyed() const { return ((unsigned char)(GetFlags() >> kFlagBit_Destroyed) & 1) != 0; }
    bool IsDisarmed() const { return ((unsigned char)(GetFlags() >> kFlagBit_Disarmed) & 1) != 0; }
};

class BGSProjectile
{
public:
    BGSExplosion* GetExplosion() const { return *(BGSExplosion* const*)(this + 0xe8); }
};

enum ExplosiveIndicatorType
{
    EIT_Explosive,
    EIT_Mine,
    EIT_Grenade
};

unsigned int BSTArray_Add_HUDExplosiveIndicatorData(void* arData, ExplosiveIndicatorType aeType, float afDistanceSquared, float afHeading);

enum ForEachResult
{
    kStop,
    kContinue
};

extern const float real_7f7fffff;

// Adds a HUD indicator for each live explosive near the player.  src: reasoned (lambda in the HUD explosives data model)
struct ExplosiveIndicatorCollector
{
    const NiPoint3A& kPlayerPos;
    const float& fExtraRadius;
    const float& fPlayerHeading;
    void* kIndicators;

    ForEachResult operator()(TESObjectREFR* const& apRef) const;
};

ForEachResult ExplosiveIndicatorCollector::operator()(TESObjectREFR* const& apRef) const
{
    if (!apRef || !apRef->IsProjectile())
        return kContinue;
    const Projectile* pProjectile = static_cast<const Projectile*>(apRef);
    if (pProjectile->IsDestroyed() || pProjectile->IsDisarmed())
        return kContinue;

    float fTimer = pProjectile->GetProjectileBase()->GetExplosion() == 0 ? 0.0f : pProjectile->GetExplosionTimer();
    if (!(fTimer > 0.0f) || fTimer >= real_7f7fffff)
        return kContinue;

    __m128 kDelta = _mm_sub_ps(_mm_load_ps(&pProjectile->GetLocation().x), _mm_load_ps(&kPlayerPos.x));
    float fX = kDelta.m128_f32[0];
    float fY = kDelta.m128_f32[1];
    float fZ = kDelta.m128_f32[2];
    float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
    float fRadius = pProjectile->GetProjectileBase()->GetExplosion()->GetRadius() + fExtraRadius;
    if (fDistanceSquared > fRadius * fRadius)
        return kContinue;

    float fHeading = 0.0f;
    if (fDistanceSquared != 0.0f)
        fHeading = -atan2f(fY, fX) - fPlayerHeading;
    BSTArray_Add_HUDExplosiveIndicatorData(kIndicators, pProjectile->IsLiveGrenade() ? EIT_Grenade : EIT_Explosive, fDistanceSquared, fHeading);
    return kContinue;
}
}   // namespace ns_HUDExplosivesDataModel_lambda_e0dea8c4_operator_call

// @f4 0x140a316d0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_HUDExplosiveIndicatorData {
// src: PDB 1.10.155 - 12-byte element, the middle float is the sort key.
struct HUDExplosiveIndicatorData
{
    float IndicatorType;
    float key;
    float AngleToPlayer;
};

struct ExplosiveIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace BSTArrayInternal
{
    void SwapElements(void* first, void* second, void* temp, unsigned int elementSize);
}

unsigned int ArrayPartitionRecursive_HUDExplosiveIndicatorData(ExplosiveIndicatorArray& arArray, const void* arFunctor,
                           unsigned int aiLowIndex, unsigned int aiHighIndex) // src: PC_PDB_2019 0x140a316d0
{
    (void)arFunctor;
    unsigned int low = aiLowIndex;
    const size_t pivotOffset = (size_t)low * sizeof(HUDExplosiveIndicatorData);
    HUDExplosiveIndicatorData* initialBuffer = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
    unsigned int high = aiHighIndex;
    unsigned char temp[12];

    while (low < high)
    {
        HUDExplosiveIndicatorData* current = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
        float* initialKeys = reinterpret_cast<float*>(reinterpret_cast<char*>(initialBuffer) + pivotOffset);
        float pivot = initialKeys[1];

        while (low < high)
        {
            const float upperKey = current[high].key;
            if (upperKey < pivot || upperKey == pivot)
                break;
            --high;
        }

        while (low < high && (current[low].key < pivot || current[low].key == pivot))
            ++low;

        if (low >= high)
            break;

        BSTArrayInternal::SwapElements(&current[low], &current[high], temp, 12u);
    }

    HUDExplosiveIndicatorData* finalBuffer = static_cast<HUDExplosiveIndicatorData*>(arArray.data);
    BSTArrayInternal::SwapElements(
        reinterpret_cast<char*>(finalBuffer) + pivotOffset,
        &finalBuffer[high], temp, 12u);
    return high;
}
}   // namespace ns_ArrayPartitionRecursive_HUDExplosiveIndicatorData

// @f4 0x140a318f0  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_HUDExplosiveIndicatorData {
struct HUDExplosiveIndicatorData {
    unsigned handle;
    float angle;
    float distance;

    bool operator==(const HUDExplosiveIndicatorData& other) const {
        return handle == other.handle && angle == other.angle && distance == other.distance;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};


template <class T, class Compare, class A, class B>
bool CompareArrays(const BSTArray<T, A>&, const BSTArray<T, B>&, const Compare&);

template <>
// src: PC_PDB_2019 0x140a318f0
bool CompareArrays(const BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arArray,
                   const BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arOtherArray,
                   const ArrayEqualFunctor<HUDExplosiveIndicatorData, HUDExplosiveIndicatorData>& arFunctor)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}
}   // namespace ns_CompareArrays_HUDExplosiveIndicatorData
