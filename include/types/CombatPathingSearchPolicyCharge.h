// CombatPathingSearchPolicyCharge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatTargetLocationSearch.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSFastNavmeshEdgeHandle;
class CombatChargingSearchData;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode &);
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x18
    NiPointer<CombatChargingSearchData> spSearchData;   // 0x20
    __declspec(align(8)) uint8_t NodeMap[0x30];   // BSTHashMap<unsigned int,BSTTuple<unsigned char,bool>,BSTDefaultScatterTable>, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x58
