// QueuedPromoteQuestTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/QueuedPromoteReferencesTask.h"

class BGSLocation;
struct BGSLocationReferenceIDArray;
class TESQuest;

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteQuestTask();
    void AddReference(unsigned int, BGSLocation *);
    virtual void Run();

    TESQuest *pQuest;   // 0x78
    BSTArray<BGSLocationReferenceIDArray,BSTArrayHeapAllocator> LocationReferencesArray;   // 0x80
};   // 0x98
