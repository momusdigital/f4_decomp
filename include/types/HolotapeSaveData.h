// HolotapeSaveData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct HolotapeSaveData
{
public:
    BSFixedString strKey;   // 0x0
    BSFixedString strValue;   // 0x8
};   // 0x10
