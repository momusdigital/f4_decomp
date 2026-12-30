// CursorMoveEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IDEvent.h"

class CursorMoveEvent : public IDEvent
{
public:
    virtual ~CursorMoveEvent();

    int iCursorPosX;   // 0x38
    int iCursorPosY;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init(int, int, int);
};   // 0x40
