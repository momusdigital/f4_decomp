#pragma once
// The members of PipboyLogData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PipboyLogData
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
    void *PipboyDataMutex_CriticalSection_DebugInfo;   // 0x60
    long PipboyDataMutex_CriticalSection_LockCount;   // 0x68
    long PipboyDataMutex_CriticalSection_RecursionCount;   // 0x6c
    void *PipboyDataMutex_CriticalSection_OwningThread;   // 0x70
    void *PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x78
    unsigned __int64 PipboyDataMutex_CriticalSection_SpinCount;   // 0x80
    void *rThrottleManager;   // 0x88
    void *rRootValue;   // 0x90
    char pad98[0x8];
    void *rStatTypeArray;   // 0xa0
    char pada8[0xc];
    unsigned int StatMap_uiSize;   // 0xb4
    unsigned int StatMap_uiFree;   // 0xb8
    unsigned int StatMap_uiLastFree;   // 0xbc
    void *StatMap_pTerminator;   // 0xc0
    char padc8[0x8];
    void *StatMap_pTable;   // 0xd0
};
}
