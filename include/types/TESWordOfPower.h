// TESWordOfPower: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESFullName.h"

class TESFile;

class TESWordOfPower : public TESForm, public TESFullName
{
public:
    virtual ~TESWordOfPower();
    virtual bool Load(TESFile *);

    BGSLocalizedString Translation;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *GetTranslation() const;
    unsigned int GetTranslationLength() const;
};   // 0x38
