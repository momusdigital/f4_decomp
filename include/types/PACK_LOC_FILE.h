// PACK_LOC_FILE: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct PACK_LOC_FILE
{
public:
    char eLocType;   // 0x0
    unsigned int iFormID;   // 0x4
    unsigned int iRadius;   // 0x8
    unsigned int uiRefCollectionIndex;   // 0xc
};   // 0x10
