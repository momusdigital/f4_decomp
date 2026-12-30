// hkpConstraintMotor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkpConstraintMotor : public hkReferencedObject
{
public:
    virtual ~hkpConstraintMotor();
    virtual hkpConstraintMotor *clone() const;

    uint8_t m_type[0x1];   // hkEnum<enum hkpConstraintMotor::MotorType,signed char>, 0x10
};   // 0x18
