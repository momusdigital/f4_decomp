#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/TESCondition.h"
#include "shared/ConditionCheckParams.h"
#include "types/BGSKeyword.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocAlias.h"
#include "types/TBO_InstanceData.h"

// Names and layouts: src: PDB 1.10.155 unless noted.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESQuest;
class ExtraDataList;

// One bit of a flags word.
template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

// The keyword test the shared IKeywordFormBase does not name yet (slot 1).
struct IKeywordFormBase_vtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* apThis, const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// shared/tesforms/world/bgslocation.h
class BGSLocation : public TESForm
{
public:
    unsigned char pad20[0x18];          // TESFullName's component
    IKeywordFormBase keywords;          // 0x38, BGSKeywordForm's component
    unsigned char pad40[0x30];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;   // 0x70
    unsigned char pad74[0xc0];
    bool bCleared;                      // 0x134
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The counted pointer the pointer handle manager hands back.
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;
};



// BSTArray<BGSLocation*,BSScrapArrayAllocator>
typedef BSTArray<BGSLocation*, BSScrapArrayAllocator> LocationArray;

// The visitor that collects the locations a quest alias may point at.
class GetAllGoodLocationsFunctor
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm);

    BGSLocAlias* pAlias;                 // 0x00
    NiPointer<TESObjectREFR> spRef;      // 0x08
    LocationArray* rClearedLocs;         // 0x10
    LocationArray* rUnclearedLocs;       // 0x18
    TESQuest* pQuest;                    // 0x20
    BGSKeyword* pForcedKeyword;          // 0x28
    bool bSetTempData;                   // 0x30
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
// ExtraDataList::SetLocation
void ExtraDataList_SetLocation(ExtraDataList* apExtraList, BGSLocation* apLocation);
// TESObjectREFR::GetEncounterZone
BGSEncounterZone* TESObjectREFR_GetEncounterZone(TESObjectREFR* apRef);
// TESObjectREFR::SetEncounterZone
void TESObjectREFR_SetEncounterZone(TESObjectREFR* apRef, BGSEncounterZone* apZone);
// TESQuest::CanLocBeAlias
bool TESQuest_CanLocBeAlias(BGSLocation* apLocation, bool abAllowCleared, bool abAllowReserved);
// ConditionCheckParams::ConditionCheckParams
void ConditionCheckParams_ctor_TESForm(ConditionCheckParams* apParams, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESQuest* apQuest);
// TESCondition::IsTrue
bool TESCondition_IsTrue_ConditionCheckParams(TESCondition* apCondition, ConditionCheckParams* apParams);

// The engine's inline append to a scrap-heap array.
__forceinline void AddLocation(LocationArray* apArray, BGSLocation* apLocation)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(apArray);
    uint32_t index = apArray->AddUninitialized(functor, apArray->capacity, sizeof(BGSLocation*));
    if (index != 0xFFFFFFFFu)
    {
        BGSLocation** element = (BGSLocation**)((char*)apArray->data + (uint64_t)index * sizeof(BGSLocation*));
        if (element != nullptr)
            *element = apLocation;
    }
}

// src: PC_PDB_2019 0x1405f08a0
BSContainer::ForEachResult GetAllGoodLocationsFunctor::operator()(TESForm* apForm)
{
    BGSLocation* pLocation = (BGSLocation*)apForm;
    if (this->pForcedKeyword != nullptr
        && !(*reinterpret_cast<IKeywordFormBase_vtbl* const*>(&pLocation->keywords))->HasKeyword(&pLocation->keywords, this->pForcedKeyword, nullptr)
        || TestFlag<5>(pLocation->iFormFlags)
        || !TESQuest_CanLocBeAlias(pLocation, TestFlag<9>(this->pAlias->uiFlags), TestFlag<16>(this->pAlias->uiFlags)))
    {
        return BSContainer::kContinue;
    }

    ExtraDataList_SetLocation(this->spRef.m_pObject->spExtraList.pPtr, pLocation);

    NiPointer<TESObjectREFR> splocref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle(pLocation->hWorldLocMarker), splocref);
    if (splocref.m_pObject != nullptr)
    {
        this->spRef.m_pObject->data.Location = splocref.m_pObject->data.Location;
        TESObjectREFR* pRef = this->spRef.m_pObject;
        TESObjectREFR_SetEncounterZone(pRef, TESObjectREFR_GetEncounterZone(splocref.m_pObject));
        this->bSetTempData = true;
    }
    else if (this->bSetTempData)
    {
        this->spRef.m_pObject->data.Location = NiPoint3::ZERO;
        TESObjectREFR_SetEncounterZone(this->spRef.m_pObject, nullptr);
        this->bSetTempData = false;
    }

    ConditionCheckParams paramdata;
    ConditionCheckParams_ctor_TESForm(&paramdata, this->spRef.m_pObject, nullptr, this->pQuest);
    TESCondition* pConditions = this->pAlias->pConditions;
    if (TESCondition_IsTrue_ConditionCheckParams(pConditions, &paramdata))
    {
        if (pLocation->bCleared)
            AddLocation(this->rClearedLocs, pLocation);
        else
            AddLocation(this->rUnclearedLocs, pLocation);
    }

    if (splocref.m_pObject == nullptr)
        return BSContainer::kContinue;
    splocref.m_pObject->DecRefCount();
    return BSContainer::kContinue;
}
