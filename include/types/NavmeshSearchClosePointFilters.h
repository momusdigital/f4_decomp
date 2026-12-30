// NavmeshSearchClosePointFilters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NavmeshSearchLedgeFilter.h"
#include "types/NavmeshSearchDoorFilter.h"
#include "types/NavmeshSearchHighLevelSolutionFilter.h"
#include "types/NavmeshSearchTriangleFlagFilter.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchClosePointFilters
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x0
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;   // 0x118
    NavmeshSearchLedgeFilter LedgeFilter;   // 0x170
    NavmeshSearchDoorFilter DoorFilter;   // 0x178
};   // 0x188
