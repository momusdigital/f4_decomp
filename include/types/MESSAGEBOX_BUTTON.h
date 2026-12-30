// MESSAGEBOX_BUTTON: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"
#include "shared/TESCondition.h"

struct MESSAGEBOX_BUTTON
{
public:
    BGSLocalizedString Text;   // 0x0
    TESCondition Conditions;   // 0x8
};   // 0x10
