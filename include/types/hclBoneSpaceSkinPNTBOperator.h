// hclBoneSpaceSkinPNTBOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;

class hclBoneSpaceSkinPNTBOperator : public hclBoneSpaceSkinOperator
{
public:
    virtual ~hclBoneSpaceSkinPNTBOperator();
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTBs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_localUnpackedPNTBs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>, 0xa0
};   // 0xb0
