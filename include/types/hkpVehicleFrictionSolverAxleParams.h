// hkpVehicleFrictionSolverAxleParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkpVelocityAccumulator;

struct hkpVehicleFrictionSolverAxleParams
{
public:
    hkVector4f m_contactPointWs;   // 0x0
    hkVector4f m_constraintNormalWs;   // 0x10
    hkVector4f m_forwardDirWs;   // 0x20
    hkpVelocityAccumulator *m_groundObject;   // 0x30
    hkpVelocityAccumulator *m_groundObjectAtLastIntegration;   // 0x38
    float m_frictionCoefficient;   // 0x40
    float m_viscosityFrictionCoefficient;   // 0x44
    float m_maxFrictionCoefficient;   // 0x48
    float m_wheelDownForce;   // 0x4c
    float m_forwardForce;   // 0x50
    float m_slipVelocityFactor;   // 0x54
    unsigned char m_wheelFixed;   // 0x58
};   // 0x60
