// ExtraFactionChanges: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/FACTION_RANK.h"

class TESActorBase;
class TESFaction;

class ExtraFactionChanges : public BSExtraData
{
public:
    virtual ~ExtraFactionChanges();
    void ExpelFromFaction(TESFaction *);
    void AddToFaction(TESFaction *, int);
    bool SetFactionRank(TESFaction *, int);
    bool GetIsExpelled(const TESFaction *) const;
    void ExpelFromAllFactions(TESActorBase *);
    void AddFactionChanges(const BSTArray<FACTION_RANK,BSTArrayHeapAllocator> &);

    bool bRemoveCrimeFaction;   // 0x18
    BSTArray<FACTION_RANK,BSTArrayHeapAllocator> FactionChangesA;   // 0x20
    TESFaction *pCrimeFaction;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetIsInFaction(const TESFaction *) const;
    bool GetFactionRank(const TESFaction *, int &) const;
    int GetFactionRank(const TESFaction *) const;
    TESFaction *QCrimeFaction() const;
};   // 0x40
