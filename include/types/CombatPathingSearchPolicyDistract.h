// CombatPathingSearchPolicyDistract: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathingSearchPolicyFlank.h"

class CombatNavmeshSearch;
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank
{
public:
    static unsigned int GetClassType();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Setup(CombatNavmeshSearch *);
};   // 0x58
