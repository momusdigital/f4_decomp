// hclBlendSomeVerticesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;

class hclBlendSomeVerticesOperator : public hclOperator
{
public:
    virtual ~hclBlendSomeVerticesOperator();
    void executeCpu(const hclBuffer &, const hclBuffer &, hclBuffer &) const;

    __declspec(align(8)) uint8_t m_blendEntries[0x10];   // hkArray<hclBlendSomeVerticesOperator::BlendEntry,hkContainerHeapAllocator>, 0x20
    unsigned int m_bufferIdx_A;   // 0x30
    unsigned int m_bufferIdx_B;   // 0x34
    unsigned int m_bufferIdx_C;   // 0x38
    hkBool m_blendNormals;   // 0x3c
    hkBool m_blendTangents;   // 0x3d
    hkBool m_blendBitangents;   // 0x3e
};   // 0x40
