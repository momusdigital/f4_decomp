// hkSimplexSolverOutput: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

struct hkSurfaceConstraintInteraction;

struct hkSimplexSolverOutput
{
public:
    hkVector4f m_position;   // 0x0
    hkVector4f m_velocity;   // 0x10
    float m_deltaTime;   // 0x20
    hkSurfaceConstraintInteraction *m_planeInteractions;   // 0x28
};   // 0x30
