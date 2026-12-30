// BGSStoryManagerTreeVisitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class BGSStoryManagerTreeForm;
class PeriodicUpdateTimer;
class TESQuest;

class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor();
    virtual int VisitBranchNode(BGSStoryManagerBranchNode &);
    virtual int VisitQuestNode(BGSStoryManagerQuestNode &, bool);
    virtual int VisitQuest(TESQuest &);
    virtual void Revert();

    PeriodicUpdateTimer *pTimer;   // 0x8
    int iCurrentCursorDepth;   // 0x10
    BGSStoryManagerQuestNode *pLastQuestParent;   // 0x18
    BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator> CursorAncestry;   // 0x20
    unsigned int iQueryID;   // 0x38
};   // 0x40
