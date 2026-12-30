#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyFlankDistant)
class BGSLoadGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;
class BGSSaveGameBuffer;
class CombatPathingGoalPolicyFlankDistant {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyFlankDistant(const CombatPathingGoalPolicyFlankDistant& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;
    static unsigned int GetClassType();
};
