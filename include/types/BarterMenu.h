// BarterMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BarterMenuTentativeInventoryUIInterface.h"
#include "types/ContainerMenuBase.h"

class Actor;
class BSFixedString;
class InventoryUserUIInterfaceEntry;
class UIMessage;

class BarterMenu : public ContainerMenuBase
{
public:
    virtual ~BarterMenu();
    static void OpenBarterMenu(Actor &);
    void ClearTradingData();
    void CompleteTrade();
    void CompleteInvestment(unsigned int);
    virtual int ProcessMessage(UIMessage &);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool);
    virtual bool GetDisplayBarterValues() const;
    virtual const InventoryUserUIInterfaceEntry *GetInventoryItemByListIndex(bool, unsigned int);
    virtual unsigned int GetItemValue(int, bool);
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateList(bool);
    int GetCapsOwedByPlayer() const;
    unsigned int GetInvestableCaps() const;

    __declspec(align(8)) uint8_t BarteredItems[0x30];   // BSTHashMap<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTDefaultScatte, 0x430
    __declspec(align(8)) uint8_t pCapsTransferInfo_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x460
    __declspec(align(8)) uint8_t pCapsTransferBackground_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x468
    __declspec(align(4)) uint8_t hVendorChestRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x470
    __declspec(align(4)) uint8_t hVendorActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x474
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;   // 0x478
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;   // 0x4f8
    bool ConfirmingTrade;   // 0x578
};   // 0x580
