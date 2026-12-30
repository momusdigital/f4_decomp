// IDEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/InputEvent.h"

class BSFixedString;

class IDEvent : public InputEvent
{
public:
    virtual ~IDEvent();
    virtual const BSFixedString &QUserEvent() const;
    const BSFixedString &QRawUserEvent() const;
    virtual bool HasIDCode() const;

    BSFixedString strUserEvent;   // 0x28
    int iIDCode;   // 0x30
    bool bDisabled;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QDisabled() const;
};   // 0x38
