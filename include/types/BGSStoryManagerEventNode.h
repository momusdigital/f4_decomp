// BGSStoryManagerEventNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSStoryManagerBranchNode.h"

class BGSRegisteredStoryEvent;

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode
{
public:
    virtual ~BGSStoryManagerEventNode();
    virtual void InitializeData();
    virtual void InitItemImpl();
    virtual const char *GetFormEditorID() const;

    const BGSRegisteredStoryEvent *pEvent;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BGSRegisteredStoryEvent *QEvent() const;
};   // 0x68
