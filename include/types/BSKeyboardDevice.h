// BSKeyboardDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSInputDevice.h"

class NiBinaryStream;

class BSKeyboardDevice : public BSInputDevice
{
public:
    virtual ~BSKeyboardDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    void LoadLocaleDiffsFromStream(NiBinaryStream &);
};   // 0x70
