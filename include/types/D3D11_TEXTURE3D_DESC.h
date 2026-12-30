// D3D11_TEXTURE3D_DESC: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_TEXTURE3D_DESC
{
public:
    unsigned int Width;   // 0x0
    unsigned int Height;   // 0x4
    unsigned int Depth;   // 0x8
    unsigned int MipLevels;   // 0xc
    int Format;   // 0x10
    int Usage;   // 0x14
    unsigned int BindFlags;   // 0x18
    unsigned int CPUAccessFlags;   // 0x1c
    unsigned int MiscFlags;   // 0x20
};   // 0x24
