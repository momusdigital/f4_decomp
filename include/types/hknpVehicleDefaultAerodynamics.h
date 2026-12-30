// hknpVehicleDefaultAerodynamics: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpVehicleAerodynamics.h"

class hknpVehicleDefaultAerodynamics : public hknpVehicleAerodynamics
{
public:
    virtual ~hknpVehicleDefaultAerodynamics();
    virtual float calcAerodynamicDrag(float) const;
    virtual float calcAerodynamicLift(float) const;

    float m_airDensity;   // 0x10
    float m_frontalArea;   // 0x14
    float m_dragCoefficient;   // 0x18
    float m_liftCoefficient;   // 0x1c
    hkVector4f m_extraGravityws;   // 0x20
};   // 0x30
