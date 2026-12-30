// ThumbstickDirectionHandler: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ThumbstickDirectionHandler
{
public:
    void HandleThumbstickEvent(float, float, float, int &, int &);
    bool ShouldSendRepeatEvent(float);

    float fRepeatTimer;   // 0x0
    float fLongRepeatRate;   // 0x4
    float fShortRepeatRate;   // 0x8
    int eLastPressedDir;   // 0xc
    unsigned int uiNumRepeats;   // 0x10
    float fHeldTime;   // 0x14
    bool bRepeat;   // 0x18
    bool bDebounce;   // 0x19

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetRepeatRates(float, float);
};   // 0x1c
