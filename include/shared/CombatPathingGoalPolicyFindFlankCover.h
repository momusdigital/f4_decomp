#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathPolicyPointer.h"

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearchNode;
class NiPoint3;
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckAngle(const NiPoint3 &) const;
    int IsGoal(const CombatNavmeshSearchNode &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
};
