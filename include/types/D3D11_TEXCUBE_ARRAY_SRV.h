// D3D11_TEXCUBE_ARRAY_SRV: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_TEXCUBE_ARRAY_SRV
{
public:
    unsigned int MostDetailedMip;   // 0x0
    unsigned int MipLevels;   // 0x4
    unsigned int First2DArrayFace;   // 0x8
    unsigned int NumCubes;   // 0xc
};   // 0x10
