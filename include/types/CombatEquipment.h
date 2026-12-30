// CombatEquipment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BGSLoadFormBuffer;
class CombatInventoryItem;

class BGSSaveFormBuffer;
class CombatEquipment
{
public:
    bool CheckItemRange(CombatInventoryItem *) const;
    bool AddItem(CombatInventoryItem *);
    void RemoveItems(unsigned short);
    CombatInventoryItem *GetItem(unsigned short) const;
    int GetItemType(unsigned short) const;
    void Clear();
    void LoadGame(BGSLoadFormBuffer *);

    BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator> ItemArray;   // 0x0
    float fEquipmentScore;   // 0x18
    float fEquipmentMaxRange;   // 0x1c
    float fEquipmentOptimalRange;   // 0x20
    float fEquipmentMinimumRange;   // 0x24
    unsigned short usUsedSlots;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QEquipmentScore() const;
    float QEquipmentMaxRange() const;
    float QEquipmentOptimalRange() const;
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x30
