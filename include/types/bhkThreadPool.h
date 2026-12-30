// bhkThreadPool: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "types/hkThreadPool.h"

class BSEventFlag;
class hkJobQueue;
class hkTaskQueue;

class bhkThreadPool : public hkThreadPool
{
public:
    virtual ~bhkThreadPool();
    static void ProcessJobQueueFn(void *);
    static void ProcessTaskQueueFn(void *);
    virtual void processJobQueue(hkJobQueue *, int);
    virtual void processTaskQueue(hkTaskQueue *, int);
    virtual void waitForCompletion();
    virtual int getNumThreads() const;
    virtual void setNumThreads(int);
    virtual void clearTimerData();
    virtual void gcThreadMemoryOnNextCompletion();

    __declspec(align(8)) uint8_t TaskQueueArgs[0x10];   // BSTTuple<hkTaskQueue *,enum hkTaskQueue::WaitingMode>, 0x10
    void *pJobList;   // BSJobs::JobList *, 0x20
    BSEventFlag *pWaitJobListEventFlag;   // 0x28
    BSNonReentrantSpinLock JobListProtect;   // 0x30
    unsigned int uiNumThreads;   // 0x34
};   // 0x38
