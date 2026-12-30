// hknpBridgeConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
class hkpConstraintData;

struct hknpBridgeConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next();
    int numSolverResults() const;
    void init(hkpConstraintData *, bool);

    int m_numSolverResults;   // 0x4
    hkpConstraintData *m_constraintData;   // 0x8
    unsigned char m_padding[4];   // 0x10
};   // 0x18
