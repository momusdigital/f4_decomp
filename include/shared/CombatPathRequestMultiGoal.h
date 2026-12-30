#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};
