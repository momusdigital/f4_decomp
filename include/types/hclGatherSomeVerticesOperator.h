// hclGatherSomeVerticesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;
class hclBufferUsageTracker;

class hclGatherSomeVerticesOperator : public hclOperator
{
public:
    virtual ~hclGatherSomeVerticesOperator();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    void executeCpu(const hclBuffer &, hclBuffer &) const;
    void _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    void _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;

    __declspec(align(8)) uint8_t m_vertexPairs[0x10];   // hkArray<hclGatherSomeVerticesOperator::VertexPair,hkContainerHeapAllocator>, 0x20
    unsigned int m_inputBufferIdx;   // 0x30
    unsigned int m_outputBufferIdx;   // 0x34
    hkBool m_gatherNormals;   // 0x38
};   // 0x40
