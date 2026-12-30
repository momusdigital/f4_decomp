// BSSpringState: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSSpringState
{
public:
    float Update(const float, const float, const float);

    float m_SpringConstant;   // 0x0
    float m_IN_ValueToSmooth;   // 0x4
    float m_Current;   // 0x8
    float m_Equilibrium;   // 0xc
    float m_Velocity;   // 0x10
};   // 0x14
