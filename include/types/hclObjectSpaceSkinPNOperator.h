// hclObjectSpaceSkinPNOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclObjectSpaceSkinOperator.h"

class hclBuffer;
class hclTransformSet;

class hclObjectSpaceSkinPNOperator : public hclObjectSpaceSkinOperator
{
public:
    virtual ~hclObjectSpaceSkinPNOperator();
    void executeCpu(const hclTransformSet &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_localPNs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockPN,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_localUnpackedPNs[0x10];   // hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hkContainerHeapAllocator>, 0xb0
};   // 0xc0
