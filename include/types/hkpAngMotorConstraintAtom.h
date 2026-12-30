// hkpAngMotorConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
struct hkpConstraintInfo;
class hkpConstraintMotor;

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;

    hkBool m_isEnabled;   // 0x2
    unsigned char m_motorAxis;   // 0x3
    short m_initializedOffset;   // 0x4
    short m_previousTargetAngleOffset;   // 0x6
    short m_correspondingAngLimitSolverResultOffset;   // 0x8
    float m_targetAngle;   // 0xc
    hkpConstraintMotor *m_motor;   // 0x10
    unsigned char m_padding[12];   // 0x18
};   // 0x28
