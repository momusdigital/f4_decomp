// CombatBehaviorEquipContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatInventoryItem;

class BGSSaveFormBuffer;
class CombatBehaviorEquipContext : public CombatBehaviorContext<CombatBehaviorEquipContext>
{
public:
    bool CheckEquipmentChanged();
    bool CanEquipItem() const;
    bool EquipItem();
    int GetEquipmentType() const;
    const NiPointer<CombatInventoryItem> &QEquippedItem() const;
    void LoadGame(BGSLoadFormBuffer *);

    unsigned int uiSlot;   // 0x0
    NiPointer<CombatInventoryItem> spItem;   // 0x8
    bool bEquipped;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x18
