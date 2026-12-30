// hknpSolverStep: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"

struct hknpSolverInfo;

struct hknpSolverStep
{
public:
    void init(const hknpSolverInfo &, int, int);
    unsigned int isFirstIteration() const;
    unsigned int isLastIteration() const;

    __declspec(align(4)) uint8_t m_currentStep[0x4];   // hkPadSpu<int>, 0x0
    hkSimdFloat32 m_intregratePositionFactor;   // 0x10
    __declspec(align(4)) uint8_t m_flags[0x4];   // hkPadSpu<int>, 0x20
};   // 0x30
