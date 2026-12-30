// CombatConnectedCoverLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatCoverEdgeLocation.h"

class CombatConnectedCoverLocation : public CombatCoverEdgeLocation
{
public:
    float fDistance;   // 0x8
    unsigned char ucDirection;   // 0xc
};   // 0x10
