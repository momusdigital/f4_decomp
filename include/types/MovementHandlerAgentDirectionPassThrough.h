// MovementHandlerAgentDirectionPassThrough: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;
struct MovementHandlerAgentUpdateDataSmallDelta;

class MovementHandlerAgentDirectionPassThrough : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentDirectionPassThrough();
    static const BSFixedString &QClassAgentType();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0x20
