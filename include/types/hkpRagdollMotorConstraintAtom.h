// hkpRagdollMotorConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkMatrix3f.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
class hkpConstraintMotor;

struct hkpConstraintInfo;
struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkBool m_isEnabled;   // 0x2
    short m_initializedOffset;   // 0x4
    short m_previousTargetAnglesOffset;   // 0x6
    hkMatrix3f m_target_bRca;   // 0x10
    hkpConstraintMotor *m_motors[3];   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x60
