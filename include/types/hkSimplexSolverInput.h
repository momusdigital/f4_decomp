// hkSimplexSolverInput: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

struct hkSurfaceConstraintInfo;

struct hkSimplexSolverInput
{
public:
    hkVector4f m_position;   // 0x0
    hkVector4f m_velocity;   // 0x10
    hkVector4f m_maxSurfaceVelocity;   // 0x20
    hkVector4f m_upVector;   // 0x30
    float m_deltaTime;   // 0x40
    float m_minDeltaTime;   // 0x44
    hkSurfaceConstraintInfo *m_constraints;   // 0x48
    int m_numConstraints;   // 0x50
};   // 0x60
