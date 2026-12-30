// ExtraFollowerSwimBreadcrumb: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct ExtraFollowerSwimBreadcrumb
{
public:
    NiPoint3 StartLocation;   // 0x0
    unsigned int StartNavMeshID;   // 0xc
    NiPoint3 EndLocation;   // 0x10
    unsigned int EndNavMeshID;   // 0x1c
    bool bEnteringWater;   // 0x20
};   // 0x24
