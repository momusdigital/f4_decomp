// D3D11_SUBRESOURCE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_SUBRESOURCE_DATA
{
public:
    const void *pSysMem;   // 0x0
    unsigned int SysMemPitch;   // 0x8
    unsigned int SysMemSlicePitch;   // 0xc
};   // 0x10
