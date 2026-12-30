// CharacterEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/InputEvent.h"

class CharacterEvent : public InputEvent
{
public:
    virtual ~CharacterEvent();

    unsigned int uiChar;   // 0x28
};   // 0x30
