// MagicEquipParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSEquipSlot;

struct MagicEquipParams
{
public:
    const BGSEquipSlot *pEquipSlot;   // 0x0
    bool bQueueEquip;   // 0x8
    bool bForceEquip;   // 0x9
};   // 0x10
