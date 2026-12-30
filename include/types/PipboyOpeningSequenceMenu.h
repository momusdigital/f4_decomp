// PipboyOpeningSequenceMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GenericMenu.h"

class PipboyOpeningSequenceMenu : public GenericMenu
{
public:
    virtual ~PipboyOpeningSequenceMenu();
    virtual void HideGenericMenu();
};   // 0xf0
