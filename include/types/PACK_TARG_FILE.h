// PACK_TARG_FILE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PACK_TARG_FILE
{
public:
    unsigned char eTargType;   // 0x0
    unsigned int iFormID;   // 0x4
    int iValue;   // 0x8
    float fPadding;   // 0xc
};   // 0x10
