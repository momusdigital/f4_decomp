#pragma once
#include "f4_common.h"

struct NavmeshSearchTraversalData;
struct NavmeshSearchEdgeLengthFilter {
  float fMaxEdgeLength;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);
};
