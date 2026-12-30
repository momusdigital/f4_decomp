// GroundPathPathingNodeGenerator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IPathingNodeGenerator.h"

struct AngleSinCosArc;
struct BSFastNavmeshEdgeLocation;
struct BSPathSmootherPOV;

struct GroundPathPathingNodeGenerator : public IPathingNodeGenerator
{
public:
    virtual ~GroundPathPathingNodeGenerator();
    virtual bool GenerateNodesForArc(const AngleSinCosArc &, const BSPathSmootherPOV &, const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &);

    __declspec(align(8)) uint8_t rArcParameters[0x8];   // const GenerateNodeForArcParameters &, 0x10
    float fActorRadius;   // 0x18
    float fActorHeight;   // 0x1c
    bool bCanFloat;   // 0x20
};   // 0x28
