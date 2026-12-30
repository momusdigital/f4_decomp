// hkpSolverInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

struct hkpSolverInfo
{
public:
    float m_padding;   // 0x0
    float m_tau;   // 0x4
    float m_damping;   // 0x8
    float m_frictionTau;   // 0xc
    hkVector4f m_globalAccelerationPerSubStep;   // 0x10
    hkVector4f m_globalAccelerationPerStep;   // 0x20
    hkVector4f m_integrateVelocityFactor;   // 0x30
    hkVector4f m_invIntegrateVelocityFactor;   // 0x40
    float m_dampDivTau;   // 0x50
    float m_tauDivDamp;   // 0x54
    float m_dampDivFrictionTau;   // 0x58
    float m_frictionTauDivDamp;   // 0x5c
    float m_contactRestingVelocity;   // 0x60
    __declspec(align(4)) uint8_t m_deactivationInfo[0xc0];   // hkpSolverInfo::DeactivationInfo[192], 0x64
    float m_deltaTime;   // 0x124
    float m_invDeltaTime;   // 0x128
    int m_numSteps;   // 0x12c
    int m_numMicroSteps;   // 0x130
    float m_invNumMicroSteps;   // 0x134
    float m_invNumSteps;   // 0x138
    hkBool m_forceCoherentConstraintOrderingInSolver;   // 0x13c
    unsigned char m_deactivationNumInactiveFramesSelectFlag[2];   // 0x13d
    unsigned char m_deactivationIntegrateCounter;   // 0x13f
    float m_maxConstraintViolationSqrd;   // 0x140
};   // 0x150
