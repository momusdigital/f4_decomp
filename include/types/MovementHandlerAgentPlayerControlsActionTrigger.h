// MovementHandlerAgentPlayerControlsActionTrigger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementHandlerAgent.h"

class BSFixedString;

class MovementHandlerAgentPlayerControlsActionTrigger : public MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgentPlayerControlsActionTrigger();
    static const BSFixedString &QClassAgentType();

    __declspec(align(4)) uint8_t MyHandle[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
};   // 0x28
