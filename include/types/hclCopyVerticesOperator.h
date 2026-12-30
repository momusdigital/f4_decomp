// hclCopyVerticesOperator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclOperator.h"
#include "types/hkBool.h"

class hclBuffer;
struct hkResult;

class hkClass;
class hclCopyVerticesOperator : public hclOperator
{
public:
    virtual ~hclCopyVerticesOperator();
    hkResult executeCpu(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_simd_P(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_float_P(const hclBuffer &, const hclBuffer &) const;
    hkResult _execute_float_PN(const hclBuffer &, const hclBuffer &) const;

    unsigned int m_inputBufferIdx;   // 0x20
    unsigned int m_outputBufferIdx;   // 0x24
    unsigned int m_numberOfVertices;   // 0x28
    unsigned int m_startVertexIn;   // 0x2c
    unsigned int m_startVertexOut;   // 0x30
    hkBool m_copyNormals;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x38
