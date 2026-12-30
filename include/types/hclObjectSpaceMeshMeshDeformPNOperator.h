// hclObjectSpaceMeshMeshDeformPNOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceMeshMeshDeformOperator.h"

class hclBuffer;
class hclBufferUsageTracker;

class hclObjectSpaceMeshMeshDeformPNOperator : public hclObjectSpaceMeshMeshDeformOperator
{
public:
    virtual ~hclObjectSpaceMeshMeshDeformPNOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_localUnpackedPNs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>, 0xb8
};   // 0xc8
