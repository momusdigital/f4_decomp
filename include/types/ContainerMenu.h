// ContainerMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ContainerMenuBase.h"

class BGSInventoryItem;
class BSFixedString;
class InventoryUserUIInterfaceEntry;
class TESObjectREFR;
class UIMessage;

class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    int TransferItem(const InventoryUserUIInterfaceEntry &, unsigned int, bool);
    static void OpenContainerMenu(TESObjectREFR &, int, bool);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool);
    virtual void DoItemTransfer(unsigned int, unsigned int, bool);
    void AddTempDroppedItems();
    void AddTempFusionCore();
    void RemoveTempItems();
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    void TakeAllItems();
    void StoreAllMiscItems();
    void RemovePowerArmorBatteries();
    bool CanTransferItem(const BGSInventoryItem &, unsigned int) const;
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem &, unsigned int) const;
    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem &) const;
    bool PlantExplosiveWeapon(const BGSInventoryItem &);

    __declspec(align(8)) uint8_t pPickpocketInfo_mc[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x430
    unsigned int uiValueStolenFromContainer;   // 0x438
    bool bContainerAccessed;   // 0x43c
    bool bAddedTempItems;   // 0x43d
    bool bPlantedExplosiveWeapon;   // 0x43e
    bool ContainerIsAnimatingOpen;   // 0x43f
};   // 0x440
