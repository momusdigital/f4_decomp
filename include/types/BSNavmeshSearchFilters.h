// BSNavmeshSearchFilters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/INavmeshSearchFilterSet.h"
#include "shared/NavmeshSearchEdgeLengthFilter.h"
#include "shared/NavmeshSearchLedgeFilter.h"
#include "types/NavmeshSearchAvoidNodeFilter.h"
#include "types/NavmeshSearchBadNodeFilter.h"
#include "types/NavmeshSearchDistFromCenterFilter.h"
#include "types/NavmeshSearchDoorFilter.h"
#include "types/NavmeshSearchHighLevelSolutionFilter.h"
#include "types/NavmeshSearchTriangleFlagFilter.h"

struct NavmeshSearchTraversalData;

struct BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    virtual ~BSNavmeshSearchFilters();
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x8
    NavmeshSearchLedgeFilter LedgeFilter;   // 0x120
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;   // 0x128
    NavmeshSearchDoorFilter DoorFilter;   // 0x138
    NavmeshSearchBadNodeFilter BadNodeFilter;   // 0x148
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;   // 0x158
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;   // 0x1b0
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;   // 0x1b8
};   // 0x1c0
