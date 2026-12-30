// MovieResource: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BINKTEXTURESET;

struct MovieResource
{
public:
    BINKTEXTURESET *pTextureSet;   // 0x0
    unsigned int uiQueueFrame;   // 0x8
};   // 0x10
