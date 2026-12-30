#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathDestinationNone)
class CombatPath;
class CombatPathDestinationNone {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *) const;
    static unsigned int GetClassType();
};
