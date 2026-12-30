// hkpLimitedForceConstraintMotor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintMotor.h"

class hkClass;
class hkpLimitedForceConstraintMotor : public hkpConstraintMotor
{
public:
    virtual ~hkpLimitedForceConstraintMotor();

    float m_minForce;   // 0x18
    float m_maxForce;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x20
