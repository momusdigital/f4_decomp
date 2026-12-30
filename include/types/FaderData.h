// FaderData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUIMessageData.h"

struct FaderData : public IUIMessageData
{
public:
    virtual ~FaderData();

    __declspec(align(8)) uint8_t spCallback[0x8];   // BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>, 0x18
    unsigned int DataFlags;   // 0x20
    float fMinSeconds;   // 0x24
    float fFadeDurationSecs;   // 0x28
    unsigned char ucFaderDepth;   // 0x2c
    bool bFadeOut;   // 0x2d
    bool bBlackFade;   // 0x2e
    bool bRemainVisible;   // 0x2f
    bool bFreezeFrame;   // 0x30
    bool bBlockPlayerInput;   // 0x31

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init();
};   // 0x38
