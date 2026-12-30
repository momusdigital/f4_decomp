// BSPCGamepadDeviceHandler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGamepadDevice.h"

class BSPCGamepadDeviceDelegate;

class BSPCGamepadDeviceHandler : public BSGamepadDevice
{
public:
    virtual ~BSPCGamepadDeviceHandler();
    virtual void FindConnectedGamepadID();
    virtual void ClearInputState();

    BSPCGamepadDeviceDelegate *pCurrentPCGamePadDelegate;   // 0xb0
};   // 0xb8
