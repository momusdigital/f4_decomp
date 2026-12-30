#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestination.h"
#include "shared/CombatPathRefOffset.h"

// src: RTTI (CombatPathDestinationRef)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *);
    int Update(CombatPath *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};
