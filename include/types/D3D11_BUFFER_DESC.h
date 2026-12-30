// D3D11_BUFFER_DESC: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_BUFFER_DESC
{
public:
    unsigned int ByteWidth;   // 0x0
    int Usage;   // 0x4
    unsigned int BindFlags;   // 0x8
    unsigned int CPUAccessFlags;   // 0xc
    unsigned int MiscFlags;   // 0x10
    unsigned int StructureByteStride;   // 0x14
};   // 0x18
