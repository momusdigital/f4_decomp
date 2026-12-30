// hclObjectSpaceMeshMeshDeformPOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceMeshMeshDeformOperator.h"

class hclBuffer;
class hclObjectSpaceMeshMeshDeformPOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();

    __declspec(align(8)) uint8_t m_localPs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_localUnpackedPs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>, 0xb8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
};   // 0xc8
