// Functions of shared/misc/BGSInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <math.h>
#include "Actor.h"
#include "types/ExtraDataList.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1401a8830  shared/misc/BGSInventoryItem.cpp:1102
class TESBoundObject : public TESForm {};

class MagicItem {
public:
    virtual void Unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered();
    virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk32(); virtual void Unk33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag();
    virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType(); virtual void IsAutoCalc(); virtual void SetAutoCalc();
    virtual void Unk4e(); virtual void UnClone3D(); virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void Unk52(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void Unk5e(); virtual void Unk5f();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D(); virtual void OnCheckModels(); virtual void OnCopyReference();
    virtual void OnFinishScale(); virtual void GetSpellType(); virtual void SetCastingType();
    virtual int GetCastingType() const;

    float GetCost(Actor* apActor) const;
};
class EnchantmentItem : public MagicItem {};


class TESEnchantableForm {
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtra);
    static unsigned short GetFormBaseCharge(TESForm* apForm, const ExtraDataList* apExtra);
};
class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);
};
namespace GamePlayFormulas {
float CalculateItemValue(float afBaseValue, float afItemHealth);
float CalculateEnchantmentCost(float afBaseCost, float afEnchantpoints, float afMagicEffectpoints);
}

inline float RoundToFloat(float afValue)
{
    int iValue = static_cast<int>(afValue);
    return static_cast<float>(iValue + ((afValue - static_cast<float>(iValue)) >= 0.5f ? 1 : 0));
}

namespace BGSInventoryItemUtils {
// src: PC_PDB_2019 0x1401a8830
int GetInventoryValue(TESBoundObject* apBaseObj, const ExtraDataList& arExtra)
{
    EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(apBaseObj, &arExtra);
    float fHealth = arExtra.GetHealthPerc();
    if (fHealth < 1.0f)
        fHealth = 1.0f;
    float fValue = GamePlayFormulas::CalculateItemValue(static_cast<float>(TESValueForm::GetFormValue(apBaseObj, arExtra.GetInstanceData())), fHealth);
    if (fValue > 0.0f && fValue < 1.0f)
        fValue = ceilf(fValue);
    int iValue = static_cast<int>(RoundToFloat(fValue));
    if (pEnchantment && iValue > 0) {
        if (pEnchantment->GetCastingType() == 0) {
            iValue += static_cast<int>(RoundToFloat(pEnchantment->GetCost(0)));
        } else {
            float fBaseCharge = static_cast<float>(TESEnchantableForm::GetFormBaseCharge(apBaseObj, &arExtra));
            iValue = static_cast<int>(GamePlayFormulas::CalculateEnchantmentCost(static_cast<float>(iValue), fBaseCharge, pEnchantment->GetCost(0)));
        }
    }
    return iValue;
}
}

// @f4 0x1401aaf60  VC/math.h:509
namespace ns_ceil {
extern "C" float __cdecl ceilf(float value);

// src: PC_PDB_2019 0x1401aaf60
float ceil(float _X)
{
    return ceilf(_X);
}
}   // namespace ns_ceil
