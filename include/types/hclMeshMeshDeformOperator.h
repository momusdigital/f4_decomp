// hclMeshMeshDeformOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;
class hclBufferUsageTracker;
class hkMatrix4f;
class hkVector4f;

class hclMeshMeshDeformOperator : public hclOperator
{
public:
    virtual ~hclMeshMeshDeformOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, hkMatrix4f &);

    __declspec(align(8)) uint8_t m_inputTrianglesSubset[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_triangleVertexPairs[0x10];   // hkArray<hclMeshMeshDeformOperator::TriangleVertexPair,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_triangleVertexStartForVertex[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x40
    unsigned int m_inputBufferIdx;   // 0x50
    unsigned int m_outputBufferIdx;   // 0x54
    unsigned short m_startVertex;   // 0x58
    unsigned short m_endVertex;   // 0x5a
    __declspec(align(4)) uint8_t m_scaleNormalBehaviour[0x4];   // hkEnum<enum hclMeshMeshDeformOperator::ScaleNormalBehaviour,unsigned int>, 0x5c
    hkBool m_deformNormals;   // 0x60
    hkBool m_partialDeform;   // 0x61
};   // 0x68
