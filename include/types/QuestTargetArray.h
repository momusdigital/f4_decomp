// QuestTargetArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class TESQuestTarget;

class QuestTargetArray : public BSTArray<TESQuestTarget *,BSTArrayHeapAllocator>
{
public:
    bool CheckRepath();

    unsigned __int64 uiNextRepath;   // 0x18
};   // 0x20
