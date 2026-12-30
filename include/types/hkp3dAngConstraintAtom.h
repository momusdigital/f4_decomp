// hkp3dAngConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkp3dAngConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_padding[14];   // 0x2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x10
