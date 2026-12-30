// NavmeshSearchDistFromCenterFilter: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct NavmeshSearchTraversalData;

struct NavmeshSearchDistFromCenterFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData &, float &);

    __declspec(align(8)) uint8_t rCenter[0x8];   // const NiPoint3 &, 0x0
    const float fSqrRadius;   // 0x8
};   // 0x10
