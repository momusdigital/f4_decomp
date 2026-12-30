// hclBoneSpaceMeshMeshDeformPNTOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceMeshMeshDeformOperator.h"

class hclBuffer;
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();

    __declspec(align(8)) uint8_t m_localPNTs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>, 0x98
    __declspec(align(8)) uint8_t m_localUnpackedPNTs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>, 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
};   // 0xb8
