// ExtraAliasInstanceArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BGSRefAliasInstanceData.h"
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class Actor;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSRefAlias;
struct BGSRefAliasInstanceData;
class BGSSaveFormBuffer;
class IDebugText;
class TESObjectREFR;
class TESPackage;
class TESQuest;

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    virtual ~ExtraAliasInstanceArray();
    void AddAlias(TESQuest *, const BGSRefAlias *, const BSTArray<TESPackage *,BSTArrayHeapAllocator> *);
    TESPackage *FindCurrentPackage(Actor *);
    TESPackage *FindSpectatorOverrideInteruptPackage(Actor *);
    TESPackage *FindCorpseOverrideInteruptPackage(Actor *);
    TESPackage *FindGuardWarnOverrideInteruptPackage(Actor *);
    void PrinttoDebugtxtPackageList(IDebugText *);
    void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(TESObjectREFR *);
    void SaveGame(BGSSaveFormBuffer *);
    bool HasKeyWord(const BGSKeyword *) const;
    bool HasQuestObject() const;
    bool HasNonStartsEnabledAlias() const;
    bool IsEssential() const;
    bool IsProtected() const;
    unsigned int GetAliasID(TESQuest *) const;
    static int PrioritySortFunc(const BGSRefAliasInstanceData &, const BGSRefAliasInstanceData &);

    BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator> pAliasArrayA;   // 0x18
    BSReadWriteLock AliasArrayLock;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator> &QAliasArray();
    void RemoveAlias(const BGSRefAlias *);
    bool IsEmpty() const;
    TESPackage *FindEnterCombatOverrideInteruptPackage(Actor *);
};   // 0x38
