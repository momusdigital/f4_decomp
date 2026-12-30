// ClearIdleCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class ClearIdleCommand : public PipboyCommand
{
public:
    virtual ~ClearIdleCommand();
    virtual const PipboyCommandResult *DoExecute();
};   // 0x28
