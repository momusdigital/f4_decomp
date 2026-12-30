// IPathSmootherRayCast: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSFastNavmeshEdgeLocation;
class NiPoint3;

struct IPathSmootherRayCast
{
public:
    virtual ~IPathSmootherRayCast();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &, float &);
};   // 0x8
