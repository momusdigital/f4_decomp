// hclObjectSpaceSkinPNTOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;

class hclObjectSpaceSkinPNTOperator : public hclObjectSpaceSkinOperator
{
public:
    virtual ~hclObjectSpaceSkinPNTOperator();
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNTs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_localUnpackedPNTs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>, 0xb0
};   // 0xc0
