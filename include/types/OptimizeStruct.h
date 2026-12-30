// OptimizeStruct: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hkAabb16.h"

struct OptimizeStruct
{
public:
    hkAabb16 m_centerSpace;   // 0x0
    int m_leafStartIdx;   // 0x10
    int m_numLeaves;   // 0x14
    unsigned int m_internalNodeIdx;   // 0x18
    int m_childIdx;   // 0x1c
};   // 0x20
