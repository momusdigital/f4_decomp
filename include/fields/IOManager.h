#pragma once
// The members of IOManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct IOManager
{
    char pad00[0x8];
    unsigned int mLock_OwningThread;   // 0x08
    unsigned int mLock_uiLockCount;   // 0x0c
    void *pSinksA_pBuffer;   // 0x10
    unsigned int pSinksA_iAllocSize;   // 0x18
    char pad1c[0x4];
    unsigned int pSinksA_iSize;   // 0x20
    char pad24[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x28
    unsigned int pPendingRegistersA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x38
    char pad3c[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x40
    unsigned int pPendingUnregistersA_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0x50
    char pad54[0x4];
    unsigned char cNotifying;   // 0x58
    char pad59[0x7];
    unsigned int mLock_OwningThread_60;   // 0x60
    unsigned int mLock_uiLockCount_64;   // 0x64
    void *pSinksA_pBuffer_68;   // 0x68
    unsigned int pSinksA_iAllocSize_70;   // 0x70
    char pad74[0x4];
    unsigned int pSinksA_iSize_78;   // 0x78
    char pad7c[0x4];
    void *pPendingRegistersA_pBuffer_80;   // 0x80
    unsigned int pPendingRegistersA_iAllocSize_88;   // 0x88
    char pad8c[0x4];
    unsigned int pPendingRegistersA_iSize_90;   // 0x90
    char pad94[0x4];
    void *pPendingUnregistersA_pBuffer_98;   // 0x98
    unsigned int pPendingUnregistersA_iAllocSize_a0;   // 0xa0
    char pada4[0x4];
    unsigned int pPendingUnregistersA_iSize_a8;   // 0xa8
    char padac[0x4];
    unsigned char cNotifying_b0;   // 0xb0
    char padb1[0x104f];
    unsigned int PostProcessQueue_AddQueue_uiQueueStart;   // 0x1100
    char pad1104[0x7c];
    unsigned int PostProcessQueue_AddQueue_uiQueueFetched;   // 0x1180
    char pad1184[0x7c];
    unsigned int PostProcessQueue_AddQueue_uiQueueEnd;   // 0x1200
    char pad1204[0x7c];
    unsigned int PostProcessQueue_AddQueue_uiQueueAlloced;   // 0x1280
    char pad1284[0xb4];
    void *PostProcessQueue_pMemoryRoot;   // 0x1338
    void *PostProcessQueue_TaskA;   // 0x1340
    void *PostProcessQueue_LinkA;   // 0x1348
    unsigned int PostProcessQueue_Lock_uiLock;   // 0x1350
    unsigned int PostProcessQueue_uiTableSize;   // 0x1354
    unsigned int PostProcessQueue_uiTableAlloc;   // 0x1358
    unsigned int PostProcessQueue_uiCount;   // 0x135c
    char pad1360[0x20];
    void *ResourceDBA_pBuffer;   // 0x1380
    unsigned int ResourceDBA_iAllocSize;   // 0x1388
    char pad138c[0x4];
    unsigned int ResourceDBA_iSize;   // 0x1390
    char pad1394[0x4];
    void *SystemTaskProt_CriticalSection_DebugInfo;   // 0x1398
    long SystemTaskProt_CriticalSection_LockCount;   // 0x13a0
    long SystemTaskProt_CriticalSection_RecursionCount;   // 0x13a4
    void *SystemTaskProt_CriticalSection_OwningThread;   // 0x13a8
    void *SystemTaskProt_CriticalSection_LockSemaphore;   // 0x13b0
    unsigned __int64 SystemTaskProt_CriticalSection_SpinCount;   // 0x13b8
    void *pThread;   // 0x13c0
    void *pBucketCounts;   // 0x13c8
    void *pSchedRoot;   // 0x13d0
    void *pSchedLowest;   // 0x13d8
    void *pSystemTasks;   // 0x13e0
    void *pGetExternalCountCallback;   // 0x13e8
    void *pUpdateQueueCallback;   // 0x13f0
    void *pUpdateSecondaryQueueCallback;   // 0x13f8
    void *pLoadQueuedPriorityCallback;   // 0x1400
    void *pLoadQueuedPriorityStartedCallback;   // 0x1408
    void *pPauseCallback;   // 0x1410
    void *pResumeCallback;   // 0x1418
    unsigned int iIOManagerThreadID;   // 0x1420
    int eLoadingQueuedPriority;   // 0x1424
    unsigned int uiNumTaskBuckets;   // 0x1428
    unsigned int uiBucketCountTotal;   // 0x142c
    unsigned int uiQueuedCount;   // 0x1430
    unsigned int Ctrl_Value;   // 0x1434
    bool bTasksPaused;   // 0x1438
    char pad1439[0x47];
};
}
