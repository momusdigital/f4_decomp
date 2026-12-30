#pragma once
#include "f4_common.h"

class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class CombatProblematicTargets
{
public:
    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadFormBuffer *);
};
