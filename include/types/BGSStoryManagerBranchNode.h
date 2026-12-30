// BGSStoryManagerBranchNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSStoryManagerNodeBase.h"

class BGSStoryManagerNodeBase;

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    virtual ~BGSStoryManagerBranchNode();
    void AddChild(BGSStoryManagerNodeBase *, int, bool);
    bool RemoveChild(BGSStoryManagerNodeBase *, bool);
    virtual void InitItemImpl();

    BSTArray<BGSStoryManagerNodeBase *,BSTArrayHeapAllocator> Children;   // 0x48
};   // 0x60
