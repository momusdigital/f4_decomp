// hkpCogWheelConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpConstraintInfo;
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    float m_cogWheelRadiusA;   // 0x4
    float m_cogWheelRadiusB;   // 0x8
    hkBool m_isScrew;   // 0xc
    signed char m_memOffsetToInitialAngleOffset;   // 0xd
    signed char m_memOffsetToPrevAngle;   // 0xe
    signed char m_memOffsetToRevolutionCounter;   // 0xf

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addToConstraintInfo(hkpConstraintInfo &) const;
};   // 0x10
