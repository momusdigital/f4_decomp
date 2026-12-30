// hkMT19937RandomGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMT19937RandomGenerator
{
public:
    void initialize(unsigned int);
    unsigned int getRand();
    void generateNumbers();

    unsigned short m_index;   // 0x0
    unsigned int *m_state;   // 0x8
};   // 0x10
