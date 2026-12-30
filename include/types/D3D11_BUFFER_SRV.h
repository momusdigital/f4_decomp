// D3D11_BUFFER_SRV: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct D3D11_BUFFER_SRV
{
public:
    union
    {
        unsigned int FirstElement;   // 0x0
        unsigned int ElementOffset;   // 0x0
    };
    union
    {
        unsigned int NumElements;   // 0x4
        unsigned int ElementWidth;   // 0x4
    };
};   // 0x8
