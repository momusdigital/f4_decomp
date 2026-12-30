// MovementMessageApproachingDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessageDoor.h"

class MovementMessageApproachingDoor : public MovementMessageDoor
{
public:
    virtual ~MovementMessageApproachingDoor();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
};   // 0x18
