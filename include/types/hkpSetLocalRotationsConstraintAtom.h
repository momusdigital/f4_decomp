// hkpSetLocalRotationsConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkRotationf.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkRotationf m_rotationA;   // 0x10
    hkRotationf m_rotationB;   // 0x40
};   // 0x70
