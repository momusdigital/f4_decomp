// ButtonEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IDEvent.h"

class ButtonEvent : public IDEvent
{
public:
    virtual ~ButtonEvent();
    void Init(int, int, int, float, float);
    float QAnalogValue() const;
    float QHeldDownSecs() const;
    bool QJustPressed() const;
    bool QHeldDown(float) const;
    bool QReleased(float) const;

    float fValue;   // 0x38
    float fHeldDownSecs;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetBSButtonCode() const;
};   // 0x40
