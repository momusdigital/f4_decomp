// hknpConstraintCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpConstraintCinfo
{
public:
    __declspec(align(8)) uint8_t m_constraintData[0x8];   // hkRefPtr<hkpConstraintData>, 0x0
    hknpBodyId m_bodyA;   // 0x8
    hknpBodyId m_bodyB;   // 0xc
    uint8_t m_flags[0x1];   // hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>, 0x10
};   // 0x18
