// NavmeshSearchBadNodeFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchBadNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    __declspec(align(8)) uint8_t rBadNodes[0x8];   // const BSScrapArray<BSFastNavmeshEdgeHandle> &, 0x0
    float fBadNodeCostMultiplier;   // 0x8
};   // 0x10
