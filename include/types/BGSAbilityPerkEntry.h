// BGSAbilityPerkEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSPerkEntry.h"

class Actor;
class SpellItem;
class TESFile;

class BGSAbilityPerkEntry : public BGSPerkEntry
{
public:
    virtual ~BGSAbilityPerkEntry();
    virtual int GetType() const;
    virtual bool Load(TESFile *);
    virtual void RemovePerkEntry(Actor *);

    SpellItem *pAbility;   // 0x10
};   // 0x18
