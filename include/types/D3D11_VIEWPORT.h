// D3D11_VIEWPORT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_VIEWPORT
{
public:
    float TopLeftX;   // 0x0
    float TopLeftY;   // 0x4
    float Width;   // 0x8
    float Height;   // 0xc
    float MinDepth;   // 0x10
    float MaxDepth;   // 0x14
};   // 0x18
