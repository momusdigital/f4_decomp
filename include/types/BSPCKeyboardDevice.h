// BSPCKeyboardDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSKeyboardDevice.h"

struct tagRAWINPUT;

class BSPCKeyboardDevice : public BSKeyboardDevice
{
public:
    virtual ~BSPCKeyboardDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Shutdown();
    virtual void ClearInputState();
    void ProcessWinPCRawInput(const tagRAWINPUT *);
    void ProcessWinPCCharInput(unsigned __int64, __int64);

    bool pPrevKeyboardStateA[256];   // 0x70
    bool pCurrKeyboardStateA[256];   // 0x170
};   // 0x270
