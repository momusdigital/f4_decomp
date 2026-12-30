// hclBoneSpaceMeshMeshDeformPNOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceMeshMeshDeformOperator.h"

class hclBuffer;

class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
    void executeCpu(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>, 0x98
    __declspec(align(8)) uint8_t m_localUnpackedPNs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>, 0xa8
};   // 0xb8
