// ENCOUNTER_ZONE_GAME_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ENCOUNTER_ZONE_GAME_DATA
{
public:
    unsigned int iDetachTime;   // 0x0
    unsigned int iAttachTime;   // 0x4
    unsigned int iResetTime;   // 0x8
    unsigned short sZoneLevel;   // 0xc
};   // 0x10
