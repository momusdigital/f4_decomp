// PathSmootherActorWidthCast: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathSmootherRayCastParams.h"

struct AngleSinCosArc;
struct BSFastNavmeshEdgeLocation;
class NiPoint3;
struct Sphere;

class PathSmootherActorWidthCast
{
public:
    bool DoubleCheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const Sphere &, const AngleSinCosArc &) const;
    bool TripleCheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &, bool, bool, bool, bool, bool, float &) const;

    BSPathSmootherRayCastParams SmoothingParams;   // 0x0
    __declspec(align(8)) uint8_t rCostComputingRaycast[0x8];   // IPathSmootherRayCast &, 0x18
    float fRadius;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckArcAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const Sphere &, const AngleSinCosArc &, BSFastNavmeshEdgeLocation &) const;
    bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &) const;
};   // 0x28
