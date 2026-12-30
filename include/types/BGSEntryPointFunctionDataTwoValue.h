// BGSEntryPointFunctionDataTwoValue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"

class BGSEntryPointFunctionData;

class BGSEntryPointFunctionDataTwoValue : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataTwoValue();
    virtual int GetType() const;
    virtual BGSEntryPointFunctionData *CheckConvert(unsigned char) const;

    float fValue1;   // 0x18
    float fValue2;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetValue1();
    float GetValue2();
};   // 0x20
