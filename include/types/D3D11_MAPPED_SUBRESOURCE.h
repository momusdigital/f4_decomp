// D3D11_MAPPED_SUBRESOURCE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_MAPPED_SUBRESOURCE
{
public:
    void *pData;   // 0x0
    unsigned int RowPitch;   // 0x8
    unsigned int DepthPitch;   // 0xc
};   // 0x10
