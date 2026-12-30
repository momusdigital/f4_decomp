// Functions of shared/magic/IngredientItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140075ba0  shared/magic/IngredientItem.cpp:184
struct SkillUsageData {
    uint64_t pEffect;
    void* pSkill;
    float fMagnitude;
};

struct IngredientItem {
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void V05(); virtual void V06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V32(); virtual void V33();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType();
    virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void V4E(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void V52(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void V5E(); virtual void V5F();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType();
    virtual void SetCastingType(); virtual void GetCastingType(); virtual void SetDelivery(); virtual void GetDelivery();
    virtual void IsValidDelivery(); virtual void GetFixedCastDuration(); virtual void GetRange(); virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual bool IsInvalid();
    bool IngredientItem_GetSkillUsageData(SkillUsageData* out);
};

struct SingletonObj {
    uint64_t u00, u08, u10, u18, u20;
    void* unk28;
};

extern "C" {
extern float IngredientItem_fSkillUseModifier;
extern float real_bf800000;
extern float fDefaultIngredientSkillUseModifier_uValue_str;
SingletonObj* BSTSingletonImplicit_ActorValue_QInstance();
float MagicItem_GetCost(IngredientItem* self, uint32_t arg);
}

bool IngredientItem::IngredientItem_GetSkillUsageData(SkillUsageData* arData) {
    if (!IsInvalid()) {
        arData->pSkill = BSTSingletonImplicit_ActorValue_QInstance()->unk28;
        float scale = IngredientItem_fSkillUseModifier;
        if (scale == real_bf800000) {
            scale = fDefaultIngredientSkillUseModifier_uValue_str;
        }
        arData->fMagnitude = MagicItem_GetCost(this, 0) * scale;
        return true;
    }
    return false;
}

// @f4 0x140075c40  shared/magic/IngredientItem.cpp:393
extern float IngredientItem_fSkillUseModifier;
extern float fDefaultIngredientSkillUseModifier_uValue_str;

// src: the fallback setting is named fDefaultIngredientSkillUseModifier.
float GetIngredientSkillUseModifier()
{
    float modifier = IngredientItem_fSkillUseModifier;
    if (modifier == -1.0f)
        modifier = fDefaultIngredientSkillUseModifier_uValue_str;
    return modifier;
}
