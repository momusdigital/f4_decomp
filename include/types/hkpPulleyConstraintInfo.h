// hkpPulleyConstraintInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkpPulleyConstraintInfo
{
public:
    hkVector4f m_positionA;   // 0x0
    hkVector4f m_positionB;   // 0x10
    hkVector4f m_pulleyPivotA;   // 0x20
    hkVector4f m_pulleyPivotB;   // 0x30
    __declspec(align(4)) uint8_t m_ropeLength[0x4];   // hkPadSpu<float>, 0x40
    __declspec(align(4)) uint8_t m_leverageOnBodyB[0x4];   // hkPadSpu<float>, 0x44
};   // 0x50
