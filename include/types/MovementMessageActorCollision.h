// MovementMessageActorCollision: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementMessage.h"

class MovementMessageActorCollision : public MovementMessage
{
public:
    virtual ~MovementMessageActorCollision();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();

    __declspec(align(4)) uint8_t hOtherActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x10
};   // 0x18
