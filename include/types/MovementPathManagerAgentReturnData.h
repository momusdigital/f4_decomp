// MovementPathManagerAgentReturnData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"

struct MovementPathManagerAgentReturnData
{
public:
    // src: PC_PDB_2019
    enum AGENT_RESULT
    {
        CONTINUE_PATHING,
        SHOULD_STOP,
        SHOULD_WAIT,
        SHOULD_REPATH,
        SHOULD_FAIL,
    };

    int eResult;   // 0x0
    BSPathingLocation FailureLocation;   // 0x8
    float fFailureRadius;   // 0x38
};   // 0x40
