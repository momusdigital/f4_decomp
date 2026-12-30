// BSPCGamepadDeviceDelegate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGamepadDevice.h"

class BSPCGamepadDeviceHandler;

class BSPCGamepadDeviceDelegate : public BSGamepadDevice
{
public:
    virtual ~BSPCGamepadDeviceDelegate();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float, float);

    BSPCGamepadDeviceHandler *pGamepadDeviceHandler;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDeviceID(unsigned int);
    void SetConnectedState(bool);
    void SetGamepadDeviceHandler(BSPCGamepadDeviceHandler *);
};   // 0xb8
