// hkpAngConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
struct hkpConstraintInfo;

struct hkpAngConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;

    unsigned char m_firstConstrainedAxis;   // 0x2
    unsigned char m_numConstrainedAxes;   // 0x3
    unsigned char m_padding[12];   // 0x4
};   // 0x10
