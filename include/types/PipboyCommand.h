// PipboyCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class PipboyCommandResult;

class PipboyCommand
{
public:
    virtual ~PipboyCommand();
    virtual void Init();
    virtual const PipboyCommandResult *DoValidate() const;
    virtual const PipboyCommandResult *DoExecute();
    const PipboyCommandResult *Validate();
    const PipboyCommandResult *Execute();

    const unsigned int uiId;   // 0x8
    const PipboyCommandResult *pValidationResult;   // 0x10
    const PipboyCommandResult *pExecutionResult;   // 0x18
    bool IsReadOnly;   // 0x20
};   // 0x28
