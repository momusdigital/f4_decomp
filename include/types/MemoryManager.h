// MemoryManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSmallBlockAllocator;
struct HeapStats;
class IMemoryHeap;
class IMemoryManagerFile;
struct MemoryStats;
class ScrapHeap;

class MemoryManager
{
public:
    static MemoryManager &Instance();
    void *Allocate(unsigned __int64, unsigned int, bool);
    void *Allocate(unsigned __int64);
    void *AllocateCompactablePinned(unsigned __int64, unsigned __int64);
    void *Reallocate(void *, unsigned __int64, unsigned int, bool);
    void *Reallocate(void *, unsigned __int64);
    void *ReallocateAligned(void *, unsigned __int64, unsigned int);
    void Deallocate(void *, bool);
    void Deallocate(void *);
    void SetExternalHavokAllocator(IMemoryHeap *);
    void GetExternalHavokAllocatorStats(MemoryStats *) const;
    IMemoryHeap *QExternalHavokAllocator() const;
    void CleanPools();
    void CleanCompactingStore(bool);
    void CompactCompactingStore();
    void StepCompactingStoreMerge();
    ScrapHeap *GetThreadScrapHeap();
    bool GetHeapStats(unsigned int, bool, HeapStats *) const;
    bool GetPhysicalHeapStats(unsigned int, bool, HeapStats *) const;
    bool GetDefaultHeapStats(unsigned int, bool, HeapStats *) const;
    bool GetCompactingStoreHeapStats(bool, HeapStats *) const;
    bool GetCompactingStoreMemoryStats(MemoryStats *) const;
    bool GetPoolContextInfo(unsigned int, unsigned int *) const;
    unsigned __int64 Size(const void *) const;
    int OutputDebugInfo(IMemoryManagerFile *, bool);
    unsigned int GetMemoryInThreadStacks();
    static void SetReallocOnCrossPageBoundary(bool, unsigned int);
    static bool EnableFailedAlloc(bool);
    IMemoryHeap *GetHeapByIndex(unsigned int) const;
    IMemoryHeap *GetHeapForPointer(const void *) const;
    IMemoryHeap *GetHeapForPhysicalPointer(const void *) const;
    unsigned int ProcessMemoryProblem(IMemoryHeap *, int, bool *, unsigned __int64);
    void CreatePoolStore(unsigned int, unsigned int);
    void CreateCompactingStore(unsigned int, unsigned int);
    void Initialize();
    void RegisterMemoryManager();
    void SpecifyMemoryLayout();
    void SpecifyPools();
    unsigned int ProcessMemoryProblemImpl(IMemoryHeap *, int, bool *);
    static void UpdateInitState(char *, unsigned int *);

    bool bInitialized;   // 0x0
    unsigned short iNumHeaps;   // 0x2
    unsigned short iNumPhysicalHeaps;   // 0x4
    IMemoryHeap **ppHeaps;   // 0x8
    bool *pAllowOtherContextAllocs;   // 0x10
    IMemoryHeap *pHeapsByContextA[127];   // 0x18
    void *pThreadScrapHeap;   // MemoryManager::ThreadScrapHeap *, 0x410
    IMemoryHeap **ppPhysicalHeaps;   // 0x418
    IMemoryHeap *pBigAllocHeap;   // 0x420
    IMemoryHeap *pEmergencyHeap;   // 0x428
    BSSmallBlockAllocator *pSmallBlockAllocator;   // 0x430
    void *pCompactingStore;   // CompactingStore::Store *, 0x438
    IMemoryHeap *pExternalHavokAllocator;   // 0x440
    bool bSpecialHeaps;   // 0x448
    bool bAllowPoolUse;   // 0x449
    unsigned int iSysAllocBytes;   // 0x44c
    unsigned int iMallocBytes;   // 0x450
    unsigned int iAlignmentForPools;   // 0x454
    unsigned int iMainThreadMemoryProblemPassSignal;   // 0x458
    unsigned __int64 iFailedAllocationSize;   // 0x460
    unsigned int iNumMemoryProblemPassesRun;   // 0x468
    unsigned __int64 iTimeOfLastMemoryProblemPass;   // 0x470
    IMemoryHeap *pDefaultHeap;   // 0x478
};   // 0x480
