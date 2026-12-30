// ToggleComponentFavoriteCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class ToggleComponentFavoriteCommand : public PipboyCommand
{
public:
    virtual ~ToggleComponentFavoriteCommand();
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();

    unsigned int uiInventoryVersion;   // 0x28
    unsigned int uiComponentID;   // 0x2c
};   // 0x30
