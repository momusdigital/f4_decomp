// hkpSpringDamperConstraintMotor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpLimitedForceConstraintMotor.h"

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    virtual ~hkpSpringDamperConstraintMotor();

    float m_springConstant;   // 0x20
    float m_springDamping;   // 0x24
};   // 0x28
