// src: PC_PDB_2019 0x140c68790
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "MagicTarget.h"
#include <intrin.h>

class EffectItem;
class MagicItem;
class TESBoundObject;
class Projectile;

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

float EffectItem_GetMagnitude(const EffectItem* apEffect);                       // EffectItem::GetMagnitude
int EffectItem_GetArea(const EffectItem* apEffect);                         // EffectItem::GetArea
float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR* apRef, const NiPoint3& arPoint); // TESObjectREFR::GetDistanceSqFromPoint
bool Actor_GetGhost(const Actor* apActor);                              // Actor::GetGhost
void MagicTarget_IPostCreationModification_dtor(void* apThis);                                      // MagicTarget::IPostCreationModification::~IPostCreationModification
extern NiPoint3 NiPoint3_ZERO;                                         // NiPoint3::ZERO
extern void* MagicCaster_PostCreationCallback_vftable;                                            // MagicCaster::PostCreationCallback vftable

struct REFRVirtuals
{
    virtual void vf_0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf_5();
    virtual void vf_6();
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
    virtual void vf_50();
    virtual void vf_51();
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
    virtual void vf_76();
    virtual void vf_77();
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
    virtual void vf_112();
    virtual void vf_113();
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
    virtual MagicTarget* GetMagicTarget();   // slot 125 (+0x3e8)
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
    virtual void vf_139();
    virtual void* GetCurrentProcess();       // slot 140 (+0x460)
};

template<class T> class LocalNiPointer
{
public:
    LocalNiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    ~LocalNiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class MagicCaster
{
public:
    struct FindTargetsInAreaFunctor;
    struct PostCreationCallback
    {
        PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult, bool abAdjust, bool abTargetLoc, const NiPoint3& arLocation, Projectile* apProjectile)
            : pVTable(&MagicCaster_PostCreationCallback_vftable), rCaster(arCaster), pEffectItem(apEffectItem), pDominantEffect(apDominantEffect), pProjectile(apProjectile), fEffectivenessMult(afEffectivenessMult), rLocation(arLocation), bLoadCast(abLoadCast), bAdjustOnlyHostileEffectiveness(abAdjust), bTargetLocationEffectAppliedToCaster(abTargetLoc), bApplied(false), bApplied2(false)
        {
            pCasterActor = arCaster.GetCasterAsActor();
        }
        ~PostCreationCallback() { MagicTarget_IPostCreationModification_dtor(this); }
        void* pVTable;                  // 0x0
        MagicCaster& rCaster;           // 0x8
        EffectItem* pEffectItem;        // 0x10
        EffectItem* pDominantEffect;    // 0x18
        Actor* pCasterActor;            // 0x20
        Projectile* pProjectile;        // 0x28
        float fEffectivenessMult;       // 0x30
        const NiPoint3& rLocation;      // 0x38
        bool bLoadCast;                 // 0x40
        bool bAdjustOnlyHostileEffectiveness;      // 0x41
        bool bTargetLocationEffectAppliedToCaster; // 0x42
        bool bApplied;                  // 0x43
        bool bApplied2;                 // 0x44
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor();        // slot 13 (+0x68)
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual unsigned int GetCastingSource();  // slot 22 (+0xb0)
    virtual bool GetIsDualCasting();          // slot 23 (+0xb8)

    bool CheckWillKill(TESObjectREFR* apTarget, MagicItem* apSpell);
    void ExplodeActor(Actor* apActor, NiPoint3 aLocation, EffectItem* apEffectItem);

    unsigned char pad_0008[0x34];
    float fCurrentMagnitude;   // 0x3c
};

struct MagicTarget::AddTargetData
{
    Actor* pCaster;                 // 0x0
    MagicItem* pSpell;              // 0x8
    EffectItem* pEffectItem;        // 0x10
    TESBoundObject* pSource;        // 0x18
    MagicCaster::PostCreationCallback* pCallback;   // 0x20
    void* pExtra;                   // 0x28
    NiPoint3 kExplosionLocation;    // 0x30
    float fMagnitude;               // 0x3c
    unsigned int eCastingSource;    // 0x40
    bool bAreaTarget;               // 0x44
    bool bDualCast;                 // 0x45
};

struct MagicCaster::FindTargetsInAreaFunctor
{
    BSContainer::ForEachResult operator()(TESObjectREFR* apObject);

    MagicCaster& rCaster;           // 0
    MagicTarget* pTarget;           // 8
    EffectItem* pEffectItem;        // 16
    EffectItem* pDominantEffect;    // 24
    MagicItem* pSpell;              // 32
    TESBoundObject* pSource;        // 40
    Actor* pActorCaster;            // 48
    float fEffectivenessMult;       // 56
    const NiPoint3& rLocation;      // 64
    float fAreaSq;                  // 72
    Projectile* pProjectile;        // 80
    unsigned int uiTargetCount;     // 88
    bool bLoadCast;                 // 92
    bool bAdjustOnlyHostileEffectiveness;      // 93
    bool bTargetLocationEffectAppliedToCaster; // 94
    bool bSkipAreaCheck;            // 95
    bool bProjectileCollision;      // 96
};

BSContainer::ForEachResult MagicCaster::FindTargetsInAreaFunctor::operator()(TESObjectREFR* apObject)
{
    LocalNiPointer<Actor> spActor(apObject->cFormType == 0x41 ? static_cast<Actor*>(apObject) : 0);
    MagicTarget* pMagicTarget = reinterpret_cast<REFRVirtuals*>(apObject)->GetMagicTarget();
    bool bIsCaster = spActor && spActor == pActorCaster;
    if (pMagicTarget && !bIsCaster && pMagicTarget != pTarget)
    {
        if (!spActor || (reinterpret_cast<REFRVirtuals*>(static_cast<Actor*>(spActor))->GetCurrentProcess() && !Actor_GetGhost(spActor)))
        {
            if (bSkipAreaCheck || !(TESObjectREFR_GetDistanceSqFromPoint(apObject, rLocation) > fAreaSq))
            {
                float fMagnitude = EffectItem_GetMagnitude(pEffectItem);
                if (rCaster.fCurrentMagnitude != 0.0f)
                    fMagnitude = rCaster.fCurrentMagnitude;
                MagicCaster::PostCreationCallback callback(rCaster, bLoadCast, pEffectItem, pDominantEffect, fEffectivenessMult, bAdjustOnlyHostileEffectiveness, bTargetLocationEffectAppliedToCaster, rLocation, pProjectile);
                TESBoundObject* pSourceLocal = pSource;
                EffectItem* pEffectLocal = pEffectItem;
                MagicItem* pSpellLocal = pSpell;
                unsigned int eSource = rCaster.GetCastingSource();
                MagicTarget::AddTargetData data;
                data.pCaster = pActorCaster;
                data.eCastingSource = eSource;
                data.kExplosionLocation = NiPoint3_ZERO;
                data.pSpell = pSpellLocal;
                data.fMagnitude = fMagnitude;
                data.pEffectItem = pEffectLocal;
                data.pSource = pSourceLocal;
                data.pExtra = 0;
                data.bAreaTarget = true;
                data.bDualCast = false;
                data.pCallback = &callback;
                data.kExplosionLocation = rLocation;
                data.bDualCast = rCaster.GetIsDualCasting();
                if (pMagicTarget->AddTarget(data))
                    ++uiTargetCount;
                if (EffectItem_GetArea(pEffectItem) > 0 && rCaster.CheckWillKill(apObject, pSpell) && spActor)
                    rCaster.ExplodeActor(spActor, spActor->data.Location, pEffectItem);
            }
        }
    }
    return BSContainer::kContinue;
}
