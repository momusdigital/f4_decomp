// hkpSolverElemTemp: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkpSolverElemTemp
{
public:
    union
    {
        float m_impulseApplied;   // 0x0
        float m_usedImpulseFactor;   // 0x0
    };
};   // 0x4
