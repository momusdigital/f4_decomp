// WrinkleWeightData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct WrinkleWeightData
{
public:
    unsigned int uiStartVertex;   // 0x0
    unsigned int uiNumVerts;   // 0x4
    float *pfData;   // 0x8
};   // 0x10
