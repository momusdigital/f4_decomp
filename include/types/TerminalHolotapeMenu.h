// TerminalHolotapeMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HolotapeMenu.h"

class TerminalHolotapeMenu : public HolotapeMenu
{
public:
    virtual ~TerminalHolotapeMenu();
    virtual void ProcessCancel();
};   // 0x108
