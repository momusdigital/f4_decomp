// hkpVelocityConstraintMotor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpLimitedForceConstraintMotor.h"

class hkpConstraintMotor;

class hkClass;
class hkpVelocityConstraintMotor : public hkpLimitedForceConstraintMotor
{
public:
    virtual ~hkpVelocityConstraintMotor();
    virtual hkpConstraintMotor *clone() const;

    float m_tau;   // 0x20
    float m_velocityTarget;   // 0x24
    hkBool m_useVelocityTargetFromConstraintTargets;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
