// hknpVehicleDefaultAnalogDriverInput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hknpVehicleDriverInput.h"

class hknpVehicleDefaultAnalogDriverInput : public hknpVehicleDriverInput
{
public:
    virtual ~hknpVehicleDefaultAnalogDriverInput();
    virtual void calcAcceleratorInput();
    virtual void calcBrakeInput();
    virtual void calcTryingToReverse();
    virtual void calcSteeringInput();

    float m_slopeChangePointX;   // 0x10
    float m_initialSlope;   // 0x14
    float m_deadZone;   // 0x18
    hkBool m_autoReverse;   // 0x1c
};   // 0x20
