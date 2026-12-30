// BGSEntryPointFunctionDataText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSEntryPointFunctionData.h"

class BGSEntryPointFunctionDataText : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataText();
    virtual int GetType() const;

    BGSLocalizedString cText;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *QText();
};   // 0x20
