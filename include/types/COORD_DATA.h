// COORD_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "types/tagPOINT.h"

struct COORD_DATA
{
public:
    NiPoint2 Cellpoint;   // 0x0
    NiPoint2 Blockpoint;   // 0x8
    tagPOINT Block;   // 0x10
    int iBlock;   // 0x18
    NiPoint2 Tilepoint;   // 0x1c
    tagPOINT Tile;   // 0x24
    int iShape;   // 0x2c
    NiPoint3 Vertcoord;   // 0x30
    int iVertidx;   // 0x3c
    int iTrivertidx[3];   // 0x40
    bool bTriright;   // 0x4c
    bool bTriupper;   // 0x4d
};   // 0x50
