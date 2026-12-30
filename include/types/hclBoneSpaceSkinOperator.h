// hclBoneSpaceSkinOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hclBoneSpaceDeformer.h"

class hclBoneSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceSkinOperator();

    __declspec(align(8)) uint8_t m_transformSubset[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x20
    unsigned int m_outputBufferIndex;   // 0x30
    unsigned int m_transformSetIndex;   // 0x34
    hclBoneSpaceDeformer m_boneSpaceDeformer;   // 0x38
};   // 0x90
