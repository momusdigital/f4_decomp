// BSTGlobalEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSTGlobalEvent();

    __declspec(align(8)) uint8_t EventSourceSDMKiller[0x58];   // BSTGlobalEvent::KillSDMEventSource, 0x10
};   // 0x68
