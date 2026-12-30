#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 CombatCoverEdgeLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdgeLocation
{
public:
    unsigned short usCoverEdgeIndex;                             // +0x00
    unsigned short usCoverEdgeSegmentIndex;                      // +0x02
    float fCoverOffset;                                          // +0x04

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short QCoverEdgeIndex() const;
    unsigned short QCoverEdgeSegmentIndex() const;
    float QCoverOffset() const;
};
