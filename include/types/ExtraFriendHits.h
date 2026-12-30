// ExtraFriendHits: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class ExtraFriendHits : public BSExtraData
{
public:
    virtual ~ExtraFriendHits();
    void AddHit();
    void RemoveOldHits();

    BSTArray<AITimeStamp,BSTArrayHeapAllocator> Hits;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetHitCount();
};   // 0x30
