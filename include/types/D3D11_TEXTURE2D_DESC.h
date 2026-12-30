// D3D11_TEXTURE2D_DESC: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/DXGI_SAMPLE_DESC.h"

struct D3D11_TEXTURE2D_DESC
{
public:
    unsigned int Width;   // 0x0
    unsigned int Height;   // 0x4
    unsigned int MipLevels;   // 0x8
    unsigned int ArraySize;   // 0xc
    int Format;   // 0x10
    DXGI_SAMPLE_DESC SampleDesc;   // 0x14
    int Usage;   // 0x1c
    unsigned int BindFlags;   // 0x20
    unsigned int CPUAccessFlags;   // 0x24
    unsigned int MiscFlags;   // 0x28
};   // 0x2c
