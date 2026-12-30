// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "havok_base.h"
#include <Windows.h>
#include "types/HeapBlockFreeHead.h"

// @f4 0x141e22090  bshavok/bhkThreadMemorySource.cpp:1581
namespace ns_bhkThreadMemorySource_blockAllocBatch {
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
};

// src: PC_PDB_2019 0x14013e310
class BSCriticalSection
{
public:
    void Enter() { EnterCriticalSection(&section); }
    void Leave() { LeaveCriticalSection(&section); }

private:
    CRITICAL_SECTION section;
};

// src: reasoned name for the critical section lock policy
template <class T>
struct BSCriticalSectionPolicy
{
    static void Lock(T& section) { section.Enter(); }
    static void Unlock(T& section) { section.Leave(); }
};

// src: PC_PDB_2019 0x141b1f5f0
class HeapBlock
{
public:
    // src: reasoned names for heap block metadata
    uint64_t sizeAndFlags;
    HeapBlock* previous;
    HeapBlock* next;
    size_t previousSize;
};


// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    static bool EnableFailedAlloc(bool enable);
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    unsigned int ProcessMemoryProblem(IMemoryHeap* heap, int reason, bool* retry, size_t size);

    static MemoryManager& Instance();  // src: PC_PDB_2019 0x1400048a0

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: reasoned name for saving and restoring the allocation failure policy
class ScopedFailedAlloc
{
public:
    ScopedFailedAlloc() : previousSetting(MemoryManager::EnableFailedAlloc(true)) {}
    ~ScopedFailedAlloc() { MemoryManager::EnableFailedAlloc(previousSetting); }

private:
    bool previousSetting;
};

// src: PC_PDB_2019 0x141e24850
bool IsSize1KTo8K(int size);

// src: PC_PDB_2019 0x141e22090
class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
    virtual void blockAllocBatch(void** apPtrsOut, int aiNumPtrs, int aiBlockSize);

private:
    struct BlockPage;

    struct Row
    {
        // src: reasoned names for size class metadata
        BlockPage* firstPage;
        BlockPage* lastPage;
        void* freeBlocks;
        int blockSize;
        int freeCount;
    };

    HeapBlock* RequestHeapBlock(int size);
    bool TryUseBlockForAllocation(HeapBlock* block, size_t size, int minimumRemainder);
    HeapBlock* ExtendUsedSpace(size_t size);
    void* BaseRowBlockAllocate(Row& row, int& allocatedSize, bool allowGrowth);
    void* BaseBlockAllocate(size_t size, int& allocatedSize);

    BSCriticalSection Lock;
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    struct MegaBlockPage;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
};

// src: reasoned name for the remaining allocations and their output cursor
struct AllocationBatch
{
    void** output;
    int remaining;
};

// src: PC_PDB_2019 0x141e22090
void bhkThreadMemorySource::blockAllocBatch(void** apPtrsOut, int aiNumPtrs, int aiBlockSize)
{
    const unsigned int alignment = 16;
    const uint64_t freeBlockFlag = uint64_t(1) << 62;
    AllocationBatch batch = {apPtrsOut, aiNumPtrs};
    int memoryProblem = 0;
    int ioutscratch = 0;
    aiBlockSize = static_cast<int>((static_cast<unsigned int>(aiBlockSize) + alignment - 1) & ~(alignment - 1));
    const size_t blockSize = aiBlockSize;

    do
    {
        {
            BSAutoLock<BSCriticalSection, BSCriticalSectionPolicy> guard(Lock);
            const int smallRowIndex = static_cast<int>((blockSize + 15) >> 4);
            if (smallRowIndex < 41)
            {
                while (batch.remaining)
                {
                    void* block = BaseRowBlockAllocate(pRowA[pSmallRowIndexA[smallRowIndex]], ioutscratch, true);
                    if (!block)
                        break;
                    *batch.output++ = block;
                    --batch.remaining;
                }
            }
            else
            {
                const int largeRowIndex = static_cast<int>((blockSize - 1) >> 10);
                if (largeRowIndex < 8)
                {
                    if (IsSize1KTo8K(aiBlockSize))
                    {
                        while (batch.remaining)
                        {
                            void* block = BaseRowBlockAllocate(pRowA[pLargeRowIndexA[largeRowIndex]], ioutscratch, true);
                            if (!block)
                                break;
                            *batch.output++ = block;
                            --batch.remaining;
                        }
                    }
                    else
                    {
                        while (batch.remaining)
                        {
                            HeapBlock* block = RequestHeapBlock(static_cast<int>(blockSize));
                            if (!block || !TryUseBlockForAllocation(block, blockSize, 64))
                                block = ExtendUsedSpace(blockSize);
                            if (!block)
                                break;

                            block->sizeAndFlags &= ~freeBlockFlag;
                            const int allocatedSize = static_cast<int>(block->sizeAndFlags);
                            iTotalAllocated += allocatedSize;
                            ioutscratch = allocatedSize;
                            void* memory = block + 1;
                            if (!memory)
                                break;
                            *batch.output++ = memory;
                            --batch.remaining;
                        }
                    }
                }
            }

            while (batch.remaining)
            {
                void* block = BaseBlockAllocate(blockSize, ioutscratch);
                if (!block)
                    break;
                *batch.output++ = block;
                --batch.remaining;
            }
        }

        if (!batch.remaining)
            return;

        {
            ScopedFailedAlloc allowFailure;
            while (batch.remaining)
            {
                void* block = MemoryManager::Instance().Allocate(blockSize, alignment, true);
                if (!block)
                    break;
                *batch.output++ = block;
                --batch.remaining;
            }
        }

        if (!batch.remaining)
            return;

        IMemoryHeap* heap = this;
        bool retry = false;
        memoryProblem = MemoryManager::Instance().ProcessMemoryProblem(heap, memoryProblem, &retry, blockSize);
    } while (true);
}
}   // namespace ns_bhkThreadMemorySource_blockAllocBatch
