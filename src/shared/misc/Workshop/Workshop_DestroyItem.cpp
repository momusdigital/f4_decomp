#include "f4_common.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSource.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESForm.h"


#include "NiPointer.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/BGSLocationRefType.h"
#include "types/ExtraDataList.h"
#include "enums/ITEM_REMOVE_REASON.h"

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    using NiPointer<TESObjectREFR>::operator=;
};

template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TObject>& arSmartPointer);
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrSmartPointer;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};


namespace UIUtils { void PlayMenuSound(const char* apSound); }
namespace SendHUDMessage { void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning); }

// TESObjectREFR members (called by address)
BSExtraData* TESObjectREFR_GetExtraData(const TESObjectREFR* apRefr, unsigned char aeType);
bool TESObjectREFR_IsSpline(const TESObjectREFR* apRefr);
class TESObjectREFRCalls : public TESObjectREFR
{
public:
    RefrHandle TESObjectREFR_GetHandle();
};
inline void ShowWorkshopMessage(const char* apMessage)
{
    if (apMessage && *apMessage)
        SendHUDMessage::ShowHUDMessage(apMessage, 0, true, true);
}
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* apRefr, BGSKeyword* apKeyword);
void TESObjectREFR_SetLinkedRef(TESObjectREFR* apRefr, TESObjectREFR* apLinked, BGSKeyword* apKeyword);
int TESObjectREFR_GetInventoryCount(const TESObjectREFR* apRefr, bool abUseDataHandlerInventory, bool abUseMergedInventory);
void TESObjectREFR_RemoveAllItems(TESObjectREFR* apRefr, TESObjectREFR* apTarget, int aeReason);
void TESObjectREFR_AddReferenceItem(TESObjectREFR* apRefr, TESObjectREFR* apItem, int aiCount);
BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR* apRefr);
BGSLocationRefType* TESObjectREFR_GetBaseLocationRefType(const TESObjectREFR* apRefr);
short ExtraDataList_GetCount(const ExtraDataList* apList);
bool PowerUtils_ItemGeneratesPower(TESObjectREFR* apRefr);
bool PowerUtils_ItemRadiatesPower(TESObjectREFR* apRefr);

extern RefrHandle Workshop_hCurrentWorkshop;
extern bool Workshop_PerformBedChecksG;
extern BGSKeyword* Workshop_WorkshopContainerLinkKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;
extern const char* Workshop_sWorkshopContainerContentsTransferred_uValue_str;
extern const char* Workshop_sWorkshopItemStored_uValue_str;

typedef void* (*RefrGetter)(TESObjectREFR*);

namespace Workshop
{
    struct ItemDestroyedEvent
    {
        ItemDestroyedEvent(TESObjectREFR* apWorkshop, TESObjectREFR* apItem) : spWorkshop(apWorkshop), spItem(apItem) {}
        NiPointer<TESObjectREFR> spWorkshop;
        NiPointer<TESObjectREFR> spItem;
    };

    template <class T> BSTEventSource<T>& QSource();
    bool IsMannequin(const TESObjectREFR* apRefr);
    bool IsWorkshopItem(const TESObjectREFR& arRefr);
    void RefillSharedWorkshopContainer();
    void RecalculateResources(TESObjectREFR& arWorkshop);
    void CalculatePowerRating(const TESObjectREFR& arWorkshop);
    void DeleteWorkshopItem(TESObjectREFR* apRefr);
    void FinishDestroyItem(const ContextData& arContext, RefrSmartPointer& arspRefr, bool aRemovingAttachedWire);
    namespace Budget { void RemoveObject(TESObjectREFR& arRefr); }
}

void BSTEventSource_Workshop_ItemDestroyedEvent_Notify(BSTEventSource<Workshop::ItemDestroyedEvent>* apSource, const Workshop::ItemDestroyedEvent& arEvent);


inline float GetPowerAV(const ActorValueOwner& arOwner) { return arOwner.GetBaseActorValue(*ActorValue::QInstance().pPOWER_REQUIRED); }
inline short GetStackCount(TESObjectREFR* apRefr) { return ExtraDataList_GetCount(apRefr->spExtraList.pPtr); }
inline short GetStackCount2(const TESObjectREFR& arRefr) { return ExtraDataList_GetCount(arRefr.spExtraList.pPtr); }
__forceinline float GetPowerAV2(TESObjectREFR* apRefr) { ActorValue& rAV = ActorValue::QInstance(); return apRefr->GetBaseActorValue(*rAV.pPOWER_REQUIRED); }
namespace Workshop
{
    // src: PC_PDB_2019 0x140207b10
    void DestroyItem(const ContextData& arContext, RefrSmartPointer& arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch)
    {
        TESObjectREFR* pRefr = arspRefr;
        if (!pRefr)
            return;

        bool bNotActor = (*(RefrGetter*)(*(void***)pRefr + 181))(pRefr) == 0;
        bool bStoreInWorkshop = TESContainer::ContainerCanHoldForm((const TESForm*)pRefr->data.pObjectReference) && bNotActor;

        RefrSmartPointer spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        bool bSpline = TESObjectREFR_IsSpline(arspRefr);
        if (aPreExisting && !bStoreInWorkshop && !bSpline && spworkshop)
        {
            ExtraData* pExtra = (ExtraData*)TESObjectREFR_GetExtraData(spworkshop, 0xbf);
            if (pExtra)
            {
                Workshop_PerformBedChecksG = true;
                pExtra->AddDeletedItem(*arspRefr);
                if (!aBatch)
                    UIUtils::PlayMenuSound("UIWorkshopModeItemStore");
            }
        }

        FinishDestroyItem(arContext, arspRefr, aRemovingAttachedWire);

        RefrSmartPointer spworkshopContainer;
        if (spworkshop)
        {
            if (((const TESForm*)spworkshop->data.pObjectReference)->cFormType == 0x1f)
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(static_cast<TESObjectREFRCalls*>((TESObjectREFR*)spworkshop)->TESObjectREFR_GetHandle(), spworkshopContainer);
            else
                spworkshopContainer = TESObjectREFR_GetLinkedRef(spworkshop, Workshop_WorkshopContainerLinkKeyword_pForm);

            if (spworkshopContainer)
            {
                TESObjectREFR* pMannequin = arspRefr->cFormType == 0x41 ? (TESObjectREFR*)arspRefr : 0;
                if (aPreExisting)
                {
                    if (TESObjectREFR_GetInventoryCount(arspRefr, true, false) > 0 && (!pMannequin || IsMannequin(arspRefr)))
                    {
                        TESObjectREFR_RemoveAllItems(arspRefr, spworkshopContainer, IRR_NONE);
                        if (!aBatch)
                            ShowWorkshopMessage(Workshop_sWorkshopContainerContentsTransferred_uValue_str);
                        RefillSharedWorkshopContainer();
                    }
                    else if (bStoreInWorkshop)
                    {
                        ExtraDataList* pList = arspRefr->spExtraList.pPtr;
                        short sCount = ExtraDataList_GetCount(pList);
                        TESObjectREFR_AddReferenceItem(spworkshop, arspRefr, sCount);
                        if (!aBatch)
                            ShowWorkshopMessage(Workshop_sWorkshopItemStored_uValue_str);
                        RefillSharedWorkshopContainer();
                    }
                }
            }
        }

        if (IsWorkshopItem(*arspRefr))
        {
            TESObjectREFR* pItem = arspRefr;
            TESObjectREFR_SetLinkedRef(pItem, 0, Workshop_WorkshopItemKeyword_pForm);
            if (spworkshop && TESObjectREFR_GetBaseLocationRefType(pItem))
                TESObjectREFR_GetCurrentLocation(spworkshop)->AddNewSpecialRef(pItem, 0);
        }

        if (aPreExisting)
        {
            if (spworkshop)
            {
                if (TESObjectREFR_IsSpline(arspRefr)
                    || GetPowerAV2(arspRefr) > 0.0f
                    || PowerUtils_ItemRadiatesPower(arspRefr)
                    || PowerUtils_ItemGeneratesPower(arspRefr))
                {
                    CalculatePowerRating(*spworkshop);
                    RecalculateResources(*spworkshop);
                }
            }
            {
                ItemDestroyedEvent kEvent(spworkshop, arspRefr);
                BSTEventSource_Workshop_ItemDestroyedEvent_Notify(&QSource<ItemDestroyedEvent>(), kEvent);
            }
            Budget::RemoveObject(*arspRefr);
        }
        DeleteWorkshopItem(arspRefr);
    }
}
