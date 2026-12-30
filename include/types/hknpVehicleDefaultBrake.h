// hknpVehicleDefaultBrake: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleBrake.h"

class hknpVehicleDefaultBrake : public hknpVehicleBrake
{
public:
    virtual ~hknpVehicleDefaultBrake();

    __declspec(align(8)) uint8_t m_wheelBrakingProperties[0x10];   // hkArray<hknpVehicleDefaultBrake::WheelBrakingProperties,hkContainerHeapAllocator>, 0x10
    float m_wheelsMinTimeToBlock;   // 0x20
};   // 0x28
