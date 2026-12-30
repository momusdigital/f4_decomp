// hknpVehicleDefaultVelocityDamper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleVelocityDamper.h"

class hknpVehicleDefaultVelocityDamper : public hknpVehicleVelocityDamper
{
public:
    virtual ~hknpVehicleDefaultVelocityDamper();

    float m_normalSpinDamping;   // 0x10
    float m_collisionSpinDamping;   // 0x14
    float m_collisionThreshold;   // 0x18
};   // 0x20
