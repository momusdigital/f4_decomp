// hkp1dConstraintMotorInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkp1dConstraintMotorInfo
{
public:
    __declspec(align(4)) uint8_t m_targetPosition[0x4];   // hkPadSpu<float>, 0x0
    __declspec(align(4)) uint8_t m_targetVelocity[0x4];   // hkPadSpu<float>, 0x4
    __declspec(align(4)) uint8_t m_maxForce[0x4];   // hkPadSpu<float>, 0x8
    __declspec(align(4)) uint8_t m_minForce[0x4];   // hkPadSpu<float>, 0xc
    __declspec(align(4)) uint8_t m_tau[0x4];   // hkPadSpu<float>, 0x10
    __declspec(align(4)) uint8_t m_damping[0x4];   // hkPadSpu<float>, 0x14
};   // 0x18
