// AIDATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct AIDATA
{
public:
    unsigned char cAggression;   // 0x0
    unsigned char cConfidence;   // 0x1
    unsigned char cEnergy;   // 0x2
    unsigned char cMorality;   // 0x3
    unsigned char cUnused;   // 0x4
    unsigned char cAssistance;   // 0x5
    bool bAggroRadius;   // 0x6
    unsigned int uiAggroRadius[3];   // 0x8
    bool bNoSlowApproach;   // 0x14
};   // 0x18
