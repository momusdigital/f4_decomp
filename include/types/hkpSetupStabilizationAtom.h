// hkpSetupStabilizationAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkBool m_enabled;   // 0x2
    unsigned char m_padding[1];   // 0x3
    float m_maxLinImpulse;   // 0x4
    float m_maxAngImpulse;   // 0x8
    float m_maxAngle;   // 0xc
};   // 0x10
