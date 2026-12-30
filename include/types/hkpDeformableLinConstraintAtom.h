// hkpDeformableLinConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkpConstraintAtom.h"

class hkSimdFloat32;
class hkVector4f;
struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpDeformableLinConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    const hkSimdFloat32 getMaxDistance() const;
    const hkVector4f &getOffset() const;
    const hkVector4f &getYieldStrengthDiag() const;
    const hkVector4f &getYieldStrengthOffDiag() const;
    const hkVector4f &getUltimateStrengthDiag() const;
    const hkVector4f &getUltimateStrengthOffDiag() const;

    hkVector4f m_offset;   // 0x10
    hkVector4f m_yieldStrengthDiag;   // 0x20
    hkVector4f m_yieldStrengthOffDiag;   // 0x30
    hkVector4f m_ultimateStrengthDiag;   // 0x40
    hkVector4f m_ultimateStrengthOffDiag;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x60
