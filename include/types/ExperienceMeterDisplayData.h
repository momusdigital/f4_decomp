// ExperienceMeterDisplayData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ExperienceMeterDisplayData
{
public:
    unsigned int XPAmount;   // 0x0
    float ProgressPercent;   // 0x4
    bool ShowLevelUp;   // 0x8
    bool SyncedXP;   // 0x9
};   // 0xc
