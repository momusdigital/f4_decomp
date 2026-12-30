// FACTION_CRIME_DATA_VALUES: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FACTION_CRIME_DATA_VALUES
{
public:
    bool bArrest;   // 0x0
    bool bAttackOnSight;   // 0x1
    unsigned short iMurderCrimeGold;   // 0x2
    unsigned short iAssaultCrimeGold;   // 0x4
    unsigned short iTrespassCrimeGold;   // 0x6
    unsigned short iPickpocketCrimeGold;   // 0x8
    float fStealCrimeGoldMult;   // 0xc
    unsigned short iEscapeCrimeGold;   // 0x10
    unsigned short iUnused;   // 0x12
};   // 0x14
