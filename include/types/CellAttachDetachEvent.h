// CellAttachDetachEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct CellAttachDetachEvent
{
public:
    // src: PC_PDB_2019
    enum EVENT_TYPE
    {
        PRE_CELL_ATTACH,
        POST_CELL_ATTACH,
        PRE_CELL_DETACH,
        POST_CELL_DETACH,
    };

    __declspec(align(8)) uint8_t rCell[0x8];   // TESObjectCELL &, 0x0
    int eType;   // 0x8
};   // 0x10
