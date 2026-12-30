#pragma once
// The members of BackgroundProcessThread by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BackgroundProcessThread
{
    char pad00[0x8];
    void *CriticalSection_CriticalSection_DebugInfo;   // 0x08
    long CriticalSection_CriticalSection_LockCount;   // 0x10
    long CriticalSection_CriticalSection_RecursionCount;   // 0x14
    void *CriticalSection_CriticalSection_OwningThread;   // 0x18
    void *CriticalSection_CriticalSection_LockSemaphore;   // 0x20
    unsigned __int64 CriticalSection_CriticalSection_SpinCount;   // 0x28
    void *m_ThreadHandle;   // 0x30
    void *m_ParentHandle;   // 0x38
    unsigned int m_ThreadID;   // 0x40
    unsigned int m_ParentID;   // 0x44
    bool bThreadIsActive;   // 0x48
    char pad49[0x37];
    unsigned __int64 PauseResumeRequest_Value;   // 0x80
    void *TaskEvent_hEvent;   // 0x88
    bool bExit;   // 0x90
    char pad91[0x106f];
    unsigned int ProcessTaskQueue_AddQueue_uiQueueStart;   // 0x1100
    char pad1104[0x7c];
    unsigned int ProcessTaskQueue_AddQueue_uiQueueFetched;   // 0x1180
    char pad1184[0x7c];
    unsigned int ProcessTaskQueue_AddQueue_uiQueueEnd;   // 0x1200
    char pad1204[0x7c];
    unsigned int ProcessTaskQueue_AddQueue_uiQueueAlloced;   // 0x1280
    char pad1284[0xb4];
    void *ProcessTaskQueue_pMemoryRoot;   // 0x1338
    void *ProcessTaskQueue_TaskA;   // 0x1340
    void *ProcessTaskQueue_LinkA;   // 0x1348
    unsigned int ProcessTaskQueue_Lock_uiLock;   // 0x1350
    unsigned int ProcessTaskQueue_uiTableSize;   // 0x1354
    unsigned int ProcessTaskQueue_uiTableAlloc;   // 0x1358
    unsigned int ProcessTaskQueue_uiCount;   // 0x135c
    char pad1360[0x20];
    void *PauseEvent_hEvent;   // 0x1380
    int iRunningCount;   // 0x1388
    char pad138c[0x74];
};
}
