// BGSRefAliasInstanceData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSLoadFormBuffer;
class BGSRefAlias;
class BGSSaveFormBuffer;
class TESPackage;
class TESQuest;

struct BGSRefAliasInstanceData
{
public:
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *) const;

    TESQuest *pQuest;   // 0x0
    const BGSRefAlias *pAlias;   // 0x8
    const BSTArray<TESPackage *,BSTArrayHeapAllocator> *pInstancedPackagesA;   // 0x10
};   // 0x18
