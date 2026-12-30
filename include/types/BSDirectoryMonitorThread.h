// BSDirectoryMonitorThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSemaphore.h"
#include "types/BSThread.h"

class BSDirectoryMonitorThread : public BSThread
{
public:
    virtual ~BSDirectoryMonitorThread();
    virtual unsigned int ThreadProc();

    BSSemaphore SuspendSema;   // 0x50
    BSSemaphore SuspendedSema;   // 0x58
    void *pReceiver;   // BSDirectoryMonitor::NotificationReceiver *, 0x60
    const char *pDirectoryPath;   // 0x68
    bool bExit;   // 0x70
    bool bSuspended;   // 0x71

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Init();
    void Suspend();
};   // 0x78
