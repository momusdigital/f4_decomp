// BGSNumericIDIndex: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BGSNumericIDIndex
{
public:
    unsigned int GetNumericID();
    void SetNumericID(unsigned int);

    unsigned char cData1;   // 0x0
    unsigned char cData2;   // 0x1
    unsigned char cData3;   // 0x2
};   // 0x3
