// EXTERIOR_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSTerrainVisibilityData;

struct EXTERIOR_DATA
{
public:
    int iCellX;   // 0x0
    int iCellY;   // 0x4
    unsigned char *pMaxHeightData;   // 0x8
    BGSTerrainVisibilityData *pLODVisData;   // 0x10
    float MaxHeight;   // 0x18
    float fWorldX;   // 0x1c
    float fWorldY;   // 0x20
    char cLandHideFlags;   // 0x24
};   // 0x28
