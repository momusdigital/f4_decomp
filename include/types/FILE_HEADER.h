// FILE_HEADER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FILE_HEADER
{
public:
    float fVersion;   // 0x0
    unsigned int iFormCount;   // 0x4
    unsigned int iNextFormID;   // 0x8
};   // 0xc
