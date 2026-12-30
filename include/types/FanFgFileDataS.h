// FanFgFileDataS: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FanFgFileDataS
{
public:
    unsigned int egmKey;   // 0x0
    unsigned int egtKey;   // 0x4
    __declspec(align(8)) uint8_t coord[0x80];   // FR2MatrixVTC<float>[64][128], 0x8
    __declspec(align(8)) uint8_t residualCtrls[0x18];   // std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >, 0x88
    __declspec(align(8)) uint8_t detailTexJpeg[0x18];   // std::vector<unsigned char,std::allocator<unsigned char> >, 0xa0
};   // 0xb8
