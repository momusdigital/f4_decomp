// DeviceConnectEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/InputEvent.h"

class DeviceConnectEvent : public InputEvent
{
public:
    virtual ~DeviceConnectEvent();

    bool bConnected;   // 0x28
};   // 0x30
