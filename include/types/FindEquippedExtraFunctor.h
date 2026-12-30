// FindEquippedExtraFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSInventoryEquipSlotIndex.h"

class ExtraDataList;

class FindEquippedExtraFunctor
{
public:
    BGSObjectInstance Object;   // 0x0
    BGSInventoryEquipSlotIndex SlotIndex;   // 0x10
    const ExtraDataList *pExtra;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const ExtraDataList *QExtra() const;
};   // 0x20
