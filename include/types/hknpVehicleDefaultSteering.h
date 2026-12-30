// hknpVehicleDefaultSteering: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleSteering.h"

class hknpVehicleDefaultSteering : public hknpVehicleSteering
{
public:
    virtual ~hknpVehicleDefaultSteering();
    virtual void calcMainSteeringAngle();

    float m_maxSteeringAngle;   // 0x10
    float m_maxSpeedFullSteeringAngle;   // 0x14
    __declspec(align(8)) uint8_t m_doesWheelSteer[0x10];   // hkArray<hkBool,hkContainerHeapAllocator>, 0x18
};   // 0x28
