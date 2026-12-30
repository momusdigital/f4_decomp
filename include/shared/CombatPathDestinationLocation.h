#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationPoint.h"

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class CombatPathDestinationLocation : public CombatPathDestinationPoint {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};
