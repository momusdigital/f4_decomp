// hkp2dAngConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct __declspec(align(2)) hkp2dAngConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_freeRotationAxis;   // 0x2
    unsigned char m_padding[12];   // 0x3
};   // 0x10
