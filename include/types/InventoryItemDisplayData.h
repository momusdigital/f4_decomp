// InventoryItemDisplayData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

class InventoryItemDisplayData
{
public:
    BSFixedStringCS ItemName;   // 0x0
    unsigned int ItemCount;   // 0x8
    unsigned int EquipState;   // 0xc
    unsigned int FilterFlag;   // 0x10
    bool IsLegendary;   // 0x14
    bool IsFavorite;   // 0x15
    bool IsTaggedForSearch;   // 0x16
    bool IsBetterThanEquippedItem;   // 0x17
};   // 0x18
