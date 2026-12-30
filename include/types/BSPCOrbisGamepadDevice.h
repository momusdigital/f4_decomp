// BSPCOrbisGamepadDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPCGamepadDeviceDelegate.h"

class BSPCOrbisGamepadDevice : public BSPCGamepadDeviceDelegate
{
public:
    virtual ~BSPCOrbisGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float, float);

    __declspec(align(8)) uint8_t PrevState[0x90];   // BSGamepadDevice::GamepadState<ScePadData>, 0xb8
    __declspec(align(8)) uint8_t CurrState[0x90];   // BSGamepadDevice::GamepadState<ScePadData>, 0x148
};   // 0x1d8
