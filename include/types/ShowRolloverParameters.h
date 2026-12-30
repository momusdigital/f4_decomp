// ShowRolloverParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class ShowRolloverParameters
{
public:
    BSFixedString RolloverNoun;   // 0x0
    BSFixedString ActivateButtonText;   // 0x8
    BSFixedString ActivateButtonTextSecondary;   // 0x10
    bool ActivateButtonEnabled;   // 0x18
    bool SecondaryButtonEnabled;   // 0x19
    bool Holotape;   // 0x1a
    bool Legendary;   // 0x1b
    bool TaggedForSearch;   // 0x1c
    int InputContextOverride;   // 0x20
};   // 0x28
