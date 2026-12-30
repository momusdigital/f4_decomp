// NavmeshSearchTraversalData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "types/BSFastNavmeshEdgeHandle.h"

struct BSNavmeshTriangle;

struct NavmeshSearchTraversalData
{
public:
    NiPoint3 FromNodeCenter;   // 0x0
    NiPoint3 ToNodeCenter;   // 0xc
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;   // 0x30
    BSNavmeshTriangle *pFromTriangle;   // 0x40
    BSNavmeshTriangle *pToTriangle;   // 0x48
    float fCostUpToFromNode;   // 0x50
};   // 0x58
