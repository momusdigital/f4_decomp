// BSPCGamepadDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPCGamepadDeviceDelegate.h"

class BSPCGamepadDevice : public BSPCGamepadDeviceDelegate
{
public:
    virtual ~BSPCGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float, float);

    __declspec(align(8)) uint8_t PrevState[0x28];   // BSGamepadDevice::GamepadState<_XINPUT_STATE>, 0xb8
    __declspec(align(8)) uint8_t CurrState[0x28];   // BSGamepadDevice::GamepadState<_XINPUT_STATE>, 0xe0
};   // 0x108
