// MovementMessagePathComplete: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessagePathEvent.h"

class MovementMessagePathComplete : public MovementMessagePathEvent
{
public:
    virtual ~MovementMessagePathComplete();

    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x20
