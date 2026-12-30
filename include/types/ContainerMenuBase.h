// ContainerMenuBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/DisableHeavyItemsFunc.h"
#include "shared/InvInterfaceStateChangeEvent.h"
#include "types/GameMenuBase.h"
#include "types/InventoryUserUIInterface.h"
#include "types/MenuOpenCloseEvent.h"

class BGSInventoryItem;
class InputEvent;
struct InvInterfaceStateChangeEvent;
class InventoryUserUIInterfaceEntry;
class MenuOpenCloseEvent;
class TESBoundObject;
class ThumbstickEvent;

class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~ContainerMenuBase();
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool);
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry *GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj();
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void MapCodeObjectFunctions();
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    virtual int ProcessEvent(const InvInterfaceStateChangeEvent &, BSTEventSource<InvInterfaceStateChangeEvent> *);
    void SetMessageBoxMode(bool);
    void SetContainerMenuMode(int);
    int QContainerMenuMode() const;
    void InspectItem();
    static bool GetPlayerOwnsItem(const BGSInventoryItem &);
    void UpdatePlayerHasJunk();
    bool ClampItemAmountByWeight(const BGSInventoryItem &, unsigned int, unsigned int, unsigned int &, bool) const;
    void ShowCurrent3D(int, bool);

    __declspec(align(8)) uint8_t ContainerItemSorter[0x3c];   // ContainerMenuBase::ItemSorter, 0xf0
    __declspec(align(4)) uint8_t PlayerItemSorter[0x3c];   // ContainerMenuBase::ItemSorter, 0x12c
    __declspec(align(8)) uint8_t pPlayerBracketBackground_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x168
    __declspec(align(8)) uint8_t pContainerBracketBackground_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x170
    __declspec(align(8)) uint8_t pContainerList_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x178
    __declspec(align(8)) uint8_t pPlayerInventory_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x180
    __declspec(align(8)) uint8_t pContainerInventory_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x188
    __declspec(align(8)) uint8_t pItemCard_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x190
    __declspec(align(8)) uint8_t pQuantityMenu_mc[0x8];   // std::unique_ptr<ContainerMenuBase::FXQuantityMenu,std::default_delete<ContainerMenuBase::F, 0x198
    InventoryUserUIInterface PlayerInv;   // 0x1a0
    InventoryUserUIInterface ContainerInv;   // 0x220
    __declspec(align(8)) uint8_t _3DModelManager[0x140];   // Inventory3DManager, 0x2a0
    BSTArray<TESBoundObject const *,BSTArrayHeapAllocator> PartialPlayerUpdateList;   // 0x3e0
    BSTArray<TESBoundObject const *,BSTArrayHeapAllocator> PartialContainerUpdateList;   // 0x3f8
    int eMode;   // 0x410
    uint8_t AutoRumblePause[0x1];   // Rumble::AutoRumblePause, 0x414
    DisableHeavyItemsFunc DisableHeavyFunc;   // 0x418
    __declspec(align(4)) uint8_t hContainerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x428
    bool Suppressed;   // 0x42c
    bool bMenuOpening;   // 0x42d
};   // 0x430
