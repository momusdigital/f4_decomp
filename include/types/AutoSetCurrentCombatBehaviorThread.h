// AutoSetCurrentCombatBehaviorThread: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CombatBehaviorThread;

struct AutoSetCurrentCombatBehaviorThread
{
public:
    CombatBehaviorThread *pPreviousThread;   // 0x0
};   // 0x8
