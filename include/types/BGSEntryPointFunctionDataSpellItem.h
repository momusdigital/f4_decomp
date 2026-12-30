// BGSEntryPointFunctionDataSpellItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"

class SpellItem;
class TESFile;
class TESForm;

class BGSEntryPointFunctionDataSpellItem : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataSpellItem();
    virtual int GetType() const;
    virtual void InitItem(TESForm *);
    SpellItem *QSpell();
    virtual bool LoadImpl(TESFile *);

    SpellItem *pSpell;   // 0x18
};   // 0x20
