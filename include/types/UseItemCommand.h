// UseItemCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class UseItemCommand : public PipboyCommand
{
public:
    virtual ~UseItemCommand();
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();

    unsigned int uiItemHandleId;   // 0x28
    unsigned int uiStackId;   // 0x2c
    unsigned int uiInventoryVersion;   // 0x30
};   // 0x38
