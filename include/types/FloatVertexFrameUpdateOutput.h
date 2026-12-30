// FloatVertexFrameUpdateOutput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hclVectorBuffer;
class hkVector4f;

class FloatVertexFrameUpdateOutput
{
public:
    static void setVector(void *, const hkVector4f &, const hclVectorBuffer &);
    static void setVector(unsigned short, const hkVector4f &, const hclVectorBuffer &);
};   // 0x1
