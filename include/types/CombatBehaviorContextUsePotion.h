// CombatBehaviorContextUsePotion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorContextMagic.h"

class AlchemyItem;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer;
class CombatBehaviorContextUsePotion : public CombatBehaviorContextMagic
{
public:
    bool UsePotion() const;
    bool CheckUsePotion() const;
    void LoadGame(BGSLoadFormBuffer *);

    AlchemyItem *pPotion;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x28
