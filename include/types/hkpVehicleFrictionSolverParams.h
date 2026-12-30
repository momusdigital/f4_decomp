// hkpVehicleFrictionSolverParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpVehicleFrictionSolverAxleParams.h"
#include "types/hkpVelocityAccumulator.h"

struct hkpVehicleFrictionSolverParams
{
public:
    hkpVehicleFrictionSolverAxleParams m_axleParams[2];   // 0x0
    float m_maxVelocityForPositionalFriction;   // 0xc0
    hkpVelocityAccumulator m_chassis;   // 0xd0
    hkpVelocityAccumulator m_chassisAtLastIntegration;   // 0x150
};   // 0x1d0
