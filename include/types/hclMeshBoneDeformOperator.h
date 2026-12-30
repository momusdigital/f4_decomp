// hclMeshBoneDeformOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"

class hclBuffer;
class hclTransformSet;
class hclTransformSetUsageTracker;

class hclMeshBoneDeformOperator : public hclOperator
{
public:
    virtual ~hclMeshBoneDeformOperator();
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, hclTransformSet &) const;

    unsigned int m_inputBufferIdx;   // 0x20
    unsigned int m_outputTransformSetIdx;   // 0x24
    __declspec(align(8)) uint8_t m_triangleBonePairs[0x10];   // hkArray<hclMeshBoneDeformOperator::TriangleBonePair,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_triangleBoneStartForBone[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x38
};   // 0x48
