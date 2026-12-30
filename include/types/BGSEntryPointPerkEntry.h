// BGSEntryPointPerkEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSPerkEntry.h"
#include "types/EntryPointPerkEntryData.h"

class Actor;
class BGSEntryPointFunctionData;
class BGSObjectInstance;
class BGSPerk;
struct ConditionCheckParams;
class TESCondition;
class TESFile;

class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    virtual ~BGSEntryPointPerkEntry();
    virtual int GetType() const;
    virtual bool CheckConditionFilters(unsigned int, BGSObjectInstance **, ConditionCheckParams &);
    virtual void ClearData();
    virtual bool Load(TESFile *);
    unsigned char GetEntryPoint() const;
    virtual void SetParent(BGSPerk *);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor *);
    virtual void RemovePerkEntry(Actor *);

    EntryPointPerkEntryData Data;   // 0x10
    BGSEntryPointFunctionData *pFunctionData;   // 0x18
    TESCondition *pConditionsArray;   // 0x20
    BGSPerk *pParent;   // 0x28
};   // 0x30
