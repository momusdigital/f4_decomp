#pragma once
#include "f4_common.h"

class CombatNavmeshSearch;

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &) const;
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    unsigned int GetNodeKey(const CombatNavmeshSearchNode &) const;
    void Setup(CombatNavmeshSearch *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    CombatPathBuilder &QBuilder() const;
    static unsigned int GenerateClassType(const char *);
};
