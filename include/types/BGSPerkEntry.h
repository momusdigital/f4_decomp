// BGSPerkEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class BGSObjectInstance;
class BGSPerk;
struct ConditionCheckParams;
class TESFile;
class TESForm;

class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(unsigned int, BGSObjectInstance **, ConditionCheckParams &);
    virtual unsigned char GetFunction();
    virtual void *GetFunctionData();
    virtual ~BGSPerkEntry();
    virtual int GetType() const;
    virtual void ClearData();
    virtual void InitItem(TESForm *);
    virtual bool Load(TESFile *);
    virtual void SetConditionParams(ConditionCheckParams &, BGSObjectInstance **);
    virtual void SetParent(BGSPerk *);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor *);
    virtual void RemovePerkEntry(Actor *);
    void SetRank(unsigned char);

    unsigned char cRank;   // 0x8
    unsigned char cPriority;   // 0x9

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSPerkEntry *CreatePerkEntryOfType(int, BGSPerk *);
    unsigned char GetRank();
    unsigned char GetPriority();
};   // 0x10
