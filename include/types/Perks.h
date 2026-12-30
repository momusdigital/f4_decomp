// Perks: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class Actor;
class BGSLoadFormBuffer;
class BGSPerk;
class BGSSaveFormBuffer;
struct PerkRankData;
struct ReferenceCountedPerk;

class PerkRankVisitor;
class Perks
{
public:
    void AddPerk(Actor &, BGSPerk *, unsigned char);
    void AddTemporaryPerk(Actor &, BGSPerk *);
    void ApplyPerksFromBase(Actor &);
    void DoRemovePerk(Actor &, BGSPerk *, bool);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    bool AddPerkImpl(Actor &, BGSPerk *, unsigned char);
    void RemovePerkImpl(Actor &, BGSPerk *);

    BSTArray<PerkRankData *,BSTArrayHeapAllocator> *pPerkRankA;   // 0x0
    BSTArray<BGSPerk *,BSTArrayHeapAllocator> *pPermanentPerksA;   // 0x8
    BSTArray<ReferenceCountedPerk,BSTArrayHeapAllocator> *pTemporaryPerksA;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemovePerk(Actor &, BGSPerk *);
    void RemoveTemporaryPerk(Actor &, BGSPerk *);
    void ForEachPerk(PerkRankVisitor &);
};   // 0x18
