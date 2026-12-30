#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyRetreat)
class BGSLoadGameBuffer;
class CombatNavmeshSearchNode;
class BGSSaveGameBuffer;
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &);
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer *) const;
};
