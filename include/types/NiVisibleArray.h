// NiVisibleArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSGeometry;

class NiVisibleArray
{
public:
    BSGeometry **m_ppkArray;   // 0x0
    unsigned int m_uiCurrentSize;   // 0x8
    unsigned int m_uiAllocatedSize;   // 0xc
    unsigned int m_uiGrowBy;   // 0x10
};   // 0x18
