// MovementMessageJump: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IPathFollowerAction.h"
#include "types/MovementMessage.h"

class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    virtual ~MovementMessageJump();
    static unsigned int GetClassType();

    float fJumpHeight;   // 0x18
    bool ClampJumpDistance;   // 0x1c
};   // 0x20
