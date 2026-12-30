// CombatStyleFlightData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CombatStyleFlightData
{
public:
    float fHoverChance;   // 0x0
    float fDiveBombChance;   // 0x4
    float fGroundAttackChance;   // 0x8
    float fHoverTimeMult;   // 0xc
    float fGroundAttackTimeMult;   // 0x10
    float fPerchAttackChance;   // 0x14
    float fPerchAttackTimeMult;   // 0x18
    float fFlyingAttackChance;   // 0x1c
};   // 0x20
