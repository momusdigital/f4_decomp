#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};
