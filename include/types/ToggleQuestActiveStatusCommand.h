// ToggleQuestActiveStatusCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class ToggleQuestActiveStatusCommand : public PipboyCommand
{
public:
    virtual ~ToggleQuestActiveStatusCommand();
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();

    unsigned int uiQuestId;   // 0x28
    unsigned int uiInstanceId;   // 0x2c
    int eQuestType;   // 0x30
};   // 0x38
