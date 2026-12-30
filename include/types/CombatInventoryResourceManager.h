// CombatInventoryResourceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class CombatInventory;
class CombatInventoryItem;

class CombatInventoryResourceManager
{
public:
    bool CheckResource(CombatInventoryItem *);
    bool CheckResourceUnused(CombatInventoryItem *);

    __declspec(align(8)) uint8_t ActorValueArray[0x20];   // BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>, 0x0
    Actor *pOwner;   // 0x20
    const CombatInventory *pInventory;   // 0x28
    float fRequiredMult;   // 0x30
    float fRegenTime;   // 0x34
};   // 0x38
