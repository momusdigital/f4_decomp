// FanFgResidualS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FanFgResidualS
{
public:
    float resOffset;   // 0x0
    float resScale;   // 0x4
    __declspec(align(8)) uint8_t resMode[0x80];   // FR2MatrixVTC<float>[64][128], 0x8
};   // 0x88
