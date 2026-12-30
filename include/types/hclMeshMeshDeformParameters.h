// hclMeshMeshDeformParameters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMatrix4f;

struct hclMeshMeshDeformParameters
{
public:
    const hkMatrix4f *m_triangleTransforms;   // 0x0
    void *m_influences;   // const hclMeshMeshDeformOperator::TriangleVertexPair *, 0x8
    const unsigned short *m_influenceStartPerVertex;   // 0x10
};   // 0x18
