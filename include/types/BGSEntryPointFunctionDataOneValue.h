// BGSEntryPointFunctionDataOneValue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"

class TESFile;

class BGSEntryPointFunctionDataOneValue : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataOneValue();
    virtual int GetType() const;
    float GetValue();
    virtual bool LoadImpl(TESFile *);

    float fValue;   // 0x18
};   // 0x20
