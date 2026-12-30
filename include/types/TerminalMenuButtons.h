// TerminalMenuButtons: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class UIMessage;

class TerminalMenuButtons : public GameMenuBase
{
public:
    virtual ~TerminalMenuButtons();
    virtual void MapCodeObjectFunctions();
    virtual int ProcessMessage(UIMessage &);
};   // 0xe0
