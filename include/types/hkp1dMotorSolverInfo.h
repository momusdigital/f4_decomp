// hkp1dMotorSolverInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkp1dMotorSolverInfo
{
public:
    float m_maxImpulsePerSubstep;   // 0x0
    float m_minImpulsePerSubstep;   // 0x4
    float m_velocity;   // 0x8
    float m_tau;   // 0xc
    float m_damping;   // 0x10
};   // 0x14
