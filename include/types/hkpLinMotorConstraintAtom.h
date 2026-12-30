// hkpLinMotorConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
struct hkpConstraintInfo;
class hkpConstraintMotor;

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;

    hkBool m_isEnabled;   // 0x2
    unsigned char m_motorAxis;   // 0x3
    short m_initializedOffset;   // 0x4
    short m_previousTargetPositionOffset;   // 0x6
    float m_targetPosition;   // 0x8
    hkpConstraintMotor *m_motor;   // 0x10
};   // 0x18
