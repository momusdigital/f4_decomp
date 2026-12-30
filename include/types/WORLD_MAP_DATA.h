// WORLD_MAP_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct WORLD_MAP_DATA
{
public:
    unsigned int iUsableWidth;   // 0x0
    unsigned int iUsableHeight;   // 0x4
    short sNWCellX;   // 0x8
    short sNWCellY;   // 0xa
    short sSECellX;   // 0xc
    short sSECellY;   // 0xe
};   // 0x10
