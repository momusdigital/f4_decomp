// hclBoneSpaceMeshMeshDeformOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hclBoneSpaceDeformer.h"

class hkMatrix4f;
class hkVector4f;

class hclBoneSpaceMeshMeshDeformOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformOperator();
    static void _calculateTriangleTransform(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, hkMatrix4f &);

    unsigned int m_inputBufferIdx;   // 0x20
    unsigned int m_outputBufferIdx;   // 0x24
    __declspec(align(4)) uint8_t m_scaleNormalBehaviour[0x4];   // hkEnum<enum hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour,unsigned int>, 0x28
    __declspec(align(8)) uint8_t m_inputTrianglesSubset[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x30
    hclBoneSpaceDeformer m_boneSpaceDeformer;   // 0x40
};   // 0x98
