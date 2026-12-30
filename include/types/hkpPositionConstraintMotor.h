// hkpPositionConstraintMotor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpLimitedForceConstraintMotor.h"

class hkClass;
class hkpConstraintMotor;

class hkpPositionConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    virtual ~hkpPositionConstraintMotor();
    static const hkClass &staticClass();
    virtual hkpConstraintMotor *clone() const;

    float m_tau;   // 0x20
    float m_damping;   // 0x24
    float m_proportionalRecoveryVelocity;   // 0x28
    float m_constantRecoveryVelocity;   // 0x2c
};   // 0x30
