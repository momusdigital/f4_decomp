// hclTriangleBuffer: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

struct hclTriangleBuffer
{
public:
    const void *m_bufferStart;   // 0x0
    unsigned int m_numElements;   // 0x8
    unsigned char m_stride;   // 0xc
    hkBool m_use16BitsIndices;   // 0xd
};   // 0x10
