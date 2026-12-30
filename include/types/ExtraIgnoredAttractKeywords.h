// ExtraIgnoredAttractKeywords: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    virtual ~ExtraIgnoredAttractKeywords();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    BSTArray<BGSKeyword const *,BSTArrayHeapAllocator> IgnoredKeywordsA;   // 0x18
};   // 0x30
