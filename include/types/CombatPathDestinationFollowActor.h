// CombatPathDestinationFollowActor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationActor.h"

class BGSLoadGameBuffer;

class BGSSaveGameBuffer;
class CombatPathDestinationFollowActor : public CombatPathDestinationActor
{
public:
    void LoadGame(BGSLoadGameBuffer *);

    float fAimHeading;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer *) const;
};   // 0x48
