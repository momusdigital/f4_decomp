// InventoryScoringFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstance.h"

class BGSInventoryItem;
class BGSObjectInstance;
class TESForm;

class InventoryScoringFunctor
{
public:
    virtual int EvaluateObject(const BGSInventoryItem &, const BGSObjectInstance &);
    virtual bool ItemQualifies(const BGSObjectInstance &) const;

    const TESForm *pUser;   // 0x8
    BGSObjectInstance BestCandidate;   // 0x10
    unsigned int uiBestCandidateCount;   // 0x20
    float fBestScore;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSObjectInstance QBestCandidate() const;
};   // 0x28
