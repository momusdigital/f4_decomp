// hkMeshSection: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkMeshBoneIndexMapping;
class hkMeshMaterial;
class hkMeshVertexBuffer;

struct hkMeshSection
{
public:
    uint8_t m_primitiveType[0x1];   // hkEnum<enum hkMeshSection::PrimitiveType,unsigned char>, 0x0
    int m_numPrimitives;   // 0x4
    int m_numIndices;   // 0x8
    int m_vertexStartIndex;   // 0xc
    int m_transformIndex;   // 0x10
    uint8_t m_indexType[0x1];   // hkEnum<enum hkMeshSection::MeshSectionIndexType,unsigned char>, 0x14
    const void *m_indices;   // 0x18
    hkMeshVertexBuffer *m_vertexBuffer;   // 0x20
    hkMeshMaterial *m_material;   // 0x28
    const hkMeshBoneIndexMapping *m_boneMatrixMap;   // 0x30
    int m_sectionIndex;   // 0x38
};   // 0x40
