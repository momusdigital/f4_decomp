// OffsetData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSConstructFormsMap;

struct OffsetData
{
public:
    unsigned int iOffset;   // 0x0
    BGSConstructFormsMap *pFormsMap;   // 0x8
};   // 0x10
