// ThumbstickEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IDEvent.h"

class ThumbstickEvent : public IDEvent
{
public:
    // src: PC_PDB_2019
    enum THUMBSTICK_ID
    {
        TI_LEFT = 0xb,
        TI_RIGHT,
    };

    virtual ~ThumbstickEvent();

    float fXValue;   // 0x38
    float fYValue;   // 0x3c
    int ePrevDir;   // 0x40
    int eCurrDir;   // 0x44

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init(int, int, float, float, int, int);
};   // 0x48
