#include "f4_common.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"
#include "BSTEventSink.h"
#include "BaseFormComponent.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESFileContainer.h"
#include <math.h>

class BSBinarySerializer;
class BGSKeyword;
class TBO_InstanceData;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace Json { class Value; }

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// Private stand-in: TESForm.h does not yet declare static GetFormByNumericID.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

    TESFileContainer SourceFiles;     // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class ActorValueInfo : public TESForm
{
};

// Private stand-in: IKeywordFormBase.h has unresolved virtual slots 1-2.
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const = 0;
};

// Private stand-in paired with TESForm and IKeywordFormBase above (IKeywordFormBase at +0x50, ActorValueOwner at +0x58).
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

class BGSKeyword : public TESForm
{
};

class BGSLocationRefType : public BGSKeyword
{
};

class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }

    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};

struct UnloadedRefData
{
    unsigned int iRefID;
    unsigned int iParentSpaceID;
    unsigned int uiCellKey;
};

struct SpecialRefData
{
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);

    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& aValue);
};

extern BGSDefaultObject WorkshopLocRefType_DO;  // WorkshopLocRefType_DO
extern BGSDefaultObject MapMarkerRaider_DO;  // MapMarkerRaider_DO
extern BGSDefaultObject MapMarkerVassal_DO;  // MapMarkerVassal_DO
extern BGSDefaultObject WorkshopPopulation_DO;  // WorkshopPopulation_DO
extern BGSDefaultObject WorkshopHappiness_DO;  // WorkshopHappiness_DO
extern const BSFixedString PipboyMapData_MarkerIconTypeKeySC;  // PipboyMapData::MarkerIconTypeKeySC
extern const BSFixedString PipboyMapData_WorkshopOwnedSC;  // PipboyMapData::WorkshopOwnedSC
extern const BSFixedString PipboyMapData_WorkshopPopulationSC;  // PipboyMapData::WorkshopPopulationSC
extern const BSFixedString PipboyMapData_WorkshopHappinessPctSC;  // PipboyMapData::WorkshopHappinessPctSC

class lambda_dce3c2e47ac3a8c08604a10971c43ac9
{
public:
    lambda_dce3c2e47ac3a8c08604a10971c43ac9(PipboyObject& _RlocationObj) : rlocationObj(_RlocationObj) {}

    BSContainer::ForEachResult operator()(const SpecialRefData& arData) const;

    PipboyObject& rlocationObj;
};

// src: PC_PDB_2019 0x140c28560
BSContainer::ForEachResult lambda_dce3c2e47ac3a8c08604a10971c43ac9::operator()(const SpecialRefData& arData) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (WorkshopLocRefType_DO.QForm() && arData.pType == WorkshopLocRefType_DO.QForm())
    {
        TESObjectREFR* pRefr = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arData.RefData.iRefID));
        if (pRefr && pRefr->cFormType == 0x40)
        {
            // Q14: explicit locals keep the raider/vassal default-object loads ahead of GetMember
            BGSKeyword* pRaiderKeyword = static_cast<BGSKeyword*>(MapMarkerRaider_DO.QForm());
            BGSKeyword* pVassalKeyword = static_cast<BGSKeyword*>(MapMarkerVassal_DO.QForm());
            PipboyPrimitiveValue<unsigned int>* pIconType = rlocationObj.GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyMapData_MarkerIconTypeKeySC);
            if (pRefr->HasKeyword(pRaiderKeyword, 0))
                *pIconType = 0x42;
            else if (pRefr->HasKeyword(pVassalKeyword, 0))
                *pIconType = 0x43;

            // Q14: evaluate QInstance before the virtual call so ActorValueOwner's vptr loads after QInstance
            const ActorValueInfo* pPlayerOwned = ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
            rlocationObj.CreateMember<bool>(PipboyMapData_WorkshopOwnedSC,
                fabsf(pRefr->GetActorValue(*pPlayerOwned)) > 0.0001f);
            rlocationObj.CreateMember<unsigned int>(PipboyMapData_WorkshopPopulationSC,
                static_cast<int>(pRefr->GetBaseActorValue(*static_cast<ActorValueInfo*>(WorkshopPopulation_DO.QForm()))));
            rlocationObj.CreateMember<float>(PipboyMapData_WorkshopHappinessPctSC,
                pRefr->GetActorValue(*static_cast<ActorValueInfo*>(WorkshopHappiness_DO.QForm())));
        }
        result = BSContainer::Stop;
    }
    return result;
}
