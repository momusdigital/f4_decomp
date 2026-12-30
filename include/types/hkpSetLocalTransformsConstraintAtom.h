// hkpSetLocalTransformsConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTransformf.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};   // 0x90
