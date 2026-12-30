// CombatEquippedItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPointer.h"

class CombatInventoryItem;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatEquippedItem
{
public:
    NiPointer<CombatInventoryItem> spItem;   // 0x0
    AITimeStamp fEquippedTimeStamp;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QEquipTime() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x10
