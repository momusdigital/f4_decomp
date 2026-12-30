// hknpVehicleDriverInputAnalogStatus: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hknpVehicleDriverInputStatus.h"

class hknpVehicleDriverInputAnalogStatus : public hknpVehicleDriverInputStatus
{
public:
    virtual ~hknpVehicleDriverInputAnalogStatus();

    float m_positionX;   // 0x10
    float m_positionY;   // 0x14
    hkBool m_handbrakeButtonPressed;   // 0x18
    hkBool m_reverseButtonPressed;   // 0x19
};   // 0x20
