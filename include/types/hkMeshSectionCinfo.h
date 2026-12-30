// hkMeshSectionCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMeshBoneIndexMapping.h"

class hkMeshMaterial;
class hkMeshVertexBuffer;

struct hkMeshSectionCinfo
{
public:
    hkMeshVertexBuffer *m_vertexBuffer;   // 0x0
    hkMeshMaterial *m_material;   // 0x8
    hkMeshBoneIndexMapping m_boneMatrixMap;   // 0x10
    uint8_t m_primitiveType[0x1];   // hkEnum<enum hkMeshSection::PrimitiveType,unsigned char>, 0x20
    int m_numPrimitives;   // 0x24
    uint8_t m_indexType[0x1];   // hkEnum<enum hkMeshSection::MeshSectionIndexType,unsigned char>, 0x28
    const void *m_indices;   // 0x30
    int m_vertexStartIndex;   // 0x38
    int m_transformIndex;   // 0x3c
};   // 0x40
