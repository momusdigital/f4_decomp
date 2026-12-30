// ToggleRadioStationCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class ToggleRadioStationCommand : public PipboyCommand
{
public:
    virtual ~ToggleRadioStationCommand();
    virtual const PipboyCommandResult *DoExecute();

    unsigned int uiRadioStationId;   // 0x28
};   // 0x30
