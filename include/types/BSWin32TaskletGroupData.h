// BSWin32TaskletGroupData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSemaphore.h"
#include "types/BSCriticalSection.h"
#include "types/BSTaskletGroupData.h"

class BSWin32TaskletGroupData : public BSTaskletGroupData
{
public:
    virtual ~BSWin32TaskletGroupData();
    void SignalTaskCompletion();
    virtual void WaitForCompletion(bool);
    virtual void ForceProcess(float);
    virtual void Cancel();

    BSSemaphore CompletionSemaphore;   // 0x10
    BSCriticalSection GroupDataLock;   // 0x18
    bool bAttached;   // 0x40
    bool bAllowTaskAttach;   // 0x41
    bool bCancelled;   // 0x42
    unsigned int uiPriority;   // 0x44
    unsigned int uiAttached;   // 0x48
    unsigned int uiCompleted;   // 0x4c
};   // 0x50
