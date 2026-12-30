// hkp1dLinearLimitInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkp1dLinearBilateralConstraintInfo.h"

class hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo
{
public:
    __declspec(align(4)) uint8_t m_min[0x4];   // hkPadSpu<float>, 0x30
    __declspec(align(4)) uint8_t m_max[0x4];   // hkPadSpu<float>, 0x34
};   // 0x40
