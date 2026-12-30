// NPC_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NPC_DATA
{
public:
    short sAutoCalcHealth;   // 0x0
    short sAutoCalcActionPoints;   // 0x2
    unsigned short usFarDistance;   // 0x4
    unsigned char cGearedUpWeapons;   // 0x6
};   // 0x8
