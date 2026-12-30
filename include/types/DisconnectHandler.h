// DisconnectHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSInputEventUser.h"

class DeviceConnectEvent;
class InputEvent;

struct DisconnectHandler : public BSInputEventUser
{
public:
    virtual ~DisconnectHandler();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const DeviceConnectEvent *);
};   // 0x10
