// hclGatherAllVerticesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;

class hclGatherAllVerticesOperator : public hclOperator
{
public:
    virtual ~hclGatherAllVerticesOperator();
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_vertexInputFromVertexOutput[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x20
    unsigned int m_inputBufferIdx;   // 0x30
    unsigned int m_outputBufferIdx;   // 0x34
    hkBool m_gatherNormals;   // 0x38
    hkBool m_partialGather;   // 0x39
};   // 0x40
