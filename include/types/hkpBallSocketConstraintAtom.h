// hkpBallSocketConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkUFloat8.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    uint8_t m_solvingMethod[0x1];   // hkEnum<enum hkpConstraintAtom::SolvingMethod,unsigned char>, 0x2
    unsigned char m_bodiesToNotify;   // 0x3
    hkUFloat8 m_velocityStabilizationFactor;   // 0x4
    hkBool m_enableLinearImpulseLimit;   // 0x5
    float m_breachImpulse;   // 0x8
    float m_inertiaStabilizationFactor;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x10
