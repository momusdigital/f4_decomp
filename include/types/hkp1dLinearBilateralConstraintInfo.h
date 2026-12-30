// hkp1dLinearBilateralConstraintInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkp1dLinearBilateralConstraintInfo
{
public:
    hkVector4f m_pivotA;   // 0x0
    hkVector4f m_pivotB;   // 0x10
    hkVector4f m_constrainedDofW;   // 0x20
};   // 0x30
