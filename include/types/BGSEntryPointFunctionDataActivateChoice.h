// BGSEntryPointFunctionDataActivateChoice: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSEntryPointFunctionData.h"

class SpellItem;
class TESFile;

class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataActivateChoice();
    virtual int GetType() const;
    virtual bool LoadImpl(TESFile *);

    BGSLocalizedString ActivateChoiceLabel;   // 0x18
    SpellItem *pSpell;   // 0x20
    unsigned short usFlags;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetRunImmediately() const;
    bool GetReplaceDefault() const;
    SpellItem *QSpell() const;
};   // 0x30
