// BitReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BitReader
{
public:
    unsigned int ReadGolombCode(unsigned int);
    unsigned int LoadValue(unsigned int) const;
    unsigned int CountTrailingZeros(unsigned int) const;

    unsigned char *pInput;   // 0x0
    unsigned int uiPosition;   // 0x8
};   // 0x10
