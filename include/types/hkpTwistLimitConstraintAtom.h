// hkpTwistLimitConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_isEnabled;   // 0x2
    unsigned char m_twistAxis;   // 0x3
    unsigned char m_refAxis;   // 0x4
    float m_minAngle;   // 0x8
    float m_maxAngle;   // 0xc
    float m_angularLimitsTauFactor;   // 0x10
    unsigned char m_padding[12];   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x20
