// BSAudioManagerThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSemaphore.h"
#include "types/BSThread.h"

class BSAudioManagerThread : public BSThread
{
public:
    virtual ~BSAudioManagerThread();
    void Suspend();

    BSSemaphore SuspendSema;   // 0x50
    BSSemaphore SuspendedSema;   // 0x58
    bool bExit;   // 0x60
    bool bSuspended;   // 0x61
    unsigned int iSleepTime;   // 0x64

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsSuspended() const;
    void Resume();
    unsigned int GetSleepTime() const;
};   // 0x68
