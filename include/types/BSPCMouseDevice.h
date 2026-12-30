// BSPCMouseDevice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSMouseDevice.h"

struct tagRAWINPUT;

class BSPCMouseDevice : public BSMouseDevice
{
public:
    virtual ~BSPCMouseDevice();
    virtual void Initialize();
    virtual void Poll(float);
    void ProcessWinPCRawInput(const tagRAWINPUT *);
    void ProcessWinPCStandardInput(unsigned __int64, __int64);

    unsigned char byPrevButtonFlags;   // 0x70
    unsigned char byCurrButtonFlags;   // 0x71
    short sWheelDelta;   // 0x72
    long lAccumMouseMoveX;   // 0x74
    long lAccumMouseMoveY;   // 0x78
    int uiCurrCursorPosX;   // 0x7c
    int uiCurrCursorPosY;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void PerFrameReset();
};   // 0x88
