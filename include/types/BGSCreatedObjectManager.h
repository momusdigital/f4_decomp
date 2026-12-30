// BGSCreatedObjectManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/EffectItem.h"
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class AlchemyItem;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class EffectItem;
class MagicItem;

class EnchantmentItem;
class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void ClearAllData();
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    void IncrementRef(AlchemyItem *);
    void DecrementRef(AlchemyItem *);
    static void SetEffectItemData(const BSTArray<EffectItem,BSTArrayHeapAllocator> &, MagicItem &);
    void LoadEnchantment(BGSLoadGameBuffer *, bool);
    void LoadPotion(BGSLoadGameBuffer *, bool);

    __declspec(align(8)) uint8_t WeaponEnchantmentsA[0x18];   // BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>, 0x8
    __declspec(align(8)) uint8_t ArmorEnchantmentsA[0x18];   // BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t Potions[0x30];   // BSTHashMap<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTab, 0x38
    __declspec(align(8)) uint8_t Poisons[0x30];   // BSTHashMap<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTab, 0x68
    __declspec(align(8)) uint8_t QueuedDeleteMagicItems[0x30];   // BSTSet<MagicItem *,BSTScatterTableDefaultHashPolicy>, 0x98
    BSSpinLock DataLock;   // 0xc8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void PerformQueuedDeletes();
    EnchantmentItem *AddWeaponEnchantment(const BSTArray<EffectItem,BSTArrayHeapAllocator> &);
    EnchantmentItem *AddArmorEnchantment(const BSTArray<EffectItem,BSTArrayHeapAllocator> &);
    void DestroyEnchantment(EnchantmentItem *, bool);
    static void InitEnchantment(EnchantmentItem &, const BSTArray<EffectItem,BSTArrayHeapAllocator> &, bool);
};   // 0xd0
