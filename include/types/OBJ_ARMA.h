// OBJ_ARMA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct OBJ_ARMA
{
public:
    unsigned char cPriorityA[2];   // 0x0
    unsigned char cModelRange[2];   // 0x2
    unsigned char cUnused[2];   // 0x4
    unsigned char cSoundValue;   // 0x6
    float fWeaponAdjust;   // 0x8
};   // 0xc
