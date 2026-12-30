// PathSmootherAddNodeForWaterPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class PathSmootherAddNodeForWaterPath
{
public:
    bool GenerateLocationsAndTangents();

    __declspec(align(8)) uint8_t Intersections[0x20];   // BSScrapArray<BSFastNavmeshEdgeLocation>, 0x0
    __declspec(align(8)) uint8_t rStart[0x8];   // const BSFastNavmeshEdgeLocation &, 0x20
    __declspec(align(8)) uint8_t rEnd[0x8];   // const BSFastNavmeshEdgeLocation &, 0x28
    __declspec(align(8)) uint8_t rUnitDelta[0x8];   // const NiPoint3 &, 0x30
    float fActorRadius;   // 0x38
    float fMaxDistanceFromNavmesh;   // 0x3c
    __declspec(align(8)) uint8_t rPointOnPlane[0x8];   // const NiPoint3 &, 0x40
    __declspec(align(8)) uint8_t rPlaneNormal[0x8];   // const NiPoint3 &, 0x48
    __declspec(align(8)) uint8_t rOutNodes[0x8];   // BSScrapArray<BSPathingNode> &, 0x50
};   // 0x58
