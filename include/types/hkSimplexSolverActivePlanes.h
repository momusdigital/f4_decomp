// hkSimplexSolverActivePlanes: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkSurfaceConstraintInfo;
struct hkSurfaceConstraintInteraction;

struct hkSimplexSolverActivePlanes
{
public:
    int m_index;   // 0x0
    const hkSurfaceConstraintInfo *m_constraint;   // 0x8
    hkSurfaceConstraintInteraction *m_interaction;   // 0x10
};   // 0x18
