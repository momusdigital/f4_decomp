// PathEdgeVert: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSFastNavmeshVertHandle.h"

struct PathEdgeVert
{
public:
    BSFastNavmeshVertHandle Vert;   // 0x0
    BSFastNavmeshEdgeHandle Edge;   // 0x10
};   // 0x28
