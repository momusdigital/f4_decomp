// TrianglePathSegment: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TrianglePathSplitLocationAndAction.h"

struct TrianglePathSegment
{
public:
    TrianglePathSplitLocationAndAction StartLocAndAction;   // 0x0
    TrianglePathSplitLocationAndAction EndLocAndAction;   // 0x28
    __declspec(align(8)) uint8_t Nodes[0x20];   // BSScrapArray<BSFastNavmeshTriLocation>, 0x50
    __declspec(align(8)) uint8_t Links[0x20];   // BSScrapArray<BSFastNavmeshEdgeHandle>, 0x70
};   // 0x90
