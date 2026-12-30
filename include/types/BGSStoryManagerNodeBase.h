// BGSStoryManagerNodeBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESCondition.h"
#include "types/BGSStoryManagerTreeForm.h"

class BGSStoryManagerBranchNode;
class TESCondition;
class TESFile;

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
public:
    virtual ~BGSStoryManagerNodeBase();
    virtual unsigned int GetQuestsStarted() const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual TESCondition *QConditions();

    BGSStoryManagerBranchNode *pParent;   // 0x28
    BGSStoryManagerNodeBase *pPrevSibling;   // 0x30
    unsigned int iMaxQuests;   // 0x38
    unsigned int iFlags;   // 0x3c
    TESCondition Conditions;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSStoryManagerBranchNode *QParent() const;
};   // 0x48
