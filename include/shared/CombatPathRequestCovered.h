#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathIntrusivePointer.h"
#include "shared/CombatPathPolicyPointer.h"
#include "shared/CombatPathSmartPointer.h"

// src: RTTI (CombatPathRequestCovered)
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType();
};
