// ObstacleCoverEdgeSegment: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ObstacleCoverEdgeSegment
{
public:
    unsigned short usTriangleIndex;   // 0x0
    unsigned short usEdgeIndex;   // 0x2
    unsigned short usVertexArray[2];   // 0x4
    float fStartPosition;   // 0x8
    float fEndPosition;   // 0xc
};   // 0x10
