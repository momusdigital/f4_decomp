// hkp1dLinearFrictionInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkp1dLinearFrictionInfo
{
public:
    hkVector4f m_pivot;   // 0x0
    hkVector4f m_constrainedDofW;   // 0x10
    __declspec(align(4)) uint8_t m_maxFrictionForce[0x4];   // hkPadSpu<float>, 0x20
    __declspec(align(8)) uint8_t m_lastSolverResults[0x8];   // hkPadSpu<hkpSolverResults *>, 0x28
};   // 0x30
