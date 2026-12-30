// hkpConstraintMotorInput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkpSolverResults.h"
#include "types/hkp1dBilateralConstraintStatus.h"

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus
{
public:
    __declspec(align(8)) uint8_t m_stepInfo[0x8];   // hkPadSpu<hkpConstraintQueryStepInfo const *>, 0x8
    hkpSolverResults m_lastResults;   // 0x10
    __declspec(align(4)) uint8_t m_deltaTarget[0x4];   // hkPadSpu<float>, 0x18
    __declspec(align(4)) uint8_t m_positionError[0x4];   // hkPadSpu<float>, 0x1c
};   // 0x20
