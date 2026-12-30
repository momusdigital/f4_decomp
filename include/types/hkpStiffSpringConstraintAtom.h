// hkpStiffSpringConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    float m_length;   // 0x4
    float m_maxLength;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0xc
