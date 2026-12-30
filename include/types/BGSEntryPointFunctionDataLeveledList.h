// BGSEntryPointFunctionDataLeveledList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"

class TESLevItem;

class BGSEntryPointFunctionDataLeveledList : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataLeveledList();
    virtual int GetType() const;

    TESLevItem *pLeveledList;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESLevItem *GetLeveledList();
};   // 0x20
