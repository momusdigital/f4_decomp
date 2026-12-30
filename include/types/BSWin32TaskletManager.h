// BSWin32TaskletManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSemaphore.h"
#include "types/BSCriticalSection.h"
#include "types/BSTaskletManager.h"

class BSTaskletData;
class BSTaskletGroupData;
class BSWin32TaskletData;
class BSWin32TaskletGroupData;

class BSWin32TaskletManager : public BSTaskletManager
{
public:
    virtual ~BSWin32TaskletManager();
    void ProcessTasklet(BSWin32TaskletGroupData *, bool);
    virtual bool OpenTaskGroupData(BSTaskletGroupData *);
    virtual bool AttachTaskData(BSTaskletGroupData *, BSTaskletData *, bool);
    virtual bool CloseTaskGroupData(BSTaskletGroupData *);
    bool QueueTaskData(BSWin32TaskletData &);
    void ProcessQueue();
    static unsigned int ThreadInitProc(BSWin32TaskletManager *);
    static unsigned int ThreadProc(BSWin32TaskletManager *);

    void *hInitThreadHandle;   // 0x20
    unsigned int uiNumThreads;   // 0x28
    unsigned int uiNumThreadsCreated;   // 0x2c
    void *hThreadHandles[6];   // 0x30
    unsigned int dwThreadIDs[6];   // 0x60
    bool bTerminated;   // 0x78
    BSCriticalSection QueueLock;   // 0x80
    BSWin32TaskletData *pQueueHead[64];   // 0xa8
    BSWin32TaskletData **ppQueueTail[64];   // 0x2a8
    BSSemaphore StartSemaphore;   // 0x4a8
    char cThreadNames[1536];   // 0x4b0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BSWin32TaskletManager &QWin32Instance();
    void ResumeTaskletThreads();
};   // 0xab0
