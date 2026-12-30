// BSVirtualKeyboardDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSKeyboardDevice.h"

class BSVirtualKeyboardDevice : public BSKeyboardDevice
{
public:
    virtual ~BSVirtualKeyboardDevice();
    virtual void Start(void *);
    virtual void Stop();
    virtual void UserCancelled();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
};   // 0x70
