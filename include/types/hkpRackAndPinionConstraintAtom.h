// hkpRackAndPinionConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    float m_pinionRadiusOrScrewPitch;   // 0x4
    hkBool m_isScrew;   // 0x8
    signed char m_memOffsetToInitialAngleOffset;   // 0x9
    signed char m_memOffsetToPrevAngle;   // 0xa
    signed char m_memOffsetToRevolutionCounter;   // 0xb
    unsigned char m_padding[4];   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x10
