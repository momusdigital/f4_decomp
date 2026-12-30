// Functions of shared/magic/EffectItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"

// @f4 0x14006cfe0  shared/magic/EffectItem.cpp:567
// Effect item data: magnitude, area and duration. // src: PDB 1.10.155
struct EffectItemDataFields
{
	float fMagnitude;
	int iArea;
	int iDuration;
};

// Effect setting flags live at this offset in the setting data. // src: PDB 1.10.155
struct EffectSettingFlags
{
	char padding[0x70];
	unsigned int iFlags;

	bool ignoresMagnitude() const
	{
		return ((iFlags >> 10) & 1) != 0;
	}
	bool ignoresArea() const
	{
		return ((iFlags >> 11) & 1) != 0;
	}
	bool ignoresDuration() const
	{
		return ((iFlags >> 9) & 1) != 0;
	}
};

// A condition list is a single pointer to its first condition item. // src: PDB 1.10.155

// Effect item layout used by Compare. // src: PDB 1.10.155
struct EffectItemFields
{
	EffectItemDataFields data;
	EffectSettingFlags* pEffectSetting;
	float fRawCost;
	TESCondition Conditions;
};

extern bool TESCondition_Compare(TESCondition* aCondition, const TESCondition* aOther);

// EffectItem::Compare // src: PDB 1.10.155
bool EffectItem_Compare(EffectItemFields* thisItem, const EffectItemFields* apCompare)
{
	EffectSettingFlags* otherSetting = apCompare->pEffectSetting;
	EffectSettingFlags* thisSetting = thisItem->pEffectSetting;
	if (otherSetting == thisSetting)
	{
		float otherMagnitude = otherSetting->ignoresMagnitude() ? 0.0f : apCompare->data.fMagnitude;
		float thisMagnitude = thisSetting->ignoresMagnitude() ? 0.0f : thisItem->data.fMagnitude;
		if (otherMagnitude != thisMagnitude)
			goto different;

		int otherArea = otherSetting->ignoresArea() ? 0 : apCompare->data.iArea;
		int thisArea = thisSetting->ignoresArea() ? 0 : thisItem->data.iArea;
		if (otherArea != thisArea)
			goto different;

		int otherDuration = otherSetting->ignoresDuration() ? 0 : apCompare->data.iDuration;
		int thisDuration = thisSetting->ignoresDuration() ? 0 : thisItem->data.iDuration;
		if (otherDuration != thisDuration)
			goto different;

		bool result = TESCondition_Compare(&thisItem->Conditions, &apCompare->Conditions);
		if (result)
			goto different;
		return result;
	}
different:
	return true;
}

// @f4 0x14006df40  shared/magic/EffectItem.cpp:488
template<class Char, int Limit, class Policy> class BSStringT {
public:
    Char *pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char *text, size_t length);
};
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};
extern int FormatBSString(BSString *, const char *, ...);
extern TESForm *TESForm_GetFormByEditorID_char(const char *);
class TESGlobal : public TESForm {
public:
    BSString cFormEditorID;
    float fValue;
};
class ActorValueInfo : public TESForm {
public:
    char valueDefinition[0x14c];
    unsigned uFlags;
    bool IsPercentage() const { return (uFlags >> 23) & 1; }
};
struct EffectSettingData {
    unsigned iFlags;
    char properties[0x64];
    ActorValueInfo *pPrimaryAV;
    bool HasFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class EffectSetting : public TESForm {
public:
    char components[0x50];
    EffectSettingData data;
};
struct EffectItemData { float fMagnitude; int iArea, iDuration; };
struct EffectItem {
    EffectItemData data;
    EffectSetting *pEffectSetting;
    float GetMagnitude() const { return pEffectSetting->data.HasFlag(10) ? 0 : data.fMagnitude; }
    unsigned GetDuration() const { return pEffectSetting->data.HasFlag(9) ? 0 : data.iDuration; }
    int GetArea() const { return pEffectSetting->data.HasFlag(11) ? 0 : data.iArea; }
};
namespace {
class EffectItemReplaceTagsFunc {
public:
    BSString result;
    EffectItem *item;
    const char *prefix, *suffix;
    float magnitude, duration;
    const char *operator()(const char *, const char *, const char *);
};
// src: PC_PDB_2019 0x14006df40
const char *EffectItemReplaceTagsFunc::operator()(const char *apTag, const char *, const char *apLabel) {
    result.Set("", 0);
    if (item) {
        if (!_stricmp(apTag, "MAG")) {
            if (!item->pEffectSetting->data.HasFlag(10)) {
                ActorValueInfo *av = item->pEffectSetting->data.pPrimaryAV;
                float value = magnitude == FLT_MAX ? item->GetMagnitude() : magnitude;
                if (av && av->IsPercentage()) value *= 100.0f;
                FormatBSString(&result, "%s%u%s", prefix, static_cast<unsigned>(value), suffix);
            }
        } else if (!_stricmp(apTag, "DUR")) {
            if (!item->pEffectSetting->data.HasFlag(9)) {
                FormatBSString(&result, "%s%u%s", prefix,
                    duration == FLT_MAX ? item->GetDuration() : static_cast<unsigned>(duration), suffix);
            }
        } else if (!_stricmp(apTag, "AREA")) {
            if (!item->pEffectSetting->data.HasFlag(11))
                FormatBSString(&result, "%s%d%s", prefix, item->GetArea(), suffix);
        } else if (!_stricmp(apTag, "GLOBAL")) {
            TESForm *form = TESForm_GetFormByEditorID_char(apLabel);
            if (form && form->cFormType == 11)
                FormatBSString(&result, "%s%u%s", prefix, static_cast<unsigned>(static_cast<TESGlobal *>(form)->fValue), suffix);
        } else {
            FormatBSString(&result, "%s%s%s", prefix, apTag, suffix);
        }
    }
    return result.pString ? result.pString : "";
}
}
