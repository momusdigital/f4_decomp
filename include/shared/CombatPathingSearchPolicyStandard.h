#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingSearchPolicyStandard)
class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    void Setup(Actor *);
    void Setup(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
};
