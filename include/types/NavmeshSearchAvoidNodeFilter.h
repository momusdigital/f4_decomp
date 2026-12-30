// NavmeshSearchAvoidNodeFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BSPathingAvoidNodeArray;
struct NavmeshSearchTraversalData;

struct NavmeshSearchAvoidNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    NiPointer<BSPathingAvoidNodeArray> spAvoidNodes;   // 0x0
};   // 0x8
