#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathRequestStraightPath)
class CombatPath;
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Start(CombatPath *);
    bool Build(CombatPath *);
    static unsigned int GetClassType();
};
