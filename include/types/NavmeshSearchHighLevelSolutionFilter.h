// NavmeshSearchHighLevelSolutionFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshArrayLock.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchHighLevelSolutionFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    __declspec(align(8)) uint8_t rHighLevelSolution[0x8];   // const BSScrapArray<BSNavmeshInfo const *> &, 0x0
    BSNavmeshArrayLock LockMeshes;   // 0x8
};   // 0x118
