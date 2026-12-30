#pragma once
#include "f4_common.h"

class CombatPath;
class CombatPathRequestFlight {
public:
    CombatPathRequestFlight();
    char data[0x08];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *);
    static unsigned int GetClassType();
};
