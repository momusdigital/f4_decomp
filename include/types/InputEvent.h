// InputEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;

class InputEvent
{
public:
    // src: PC_PDB_2019
    enum HANDLED_RESULT
    {
        HR_UNHANDLED,
        HR_HANDLED_CONTINUE,
        HR_HANDLED_STOP,
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString &QUserEvent() const;
    void SetHandled_Continue() const;
    void SetHandled_Stop() const;

    int eDevice;   // 0x8
    int _DeviceID;   // 0xc
    int eEventType;   // 0x10
    InputEvent *pNext;   // 0x18
    unsigned int uiTimeCode;   // 0x20
    int eHandled;   // 0x24
};   // 0x28
