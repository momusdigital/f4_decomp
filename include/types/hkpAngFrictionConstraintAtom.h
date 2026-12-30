// hkpAngFrictionConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;
struct hkpConstraintInfo;

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;

    unsigned char m_isEnabled;   // 0x2
    unsigned char m_firstFrictionAxis;   // 0x3
    unsigned char m_numFrictionAxes;   // 0x4
    float m_maxFrictionTorque;   // 0x8
    unsigned char m_padding[4];   // 0xc
};   // 0x10
