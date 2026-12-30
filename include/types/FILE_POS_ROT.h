// FILE_POS_ROT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct FILE_POS_ROT
{
public:
    NiPoint3 pos;   // 0x0
    NiPoint3 rot;   // 0xc
};   // 0x18
