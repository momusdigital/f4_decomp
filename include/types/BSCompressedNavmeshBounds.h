// BSCompressedNavmeshBounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSNavmeshBounds;

class BSCompressedNavmeshBounds
{
public:
    void FromBSNavmeshBounds(const BSNavmeshBounds &);
    void ToBSNavmeshBounds(BSNavmeshBounds &);
    void CopyTo(BSCompressedNavmeshBounds &) const;

    NiPoint3 BoundingBoxMin;   // 0x0
    NiPoint3 BoundingBoxMax;   // 0xc
    void *pTriangles;   // BSCompressedNavmeshBounds::NavMeshBoundsTriangle *, 0x18
    void *pVertices;   // BSCompressedNavmeshBounds::NavMeshBoundsVertex *, 0x20
    unsigned char uiNumTriangles;   // 0x28
    unsigned char uiNumVertices;   // 0x29
};   // 0x30
