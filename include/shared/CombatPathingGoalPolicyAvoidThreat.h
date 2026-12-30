#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    void SaveGame(BGSSaveGameBuffer *) const;
    static unsigned int GetClassType();
};
