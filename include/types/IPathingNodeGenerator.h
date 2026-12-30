// IPathingNodeGenerator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct AngleSinCosArc;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;
class NiPoint3;

struct IPathingNodeGenerator
{
public:
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation &, const NiPoint3 &);
    virtual bool GenerateNodesForArc(const AngleSinCosArc &, const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &);

    __declspec(align(8)) uint8_t rOutNodes[0x8];   // BSScrapArray<BSPathingNode> &, 0x8
};   // 0x10
