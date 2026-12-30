#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141b0efd0

extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void* __cdecl _aligned_malloc(size_t size, size_t alignment);

extern __declspec(thread) int etMemContextS;     // the thread's memory context
extern __declspec(thread) bool ThreadLocalSettings_bEnableFailedAllocST;    // the thread may fall back to system allocations
extern __declspec(thread) bool ThreadLocalSettings_sbAllowSizeRestrictedHeapUse;
extern void* pZeroAddress;                      // pZeroAddress

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* apMem) const;
    virtual void GetMemoryStats(void* apStats);
    virtual bool ContainsBlockImpl(const void* apBlock) const;
    virtual void* AllocateAlignImpl(size_t aSize, uint32_t auiAlignment);
    virtual void DeallocateAlignImpl(void*& apBlock);
    virtual void* TryAllocateImpl(size_t aSize, uint32_t auiAlignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t aSize, uint32_t auiAlignment);
    virtual void Deallocate(void* apMem, uint32_t);
    virtual bool PointerInHeap(const void* apPointer) const;
    virtual size_t TotalSize(const void* apPointer) const;
    virtual void GetHeapStats(void* apStats, bool abFullBlockInfo);
    virtual bool ShouldTrySmallBlockPools(size_t aSize, int aeContext);
};

class BSSmallBlockAllocator : public IMemoryHeap {};

// MemoryManager's fields (PC_PDB_2019 layout); the shared header does not model them yet.
struct MemoryManagerFields {

    bool bInitialized;
    uint16_t iNumHeaps;
    uint16_t iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    void* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    BSSmallBlockAllocator* pSmallBlockAllocator;
    void* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps;
    bool bAllowPoolUse;
    uint32_t iSysAllocBytes;
    uint32_t iMallocBytes;
    uint32_t iAlignmentForPools;
    uint32_t iMainThreadMemoryProblemPassSignal;
    uint64_t iFailedAllocationSize;
};

// MemoryManager::ProcessMemoryProblem (not in the shared header yet)
uint32_t MemoryManager_ProcessMemoryProblem(MemoryManager* apThis, IMemoryHeap* apHeap, int aiMemoryPass, bool* apballowSystemAlloc, size_t aSize);

void* MemoryManager::Allocate(size_t aSize, uint32_t auiAlignment, bool abAlignmentRequired) {
    void* pResult;
    MemoryManagerFields* const self = reinterpret_cast<MemoryManagerFields*>(this);
    IMemoryHeap* pDefaultHeap = self->pHeapsByContextA[2];
    int iContext = etMemContextS;
    IMemoryHeap* pContextHeap = self->pHeapsByContextA[iContext];
    if (pDefaultHeap) {
        if (aSize == 0) {
            pResult = pZeroAddress;
            pZeroAddress = (void*)((uintptr_t)pZeroAddress ^ 0x10);
        } else {
            IMemoryHeap* pHeap = pContextHeap ? pContextHeap : pDefaultHeap;
            bool ballowSystemAlloc = false;
            int iMemoryPass = 0;
            ThreadLocalSettings_sbAllowSizeRestrictedHeapUse = false;
            do {
                if (self->bAllowPoolUse && pHeap->ShouldTrySmallBlockPools(aSize, iContext)) {
                    BSSmallBlockAllocator* pSBA = self->pSmallBlockAllocator;
                    if (aSize <= 0x200) {
                        if (pSBA && (pResult = pSBA->TryAllocateImpl(aSize, auiAlignment)) != 0) break;
                        if ((pResult = pHeap->TryAllocateImpl(aSize, auiAlignment)) != 0) break;
                        if (pSBA && (pResult = pSBA->AllocateAlignImpl(aSize, auiAlignment)) != 0) break;
                    }
                }
                if ((pResult = pHeap->AllocateAlignImpl(aSize, auiAlignment)) != 0) break;
                if (pHeap != pDefaultHeap && (pResult = pDefaultHeap->AllocateAlignImpl(aSize, auiAlignment)) != 0) break;
                self->iFailedAllocationSize = aSize;
                ballowSystemAlloc = ThreadLocalSettings_bEnableFailedAllocST;
                if (!ballowSystemAlloc)
                    iMemoryPass = MemoryManager_ProcessMemoryProblem(this, pHeap, iMemoryPass, &ballowSystemAlloc, aSize);
                if ((int)ballowSystemAlloc > 0)
                    pResult = abAlignmentRequired ? _aligned_malloc(aSize, auiAlignment) : malloc(aSize);
                if (!self->bAllowPoolUse && aSize <= 0x200 && self->pSmallBlockAllocator)
                    pResult = self->pSmallBlockAllocator->AllocateAlignImpl(aSize, auiAlignment);
                if (pResult) break;
            } while (!ThreadLocalSettings_bEnableFailedAllocST);
        }
    } else {
        pResult = abAlignmentRequired ? _aligned_malloc(aSize, auiAlignment) : malloc(aSize);
    }
    return pResult;
}
