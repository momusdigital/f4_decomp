// hclBoneSpaceSkinPNOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBoneSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;
class hclBoneSpaceSkinPNOperator : public hclBoneSpaceSkinOperator
{
public:
    virtual ~hclBoneSpaceSkinPNOperator();

    __declspec(align(8)) uint8_t m_localPNs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_localUnpackedPNs[0x10];   // hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>, 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;
};   // 0xb0
