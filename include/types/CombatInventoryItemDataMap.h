// CombatInventoryItemDataMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadFormBuffer;
class BGSObjectInstance;

class BGSSaveFormBuffer;
class CombatInventoryItemDataMap
{
public:
    void SetCount(const BGSObjectInstance &, unsigned int);
    unsigned int GetCount(const BGSObjectInstance &) const;
    void DecrementCount(const BGSObjectInstance &);
    void Clear();
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<BGSObjectInstance,unsigned int,BSTDefaultScatterTable>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x30
