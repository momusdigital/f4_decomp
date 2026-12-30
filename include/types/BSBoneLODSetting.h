// BSBoneLODSetting: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSBoneLODSetting
{
public:
    float fDistanceSquared;   // 0x0
    unsigned short usBoneCount;   // 0x4
    bool bFootIKEnabled;   // 0x6
};   // 0x8
