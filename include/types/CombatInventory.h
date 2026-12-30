// CombatInventory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"
#include "types/CombatEquipment.h"
#include "types/CombatInventoryItemDataMap.h"

class Actor;
class AlchemyItem;
class BGSEquipSlot;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class CombatController;
class CombatEquipment;
class CombatEquippedItem;
class CombatInventoryItem;
class CombatInventoryItemMagic;
struct EquipSlotData;
class MagicItem;
class ScrollItem;
class SpellItem;
class TESAmmo;
class TESForm;
class TESObjectARMO;
class TESObjectLIGH;
class TESObjectWEAP;

class BGSSaveFormBuffer;
class CombatInventoryItemSlot;
class CombatInventory
{
public:
    void Clear();
    void Init();
    void Update();
    const CombatEquipment &QCurrentEquipment() const;
    float QOptimalMaxRange() const;
    bool CheckMinimumRange(const CombatInventoryItem *) const;
    bool CheckMinimumRange(float) const;
    unsigned int GetEquipSlotCount() const;
    CombatInventoryItem *GetItem(const BGSObjectInstance &) const;
    CombatInventoryItem *GetItem(int, unsigned int) const;
    bool HasItem(const BGSObjectInstance &) const;
    bool CanEquip(unsigned int, CombatInventoryItem *);
    void Equip(unsigned int, CombatInventoryItem *);
    bool IsItemEquipped(const BGSObjectInstance &) const;
    bool IsItemEquipped(CombatInventoryItem *) const;
    bool IsItemValid(const CombatInventoryItem *) const;
    bool CheckCanEquip(const CombatInventoryItem *) const;
    bool CheckCanEquip(const BGSObjectInstance &) const;
    float CalculateDesiredEquipmentScore(CombatInventoryItem *) const;
    float CalculateCurrentEquipmentScore(CombatInventoryItem *) const;
    float CalculateMaximumDPS(Actor *) const;
    CombatInventoryItem *FindCurrentMaximumRangeItem(int) const;
    CombatInventoryItem *FindCurrentMaximumScoreItem(int) const;
    float GetMaximumScore(int) const;
    float CalculateItemScore(const BGSObjectInstance &, TESForm *) const;
    void ForceEquipmentUpdate();
    bool CheckSlot(const BGSEquipSlot *) const;
    bool CanChangeEquipment() const;
    void LoadGame(BGSLoadFormBuffer *);
    void UpdateInventory();
    void UpdateItemScores();
    bool AddItem(const BGSObjectInstance &);
    bool AddItem(CombatInventoryItem *, const BGSEquipSlot *);
    void StoreItemData(const BGSObjectInstance &, const BGSInventoryItem &);
    bool AddCompositeItem(const BGSObjectInstance &, TESForm *);
    bool AddPrimaryItem(const BGSObjectInstance &);
    bool AddSecondaryItem(TESForm *);
    bool AddMeleeWeapon(const BGSObjectInstanceT<TESObjectWEAP> &);
    bool AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, TESAmmo *);
    bool AddArmor(const BGSObjectInstanceT<TESObjectARMO> &);
    bool AddTorch(TESObjectLIGH *);
    bool AddSpell(SpellItem *);
    bool AddPotion(AlchemyItem *);
    bool AddStaff(TESObjectWEAP *);
    bool AddScroll(ScrollItem *);
    CombatInventoryItemMagic *CreateMagicInventoryItem(int, TESForm *, MagicItem *) const;
    void DetermineEquipment();
    float CalculateModifiedOptimalRange(const CombatInventoryItem *) const;
    void VerifyEquippedItems();
    void SetupItemRestrictions();
    void CalculateAvailableEquipSlots();
    void SetupDefaultEquipment();

    CombatController *pCombatController;   // 0x0
    BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator> InventoryArray[7];   // 0x8
    BSTArray<BGSObjectInstance,BSTArrayHeapAllocator> PrimaryItemArray;   // 0xb0
    BSTArray<TESForm *,BSTArrayHeapAllocator> SecondaryItemArray;   // 0xc8
    const BSTArray<EquipSlotData,BSTArrayHeapAllocator> *pEquipSlotArray;   // 0xe0
    CombatInventoryItemDataMap ItemDataMap;   // 0xe8
    BSTArray<BGSObjectInstance,BSTArrayHeapAllocator> DefaultEquipmentArray;   // 0x118
    CombatEquipment DesiredEquipment;   // 0x130
    CombatEquipment CurrentEquipment;   // 0x160
    BSTArray<CombatEquippedItem,BSTArrayHeapAllocator> EquippedItemArray;   // 0x190
    AITimer UpdateTimer;   // 0x1a8
    float fMaxRange;   // 0x1b0
    float fOptimalMinRange;   // 0x1b4
    float fOptimalMaxRange;   // 0x1b8
    float fActorExtents;   // 0x1bc
    float fActorCollisionExtents;   // 0x1c0
    float fEffectiveDistanceMin;   // 0x1c4
    float fEffectiveDistanceMax;   // 0x1c8
    float fMaximumOffensiveRange;   // 0x1cc
    float fMaximumOptimalOffensiveRange;   // 0x1d0
    float fMinimumRange;   // 0x1d4
    float fOptimalRangeMult;   // 0x1d8
    float fDetectionRange;   // 0x1dc
    unsigned int uiItemRestrictions;   // 0x1e0
    unsigned short usAvailableEquipSlots;   // 0x1e4
    unsigned short usDefaultEquipmentSlots;   // 0x1e6
    uint8_t Flags[0x2];   // CombatFlagsT<short>, 0x1e8
    BSReadWriteLock Lock;   // 0x1ec

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    CombatController *QCombatController() const;
    float QRawMaxRange() const;
    float QAdjustedOptimalMaxRange() const;
    float QActorExtents() const;
    float QEffectiveDistanceMin() const;
    const BGSEquipSlot *GetEquipSlot(unsigned int) const;
    float CalculateCurrentMaximumRange(int) const;
    void CalculateCurrentMaximumRanges(int, float &, float &) const;
    bool CreateSlot(const BGSEquipSlot *, CombatInventoryItemSlot &) const;
    void SaveGame(BGSSaveFormBuffer *) const;
    bool AddInventoryItem(const BGSObjectInstance &, const BGSInventoryItem &);
    bool CanUseInventoryItem(const BGSInventoryItem &) const;
    float CalculateMaximumOptimalRange(int) const;
    float CalculateOptimalRange(float) const;
    float CalculateOptimalRange(const CombatInventoryItem *) const;
};   // 0x1f8
