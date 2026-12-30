// MovementMessageNewPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessagePathEvent.h"

class BSPathingStreamRead;

class MovementMessageNewPath : public MovementMessagePathEvent
{
public:
    virtual ~MovementMessageNewPath();
    virtual void Read(BSPathingStreamRead &);
    static unsigned int GetClassType();

    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x18
};   // 0x20
