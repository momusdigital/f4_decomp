// hkpPulleyConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpPulleyConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkVector4f m_fixedPivotAinWorld;   // 0x10
    hkVector4f m_fixedPivotBinWorld;   // 0x20
    float m_ropeLength;   // 0x30
    float m_leverageOnBodyB;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x40
