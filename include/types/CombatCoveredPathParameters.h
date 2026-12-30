// CombatCoveredPathParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatCoveredPathParameters
{
public:
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    float fAdvanceDistance;   // 0x0
    float fStopDistance;   // 0x4
    float fActorHeading;   // 0x8
    unsigned int uiCoverKey;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QStopDistance() const;
};   // 0x10
