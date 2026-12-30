// BSTaskJobber: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"

class BSFixedString;

class BSTaskJobber
{
public:
    virtual ~BSTaskJobber();
    bool Initialize(const BSFixedString &, const BSFixedString &, unsigned char, unsigned int, bool);
    bool AttachTask(void *);
    void ForceProcess(float);
    void Flush();
    static void JobFn(void *);
    bool AddTaskJob(void *);
    bool GetJobListAvailable();

    void *pJobListA[2];   // BSJobs::JobList *, 0x8
    void **pJobListAddingHeads;   // 0x18
    void ***ppJobListAddingTails;   // 0x20
    void *pYieldingTaskHead;   // BSTaskJobber::Task *, 0x28
    void **ppYieldingTaskTail;   // 0x30
    unsigned int uiMaxJobs;   // 0x38
    unsigned int uiWhichJoblistAdding;   // 0x3c
    unsigned int uiAddedCount[2];   // 0x40
    BSNonReentrantSpinLock kListProtect;   // 0x48
    BSNonReentrantSpinLock kAddProtect;   // 0x4c
    bool bSharedSlots;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void YieldTask(void *);
    void Reset();
    void SubmitCurrentJobListAndSwap();
};   // 0x58
