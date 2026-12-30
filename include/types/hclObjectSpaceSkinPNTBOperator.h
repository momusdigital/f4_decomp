// hclObjectSpaceSkinPNTBOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;

class hclObjectSpaceSkinPNTBOperator : public hclObjectSpaceSkinOperator
{
public:
    virtual ~hclObjectSpaceSkinPNTBOperator();
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTBs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_localUnpackedPNTBs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>, 0xb0
};   // 0xc0
