// BuildWorkStruct: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct KeyCenter2;

struct BuildWorkStruct
{
public:
    unsigned int m_nodeIdx;   // 0x0
    KeyCenter2 *m_singleBodyInfos;   // 0x8
    int m_numSingleBodies;   // 0x10
    int m_bufferSize;   // 0x14
};   // 0x18
