// HUDExplosiveIndicatorData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct HUDExplosiveIndicatorData
{
public:
    int IndicatorType;   // 0x0
    float DistanceSquared;   // 0x4
    float AngleToPlayer;   // 0x8
};   // 0xc
