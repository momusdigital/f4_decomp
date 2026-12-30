// hclObjectSpaceMeshMeshDeformPNTBOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceMeshMeshDeformOperator.h"

class hclBuffer;

class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
    void executeCpu(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTBs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_localUnpackedPNTBs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>, 0xb8
};   // 0xc8
