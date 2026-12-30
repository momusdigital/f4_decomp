#pragma once
// The members of AbstractHeap by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct AbstractHeap
{
    char pad00[0x8];
    void *CriticalSectionO_CriticalSection_DebugInfo;   // 0x08
    long CriticalSectionO_CriticalSection_LockCount;   // 0x10
    long CriticalSectionO_CriticalSection_RecursionCount;   // 0x14
    void *CriticalSectionO_CriticalSection_OwningThread;   // 0x18
    void *CriticalSectionO_CriticalSection_LockSemaphore;   // 0x20
    unsigned __int64 CriticalSectionO_CriticalSection_SpinCount;   // 0x28
    void *pName;   // 0x30
    unsigned __int64 MinFreeBlockSize;   // 0x38
    unsigned int iPageSize;   // 0x40
    unsigned int iPageSizeFlag;   // 0x44
    unsigned __int64 MemHeapSize;   // 0x48
    unsigned __int64 iInitialSize;   // 0x50
    unsigned __int64 iCurrentSize;   // 0x58
    unsigned __int64 iWastedMemory;   // 0x60
    unsigned __int64 iMemAllocated;   // 0x68
    unsigned __int64 iMemAllocatedHigh;   // 0x70
    unsigned __int64 iBlockMemAllocated;   // 0x78
    void *pMemHeap;   // 0x80
    int iNumBlocks;   // 0x88
    char pad8c[0x4];
    void *pBlockHead;   // 0x90
    void *pBlockTail;   // 0x98
    int iNumFreeBlocks;   // 0xa0
    bool bAllowDecommits;   // 0xa4
    bool bSupportsSwapping;   // 0xa5
    char pada6[0x202];
};
}
