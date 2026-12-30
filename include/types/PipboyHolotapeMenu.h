// PipboyHolotapeMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HolotapeMenu.h"

class PipboyHolotapeMenu : public HolotapeMenu
{
public:
    virtual ~PipboyHolotapeMenu();
    virtual void ProcessCancel();

    bool bWasPipboyActive;   // 0x108
};   // 0x110
