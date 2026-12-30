// SortInventoryCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class SortInventoryCommand : public PipboyCommand
{
public:
    virtual ~SortInventoryCommand();
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();

    int CurrentFilterIndex;   // 0x28
};   // 0x30
