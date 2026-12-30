// MovementMessagePathEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class BSPathingStreamRead;

class MovementMessagePathEvent : public MovementMessage
{
public:
    virtual ~MovementMessagePathEvent();
    virtual void Read(BSPathingStreamRead &);

    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x10
};   // 0x18
