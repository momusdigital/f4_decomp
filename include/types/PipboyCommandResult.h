// PipboyCommandResult: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class PipboyCommandResult
{
public:
    virtual ~PipboyCommandResult();
    virtual void Serialize();

    const unsigned int uiCommandId;   // 0x8
    const bool bSucceeded;   // 0xc
    const bool bShouldReply;   // 0xd
};   // 0x10
