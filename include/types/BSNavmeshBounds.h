// BSNavmeshBounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;

class BSNavmeshBounds
{
public:
    void Read(BSPathingStreamRead &);
    void Write(BSPathingStreamWrite &);
    bool IsPointInBounds(const NiPoint3 &) const;
    NiPoint3 DistanceFromPointToBounds(const NiPoint3 &) const;

    NiPoint3 BoundingBoxMin;   // 0x0
    NiPoint3 BoundingBoxMax;   // 0xc
    void *pTriangles;   // BSNavmeshBounds::NavMeshBoundsTriangle *, 0x18
    NiPoint3 *pVertices;   // 0x20
    unsigned short uiNumTriangles;   // 0x28
    unsigned short uiNumVertices;   // 0x2a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    void CopyTo(BSNavmeshBounds *) const;
};   // 0x30
