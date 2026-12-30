// PerkData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PerkData
{
public:
    bool bTrait;   // 0x0
    unsigned char cLevel;   // 0x1
    unsigned char cNumRanks;   // 0x2
    bool bPlayable;   // 0x3
    bool bHidden;   // 0x4
};   // 0x5
