// hclBoneSpaceSkinPNTOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;

class hclBoneSpaceSkinPNTOperator : public hclBoneSpaceSkinOperator
{
public:
    virtual ~hclBoneSpaceSkinPNTOperator();
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_localUnpackedPNTs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>, 0xa0
};   // 0xb0
