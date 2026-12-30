// WaterPathPathingNodeGenerator: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/IPathingNodeGenerator.h"

struct BSFastNavmeshEdgeLocation;
class NiPoint3;

struct WaterPathPathingNodeGenerator : public IPathingNodeGenerator
{
public:
    virtual ~WaterPathPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation &, const NiPoint3 &);
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation &, const BSFastNavmeshEdgeLocation &);

    __declspec(align(8)) uint8_t rArcParameters[0x8];   // const GenerateNodeForArcParameters &, 0x10
    float fActorRadius;   // 0x18
    float fActorHeight;   // 0x1c
    NiPoint3 PlaneOrigin;   // 0x20
    NiPoint3 PlaneNormal;   // 0x2c
};   // 0x38
