// hkcdGsk_Vector4Shape: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;
class hkcdVertex;

struct hkcdGsk_Vector4Shape
{
public:
    void getSupportingVertex(const hkVector4f &, hkcdVertex &) const;
    void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;

    const hkcdVertex *m_vertices;   // 0x0
    int m_numVertices;   // 0x8
};   // 0x10
