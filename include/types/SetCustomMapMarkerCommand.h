// SetCustomMapMarkerCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PipboyCommand.h"

class PipboyCommandResult;

class SetCustomMapMarkerCommand : public PipboyCommand
{
public:
    virtual ~SetCustomMapMarkerCommand();
    virtual const PipboyCommandResult *DoExecute();

    float fPositionX;   // 0x28
    float fPositionY;   // 0x2c
    bool isLocalMap;   // 0x30
};   // 0x38
