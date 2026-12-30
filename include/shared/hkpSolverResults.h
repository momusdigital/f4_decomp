#pragma once
#include "f4_common.h"

class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void init();
};
