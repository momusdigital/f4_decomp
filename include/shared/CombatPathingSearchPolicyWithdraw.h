#pragma once
#include "f4_common.h"

class BGSSaveGameBuffer;
struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;
class BGSLoadGameBuffer;
class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
    void SaveGame(BGSSaveGameBuffer *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType();
};
