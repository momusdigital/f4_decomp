// PathSmootherRayCastUseTrianglePath: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathSmootherRayCastParams.h"
#include "types/IPathSmootherRayCast.h"

struct BSFastNavmeshEdgeLocation;
class NiPoint3;

struct PathSmootherRayCastUseTrianglePath : public IPathSmootherRayCast
{
public:
    virtual ~PathSmootherRayCastUseTrianglePath();
    virtual bool CheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &, const NiPoint3 &, BSFastNavmeshEdgeLocation &, float &);

    __declspec(align(8)) uint8_t rTrianglePath[0x8];   // const BSScrapArray<BSFastNavmeshTriLocation> &, 0x8
    __declspec(align(8)) uint8_t TriangleToPathTriangleIndexMap[0x30];   // BSTHashMap<BSNavmeshTriangle const *,unsigned int,BSTDefaultScatterTable>, 0x10
    BSPathSmootherRayCastParams Params;   // 0x40
};   // 0x58
