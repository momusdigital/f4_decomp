// CombatStyleGeneralData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CombatStyleGeneralData
{
public:
    float fOffensiveMult;   // 0x0
    float fDefensiveMult;   // 0x4
    float fGroupOffensiveMult;   // 0x8
    float fMeleeScoreMult;   // 0xc
    float fMagicScoreMult;   // 0x10
    float fRangedScoreMult;   // 0x14
    float fShoutScoreMult;   // 0x18
    float fUnarmedScoreMult;   // 0x1c
    float fStaffScoreMult;   // 0x20
    float fAvoidThreatChance;   // 0x24
    float fDodgeThreatChance;   // 0x28
    float fEvadeThreatChance;   // 0x2c
};   // 0x30
