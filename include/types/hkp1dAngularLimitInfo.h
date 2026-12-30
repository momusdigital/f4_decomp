// hkp1dAngularLimitInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkp1dAngularLimitInfo
{
public:
    hkVector4f m_constrainedDofW;   // 0x0
    __declspec(align(4)) uint8_t m_min[0x4];   // hkPadSpu<float>, 0x10
    __declspec(align(4)) uint8_t m_max[0x4];   // hkPadSpu<float>, 0x14
    __declspec(align(4)) uint8_t m_computedAngle[0x4];   // hkPadSpu<float>, 0x18
    __declspec(align(4)) uint8_t m_tau[0x4];   // hkPadSpu<float>, 0x1c
};   // 0x20
