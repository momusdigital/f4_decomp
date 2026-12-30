// hknpCsAbstractJacGrid: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpCsJacRange;

class hknpCsAbstractJacGrid
{
public:
    hknpCsJacRange *at(int);

    int m_stride;   // 0x0
    int m_size;   // 0x4
    unsigned char *m_ranges;   // 0x8
};   // 0x10
