// hknpVehicleDefaultEngine: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleEngine.h"

class hknpVehicleDefaultEngine : public hknpVehicleEngine
{
public:
    virtual ~hknpVehicleDefaultEngine();

    float m_minRPM;   // 0x10
    float m_optRPM;   // 0x14
    float m_maxRPM;   // 0x18
    float m_maxTorque;   // 0x1c
    float m_torqueFactorAtMinRPM;   // 0x20
    float m_torqueFactorAtMaxRPM;   // 0x24
    float m_resistanceFactorAtMinRPM;   // 0x28
    float m_resistanceFactorAtOptRPM;   // 0x2c
    float m_resistanceFactorAtMaxRPM;   // 0x30
    float m_clutchSlipRPM;   // 0x34
};   // 0x38
