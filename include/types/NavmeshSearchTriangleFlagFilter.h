// NavmeshSearchTriangleFlagFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshFlagFilters.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    BSNavmeshFlagFilters FlagFilters;   // 0x0
};   // 0x58
