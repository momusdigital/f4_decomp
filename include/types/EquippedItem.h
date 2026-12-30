// EquippedItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"

class BGSEquipIndex;
class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSSaveFormBuffer;
class EquippedItemData;

class EquippedItem
{
public:
    const BGSObjectInstance &QItem() const;
    const BGSEquipSlot *QEquipSlot() const;
    BGSEquipIndex QEquipIndex() const;
    EquippedItemData *QData() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    BGSObjectInstance Item;   // 0x0
    const BGSEquipSlot *pEquipSlot;   // 0x10
    BGSEquipIndex EquipIndex;   // 0x18
    NiPointer<EquippedItemData> spData;   // 0x20
};   // 0x28
