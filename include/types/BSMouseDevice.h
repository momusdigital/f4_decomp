// BSMouseDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSInputDevice.h"

class BSMouseDevice : public BSInputDevice
{
public:
    virtual ~BSMouseDevice();
    virtual void Initialize();
    virtual void Poll(float);
};   // 0x70
