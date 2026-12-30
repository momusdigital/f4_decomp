// BGSStoryManagerQuestFinder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSStoryManagerTreeVisitor.h"

class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerQuestFinder();
    virtual int VisitBranchNode(BGSStoryManagerBranchNode &);
    virtual int VisitQuestNode(BGSStoryManagerQuestNode &, bool);
    virtual int VisitQuest(TESQuest &);
    virtual void Revert();

    unsigned int uiEventID;   // 0x40
    const BGSStoryEvent *pEvent;   // 0x48
    void *pFoundQuestA;   // BSScrapArray<TESQuest *> *, 0x50
    bool bSharedEvent;   // 0x58
    bool bStillLooking;   // 0x59
    __declspec(align(8)) uint8_t NumQuestsStarted[0x30];   // BSTHashMap<BGSStoryManagerQuestNode *,unsigned int,BSTDefaultScatterTable>, 0x60
    __declspec(align(8)) uint8_t KnownFailures[0x30];   // BSTSet<TESQuest *,BSTScatterTableDefaultHashPolicy>, 0x90
};   // 0xc0
