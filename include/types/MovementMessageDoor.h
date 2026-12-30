// MovementMessageDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class MovementMessageDoor : public MovementMessage
{
public:
    virtual ~MovementMessageDoor();

    __declspec(align(8)) uint8_t spDoor[0x8];   // BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>, 0x10
};   // 0x18
