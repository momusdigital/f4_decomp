// CombatTargetSelectorData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSWorldLocation.h"

class CombatTargetSelectorData
{
public:
    BGSWorldLocation AttackerWorldLocation;   // 0x0
    float fOptimalRange;   // 0x18
    float fAttackerOptimalOffensiveRange;   // 0x1c
    float fAttackerMaximumOffensiveRange;   // 0x20
    unsigned int uiCurrentTargetAttackerCount;   // 0x24
    bool bAttackerUsingMelee;   // 0x28
    bool bAttackerCanMove;   // 0x29
    bool bAttackerFocused;   // 0x2a
};   // 0x30
