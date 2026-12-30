// BGSInventoryEquipSlots: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSInventoryEquipSlotIndex;

class BGSInventoryEquipSlots
{
public:
    bool QSlot(unsigned int) const;
    bool QSlot(BGSInventoryEquipSlotIndex) const;

    unsigned int uiSlots;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetSlotCount() const;
};   // 0x4
