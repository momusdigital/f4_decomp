// CombatNavmeshCoverEdge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSFastNavmeshEdgeHandle.h"

class NiPoint3;

struct BSFastNavmeshEdgeHandle;
class BSNavmesh;
class CombatNavmeshCoverEdge
{
public:
    bool CheckThreatDirection(const NiPoint3 &) const;
    float GetLength() const;

    NiPoint3 VertexArray[2];   // 0x0
    BSFastNavmeshEdgeHandle hEdge;   // 0x18
    unsigned int uiCoverKey;   // 0x30
    unsigned short usCoverEdgeIndex;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &QVertex(unsigned int) const;
    const BSFastNavmeshEdgeHandle &QEdge() const;
    const BSNavmesh *QNavmesh() const;
    unsigned int QCoverKey() const;
    unsigned short QCoverEdgeIndex() const;
};   // 0x38
