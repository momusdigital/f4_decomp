// hclBoneSpaceMeshMeshDeformPNTBOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceMeshMeshDeformOperator.h"

class hclBuffer;

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
    void executeCpu(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTBs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>, 0x98
    __declspec(align(8)) uint8_t m_localUnpackedPNTBs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>, 0xa8
};   // 0xb8
