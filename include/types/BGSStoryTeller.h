// BGSStoryTeller: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

class BGSDialogueBranch;
class BGSKeyword;
class BGSLoadGameBuffer;
class BGSStoryEvent;
class TESObjectREFR;
class TESQuest;
struct TESQuestStageItemDoneEvent;
class TESTopic;
class TESTopicInfo;

class BGSSaveGameBuffer;
class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<TESQuestStageItemDoneEvent>
{
public:
    virtual ~BGSStoryTeller();
    virtual int ProcessEvent(const TESQuestStageItemDoneEvent &, BSTEventSource<TESQuestStageItemDoneEvent> *);
    void AddStoryEvent(const BGSStoryEvent &);
    void FindQuestsForEvents();
    void FindQuestsForAllEventsInQueue();
    void BeginStartUpQuest(TESQuest *);
    void BeginShutDownQuest(TESQuest *);
    void UpdateRunningQuests(void *);
    void LoadGame(BGSLoadGameBuffer *);
    void RunStartUpQuests();
    void MakeSureStartUpQuestsRunning();
    void HandleGoDormant(TESQuest &);
    TESTopicInfo *GetRunningQuestTopicInfo(int, int, TESObjectREFR *, TESObjectREFR *, TESTopic *, BGSDialogueBranch *, BGSKeyword *);
    bool GetIsQuestStarted(TESQuest *) const;
    void AddWaitingStageForQuest(unsigned int, unsigned int, unsigned int);
    void AddQuestToTopicArrays(TESQuest &);
    void ShutDownQuestHelper(TESQuest &);
    bool IsQuestWaitingOnStage(const TESQuest &) const;
    void RemoveWaitingStageForQuest(unsigned int, unsigned int, unsigned int);

    BSTArray<BGSStoryEvent,BSTArrayHeapAllocator> ImmediateEventsA;   // 0x10
    BSTArray<BGSStoryEvent,BSTArrayHeapAllocator> StoryEventQueueA;   // 0x28
    BSTArray<TESQuest *,BSTArrayHeapAllocator> QueuedStartQuestsA;   // 0x40
    BSTArray<TESQuest *,BSTArrayHeapAllocator> RunningQuestsA;   // 0x58
    BSTArray<TESQuest *,BSTArrayHeapAllocator> QueuedStopQuestsA;   // 0x70
    BSTArray<TESQuest *,BSTArrayHeapAllocator> InfoClearQuestsA;   // 0x88
    BSTArray<TESQuest *,BSTArrayHeapAllocator> HelloTopicQuestsA;   // 0xa0
    BSTArray<TESQuest *,BSTArrayHeapAllocator> GreetingTopicQuestsA;   // 0xb8
    bool bStartUpQuestsInitted;   // 0xd0
    __declspec(align(8)) uint8_t QuestStageWaitMap[0x30];   // BSTHashMap<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator, 0xd8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FindQuestsForEventsAndUpdate(void *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void Revert(BGSLoadGameBuffer *);
};   // 0x108
