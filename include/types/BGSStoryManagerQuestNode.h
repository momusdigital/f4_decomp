// BGSStoryManagerQuestNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSStoryManagerNodeBase.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESFile;
class TESQuest;

class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase
{
public:
    virtual ~BGSStoryManagerQuestNode();
    bool GetQuestFlag(TESQuest *, unsigned int) const;
    void SetQuestFlag(TESQuest *, unsigned int, bool);
    unsigned int GetQuestFlags(TESQuest *) const;
    float GetQuestHoursUntilReset(TESQuest *) const;
    void SetQuestHoursUntilReset(TESQuest *, float);
    const BSTArray<TESQuest *,BSTArrayHeapAllocator> &QChildren() const;
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    unsigned int ResetRunStateForAllChildren(unsigned int);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer *);

    BSTArray<TESQuest *,BSTArrayHeapAllocator> Children;   // 0x48
    __declspec(align(8)) uint8_t PerQuestFlags[0x30];   // BSTHashMap<TESQuest *,unsigned int,BSTDefaultScatterTable>, 0x60
    __declspec(align(8)) uint8_t PerQuestHoursUntilReset[0x30];   // BSTHashMap<TESQuest *,float,BSTDefaultScatterTable>, 0x90
    unsigned int uiNumQuestsToStart;   // 0xc0
    BSTArray<float,BSTArrayHeapAllocator> ChildrenLastRunA;   // 0xc8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddChild(TESQuest *, int);
    void RemoveChild(TESQuest *);
    float GetQuestDaysUntilReset(TESQuest *) const;
    bool ShouldRunQuest(unsigned int, unsigned int, bool) const;
};   // 0xe0
