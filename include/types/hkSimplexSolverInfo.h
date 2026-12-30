// hkSimplexSolverInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"
#include "types/hkSimplexSolverActivePlanes.h"

struct hkSimplexSolverInput;
struct hkSimplexSolverOutput;

struct hkSimplexSolverInfo
{
public:
    hkSimplexSolverActivePlanes m_supportPlanes[4];   // 0x0
    int m_numSupportPlanes;   // 0x60
    hkSimdFloat32 m_currentTime;   // 0x70
    const hkSimplexSolverInput *m_input;   // 0x80
    hkSimplexSolverOutput *m_output;   // 0x88
};   // 0x90
