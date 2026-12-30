// CombatNavmeshSearchNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFastNavmeshTriLocation.h"

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;   // 0x20
    unsigned short usUserData;   // 0x24
    unsigned char ucGoalIndex;   // 0x26
    uint8_t Flags[0x1];   // CombatFlagsT<char>, 0x27

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short QUserData() const;
    void SetUserData(unsigned short);
};   // 0x28
