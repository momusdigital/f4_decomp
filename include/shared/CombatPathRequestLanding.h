#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathSmartPointer.h"

// src: RTTI (CombatPathRequestLanding)
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPath;
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *);
    static unsigned int GetClassType();
    void LoadGame(BGSLoadGameBuffer *);
};
