// Functions of bscore/MemoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x141b0ee10  bscore/MemoryManager.cpp:398
extern __declspec(thread) unsigned etMemContextS;
extern char zeroReturns[];
extern void* pZeroAddress;
class ScopedHeapContext {
    unsigned previous;
public:
    explicit ScopedHeapContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedHeapContext() { etMemContextS = previous; }
};
class BSThreadEvent { public: static void InitSDM(); };
class IMemoryHeap;
class BSSmallBlockAllocator;
namespace CompactingStore { class Store; }
class MemoryManager {
protected:
    MemoryManager();
    void SpecifyMemoryLayout();
    void SpecifyPools();
    void RegisterMemoryManager();
    struct ThreadScrapHeap;
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap *pBigAllocHeap, *pEmergencyHeap;
    BSSmallBlockAllocator* pSmallBlockAllocator;
    CompactingStore::Store* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools, iMainThreadMemoryProblemPassSignal;
    uint64_t iFailedAllocationSize;
    unsigned iNumMemoryProblemPassesRun;
    uint64_t iTimeOfLastMemoryProblemPass;
    IMemoryHeap* pDefaultHeap;
};

// src: PC_PDB_2019 0x141b0ee10
MemoryManager::MemoryManager() : bInitialized(false), iNumHeaps(0), iNumPhysicalHeaps(0),
    ppHeaps(0), pAllowOtherContextAllocs(0), pThreadScrapHeap(0), ppPhysicalHeaps(0),
    pBigAllocHeap(0), pEmergencyHeap(0), pSmallBlockAllocator(0), pCompactingStore(0),
    pExternalHavokAllocator(0), bSpecialHeaps(true), bAllowPoolUse(true), iSysAllocBytes(0),
    iMallocBytes(0), iAlignmentForPools(4), iMainThreadMemoryProblemPassSignal(0),
    iFailedAllocationSize(0), iNumMemoryProblemPassesRun(0), iTimeOfLastMemoryProblemPass(0)
{
    ScopedHeapContext defaultContext(0);
    MEMORYSTATUSEX memoryStatus;
    memoryStatus.dwLength = sizeof(memoryStatus);
    if (GlobalMemoryStatusEx(&memoryStatus) && memoryStatus.ullAvailPageFile < 512ULL * 1024 * 1024) {
        MessageBoxA(NULL, "Not enough memory to run application.", "Memory Error", MB_ICONERROR);
        exit(0);
    }
    SpecifyMemoryLayout();
    bInitialized = true;
    SpecifyPools();
    pZeroAddress = []() -> void* {
        ScopedHeapContext zeroAllocationContext(0);
        return zeroReturns;
    }();
    RegisterMemoryManager();
    BSThreadEvent::InitSDM();
}
