// Functions of game/magic/ActiveEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSoundHandle.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"

// @f4 0x140c50190  game/magic/ActiveEffect.cpp:403

struct BSHandleRefObject;
struct BSHandleRefObject_vtbl
{
    void (*Destructor)(BSHandleRefObject* self);
    void (*DeleteThis)(BSHandleRefObject* self);
};

// Reference-counted base of every handle-managed reference.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    BSHandleRefObject_vtbl* vtbl;
    volatile long m_uiRefCount;
};

struct TESObjectREFR
{
    void* vtbl;
    char unk08[0x18];
    BSHandleRefObject handleRefObject;
};

struct Actor;
struct Actor_vtbl
{
    void* unk000[192];
    bool (*IsDead)(Actor* self, bool notEssential);  // src: reasoned
};

struct Actor
{
    Actor_vtbl* vtbl;
    char unk08[0x18];
    BSHandleRefObject handleRefObject;
};

template <class T> struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            BSHandleRefObject* refObject = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
                refObject->vtbl->DeleteThis(refObject);
        }
    }
};

struct BSPointerHandle
{
    unsigned int iBits;
};


struct IKeywordFormBase
{
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const = 0;
};

struct BGSKeywordForm : IKeywordFormBase
{
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const;  // src: PC_PDB_2019 0x140141320
};

// The form part of a magic item; its virtual functions before IsFood are not used here.
struct MagicItemForm
{
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual bool IsFood() const;  // src: reasoned

    char unk08[0x78];
};

struct MagicItem : MagicItemForm, BGSKeywordForm
{
    virtual bool HasKeyword(BGSKeyword* keyword, void* context) const;  // src: PC_PDB_2019 0x140079130
};


struct EffectSetting
{
    char unk00[0x10];
    unsigned int iFormFlags;  // src: PDB 1.10.155
    char unk14[0x5C];
    unsigned int iFlags;  // src: PDB 1.10.155
    char unk74[0x7C];
    int eCastingType;  // src: reasoned
    char unkF4[0x64];
    BGSPerk* pPerk;  // src: PDB 1.10.155
};

struct EffectItem
{
    char unk00[0x10];
    EffectSetting* pEffectSetting;  // src: PDB 1.10.155
};

struct MagicTarget;
struct MagicTarget_vtbl
{
    void* unk00[2];
    TESObjectREFR* (*GetTargetStatsObject)(MagicTarget* self);  // src: PDB 1.10.155
};

struct MagicTarget
{
    MagicTarget_vtbl* vtbl;
};

inline bool TestBit(unsigned int flags, int bit)
{
    return ((flags >> bit) & 1) != 0;
}

inline bool IsBitClear(unsigned int flags, int bit)
{
    return !TestBit(flags, bit);
}

struct ActiveEffect;
struct ActiveEffect_vtbl
{
    void* unk00[5];
    void (*Update)(ActiveEffect* self, float afSecondsElapsed);  // src: reasoned
    void* unk30;
    void (*EvaluateActiveStatus)(ActiveEffect* self, float afSecondsElapsed, bool abFirstUpdate);  // src: PDB 1.10.155
    void* unk40[11];
    bool (*CanDispel)(ActiveEffect* self);  // src: reasoned
    void* unkA0[2];
    void (*Start)(ActiveEffect* self);  // src: PDB 1.10.155
    void (*Finish)(ActiveEffect* self);  // src: reasoned
    bool (*CheckCanFinish)(ActiveEffect* self);  // src: reasoned
};

class NiNode;
class TESBoundObject;
struct ActiveEffect
{
    ActiveEffect_vtbl* vtbl;
    unsigned int refCount;
    char unk0C[0x24];
    BSSoundHandle PersistentSound;  // src: PDB 1.10.155
    BSPointerHandle hCaster;
    NiNode* spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    int eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;

    bool GetFlag(int bit) const { return TestBit(uiFlags, bit); }
    bool IsNotSuspended() const { return !GetFlag(15); }  // src: reasoned
protected:
    void UpdateEffect(float afSecondsElapsed);
};

struct BGSDefaultObjectManager
{
    char unk000[0xC30];
    BGSKeyword* expiredFeedbackKeyword;  // src: reasoned
    BGSKeyword* expiredFeedbackKeywordAlt;  // src: reasoned
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* handle, NiPointer<TESObjectREFR>* out);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle* handle, NiPointer<Actor>* out);
BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool MagicItem_IsLoading(MagicItem* spell);
void* TESObjectREFR_Get3D(TESObjectREFR* ref);
const BSPointerHandle* TESObjectREFR_GetHandle(void* ref, BSPointerHandle* result);
void TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(NiPointer<TESObjectREFR>* caster, NiPointer<TESObjectREFR>* target, unsigned short id, bool applied);
void ActiveEffect_StopHitEffects(ActiveEffect* effect);
bool ActiveEffect_IsExpired(ActiveEffect* effect);
bool ActiveEffect_InRange(ActiveEffect* effect, Actor* caster);
void ActiveEffect_StartSound(ActiveEffect* effect);
void ActiveEffect_StartHitEffects(ActiveEffect* effect);
unsigned short ActiveEffect_FindNextUniqueID(ActiveEffect* effect);
Actor* MagicTarget_GetTargetAsActor(MagicTarget* target);
void Actor_AddTemporaryPerk(Actor* actor, BGSPerk* perk);
void Actor_RemoveTemporaryPerk(Actor* actor, BGSPerk* perk);
bool Actor_IsCasting(Actor* actor, MagicItem* spell);
void PlayerCharacter_RequestSpellExpiredFeedback(MagicItem* spell);
void BSSoundHandle_Stop(BSSoundHandle* sound);
bool BSSoundHandle_IsValid(BSSoundHandle* sound);

extern float fMagicConcentrationNotCasterMaintainedTimer_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;

static inline bool HasSpellKeyword(BGSKeyword* kw, const BGSKeywordForm& form)
{
    return form.HasKeyword(kw, 0);
}

// src: PC_PDB_2019 0x140c50190
void ActiveEffect::UpdateEffect(float afSecondsElapsed)
{
    ActiveEffect* effect = this;
    BSPointerHandle casterHandle = effect->hCaster;
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&casterHandle, &spcaster);
    Actor* casterActor = spcaster.m_pObject;
    if (casterActor && effect->GetFlag(13) &&
        (!Actor_IsCasting(casterActor, effect->pSpell) || !ActiveEffect_InRange(effect, casterActor)))
    {
        effect->uiFlags |= 0x40000;
    }

    if (!effect->GetFlag(31))
        effect->vtbl->EvaluateActiveStatus(effect, afSecondsElapsed, afSecondsElapsed == 0.0f);

    if (!effect->GetFlag(18))
    {
        MagicTarget* target = effect->pTarget;
        MagicItem* spell = effect->pSpell;
        TESObjectREFR* targetRef;
        Actor* targetActor;
        if (target)
        {
            targetRef = target->vtbl->GetTargetStatsObject(target);
            targetActor = MagicTarget_GetTargetAsActor(target);
        }
        else
        {
            targetRef = 0;
            targetActor = 0;
        }

        if (!effect->GetFlag(16) && !effect->GetFlag(17) && effect->IsNotSuspended())
        {
            bool delayed;
            if (targetRef && !TESObjectREFR_Get3D(targetRef))
            {
                effect->uiFlags |= 0x20;
                delayed = true;
            }
            else
            {
                delayed = false;
                ActiveEffect_StartSound(effect);
            }
            effect->vtbl->Start(effect);
            if (!effect->GetFlag(18) && !effect->GetFlag(17))
            {
                if (!effect->GetFlag(0) && !TestBit(effect->pEffect->pEffectSetting->iFlags, 27) &&
                    !spell->IsFood())
                {
                    if (delayed || MagicItem_IsLoading(effect->pSpell))
                        effect->uiFlags |= 0x40;
                    else if (!effect->GetFlag(6))
                        ActiveEffect_StartHitEffects(effect);
                }
                effect->uiFlags |= 0x10000;
                if (targetActor)
                {
                    BGSPerk* perk = effect->pEffect->pEffectSetting->pPerk;
                    if (perk)
                        Actor_AddTemporaryPerk(targetActor, perk);
                }
            }

            EffectSetting* setting = effect->pEffect->pEffectSetting;
            if (targetActor && setting && TestBit(setting->iFormFlags, 22))
            {
                effect->usUniqueID = ActiveEffect_FindNextUniqueID(effect);
                if (effect->usUniqueID)
                {
                    BSPointerHandle applyCasterHandle = effect->hCaster;
                    BSPointerHandle targetHandle;
                    const BSPointerHandle* targetHandlePtr = TESObjectREFR_GetHandle(targetActor, &targetHandle);
                    NiPointer<TESObjectREFR> applyTarget;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandlePtr, &applyTarget);
                    NiPointer<TESObjectREFR> applyCaster;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&applyCasterHandle, &applyCaster);
                    TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(&applyCaster, &applyTarget, effect->usUniqueID, true);
                }
            }
        }

        unsigned int flags = effect->uiFlags;
        if (!TestBit(flags, 18))
        {
            float duration = effect->fDuration;
            if (duration > 0.0f && !TestBit(flags, 14) && !TestBit(flags, 8) &&
                effect->fElapsedSeconds + afSecondsElapsed > duration)
            {
                afSecondsElapsed = duration - effect->fElapsedSeconds;
                if (afSecondsElapsed < 0.0f)
                    afSecondsElapsed = 0.0f;
                effect->fElapsedSeconds = duration;
            }
            else
            {
                effect->fElapsedSeconds = afSecondsElapsed + effect->fElapsedSeconds;
            }

            if (IsBitClear(flags, 15))
            {
                bool restartHitEffects = TestBit(flags, 6);
                bool restartSound = TestBit(flags, 5);
                if ((restartHitEffects || restartSound) && (!targetRef || TESObjectREFR_Get3D(targetRef)))
                {
                    if (restartHitEffects)
                    {
                        ActiveEffect_StartHitEffects(effect);
                        effect->uiFlags &= ~0x40u;
                    }
                    if (restartSound)
                    {
                        ActiveEffect_StartSound(effect);
                        effect->uiFlags &= ~0x20u;
                    }
                }
                effect->vtbl->Update(effect, afSecondsElapsed);
            }

            if (!effect->GetFlag(18))
            {
                EffectSetting* effectSetting = effect->pEffect->pEffectSetting;
                bool expired;
                if (effectSetting->eCastingType == 2 && !effect->GetFlag(13) && effect->fDuration == 0.0f)
                    expired = effect->fElapsedSeconds >= fMagicConcentrationNotCasterMaintainedTimer_uValue_str;
                else if (effect->GetFlag(14) || effect->GetFlag(8))
                    expired = false;
                else
                    expired = TestBit(effectSetting->iFlags, 9) || effect->fElapsedSeconds >= effect->fDuration;

                if (expired || (targetActor && targetActor->vtbl->IsDead(targetActor, true) &&
                                effect->vtbl->CanDispel(effect)))
                    effect->uiFlags |= 0x40000;
                else
                    effect->uiFlags &= ~0x40000u;
            }
        }
    }

    if (effect->GetFlag(16) && (effect->GetFlag(18) || !effect->IsNotSuspended()) && !effect->GetFlag(17))
    {
        if (effect->vtbl->CheckCanFinish(effect))
        {
            Actor* targetActor = effect->pTarget ? MagicTarget_GetTargetAsActor(effect->pTarget) : 0;
            if (targetActor)
            {
                BGSPerk* perk = effect->pEffect->pEffectSetting->pPerk;
                if (perk)
                    Actor_RemoveTemporaryPerk(targetActor, perk);
            }
            effect->vtbl->Finish(effect);
            effect->uiFlags |= 0x20000;
            ActiveEffect_StopHitEffects(effect);
            if (BSSoundHandle_IsValid(&effect->PersistentSound))
                BSSoundHandle_Stop(&effect->PersistentSound);

            if (targetActor && targetActor == TESObjectREFR_pPlayerRefr && effect->fDuration > 0.0f && ActiveEffect_IsExpired(effect) &&
                effect->pSpell)
            {
                MagicItem* spell = effect->pSpell;
                __assume(spell != 0);
                if (HasSpellKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->expiredFeedbackKeyword, *spell))
                {
                    PlayerCharacter_RequestSpellExpiredFeedback(effect->pSpell);
                }
                else
                {
                    MagicItem* spell2 = effect->pSpell;
                    __assume(spell2 != 0);
                    if (HasSpellKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->expiredFeedbackKeywordAlt, *spell2))
                        PlayerCharacter_RequestSpellExpiredFeedback(effect->pSpell);
                }
            }

            if (effect->usUniqueID != 0 && targetActor)
            {
                BSPointerHandle removeCasterHandle = effect->hCaster;
                BSPointerHandle targetHandle;
                const BSPointerHandle* targetHandlePtr = TESObjectREFR_GetHandle(targetActor, &targetHandle);
                NiPointer<TESObjectREFR> removeTarget;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandlePtr, &removeTarget);
                NiPointer<TESObjectREFR> removeCaster;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&removeCasterHandle, &removeCaster);
                TESObjectREFR_Events_SendActiveEffectApplyRemoveEvent(&removeCaster, &removeTarget, effect->usUniqueID, false);
            }
        }
        else
        {
            effect->uiFlags &= ~0x40000u;
        }
    }
}
