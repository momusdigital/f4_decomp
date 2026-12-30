// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x141e230e0  bshavok/bhkThreadMemorySource.cpp:840

extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);
static const unsigned long MEM_COMMIT = 0x1000;
static const unsigned long PAGE_READWRITE = 0x04;

class HeapBlock
{
public:
    bool IsFree() const { return (uiMemSize >> 62) & 1; }
    uint64_t GetSize() const { return uiMemSize & 0x1fffffffffffffffULL; }
    void Init(uint64_t auiSize);

    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
};

struct BSCriticalSection
{
    _RTL_CRITICAL_SECTION CriticalSection;
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
    struct Row;
    struct MegaBlockPage;

private:
    HeapBlock* ExtendUsedSpace(uint64_t ainBytes);
    void RemoveFreeBlock(HeapBlock* apBlock, uint64_t auiSize);
    bool TryCommitPages(HeapBlock* apBlock);

public:
    BSCriticalSection Lock;
    Row* pRowA;
    uint16_t* pSmallRowIndexA;
    uint16_t* pLargeRowIndexA;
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
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

extern BSFixedString AllocNameC_bhkThreadMemorySource;

// src: PC_PDB_2019 0x141e230e0
HeapBlock* bhkThreadMemorySource::ExtendUsedSpace(uint64_t ainBytes)
{
    char* start;
    bool bReuseLast;
    if (pLastBlock && pLastBlock->IsFree()) {
        start = reinterpret_cast<char*>(pLastBlock);
        bReuseLast = true;
    } else {
        start = pAllocEnd;
        bReuseLast = false;
    }
    char* pOldCommitEnd = pCommitEnd;
    char* pNewEnd = start + sizeof(HeapBlock) + ainBytes;
    HeapBlock* pBlock = reinterpret_cast<HeapBlock*>(start);
    HeapBlock* result;

    if (pNewEnd <= pBlockPageCommit) {
        if (pNewEnd <= pOldCommitEnd) {
            pAllocEnd = pNewEnd;
            result = pBlock;
        } else {
            char* pNewCommitEnd = pOldCommitEnd + (((int)(pNewEnd - pOldCommitEnd) + 0x3FFFF) & 0xFFFFFFFFFFFC0000);
            if (pNewCommitEnd > pAddressSpaceEnd) {
                result = nullptr;
                goto done;
            }
            AllocNameC_bhkThreadMemorySource.QString();
            if (!VirtualAlloc(pOldCommitEnd, pNewCommitEnd - pOldCommitEnd, MEM_COMMIT, PAGE_READWRITE)) {
                result = nullptr;
                goto done;
            }
            // Q14: Keep pNewEnd live across the result assignment so VC11
            // reuses the register that held pNewCommitEnd for the return pointer.
            pCommitEnd = pNewCommitEnd;
            result = pBlock;
            pAllocEnd = pNewEnd;
        }
    } else {
        result = nullptr;
    }

    if (result) {
        if (pFirstBlock == nullptr) {
            pFirstBlock = pBlock;
        }
        if (bReuseLast) {
            if (TryCommitPages(pBlock)) {
                RemoveFreeBlock(pBlock, pBlock->GetSize());
                pBlock->uiMemSize = ainBytes | (pBlock->uiMemSize & 0xE000000000000000);
            } else {
                result = nullptr;
            }
        } else {
            pBlock->Init(ainBytes);
            pBlock->pPrevious = pLastBlock;
            ++iTotalBlocks;
            pLastBlock = pBlock;
        }
    }
done:
    return result;
}

// @f4 0x141e23a60  bshavok/bhkThreadMemorySource.cpp:509
struct FreeNode
{
    char pad00[0x10];
    FreeNode* prev;       // 0x10
    FreeNode* next;       // 0x18
};

struct FreeBucket;

void HeapBlockFreeHead_TreeInsert(FreeBucket* bucket, FreeNode* node);

struct FreeBucket
{
    char pad00[0x10];
};

struct FreeLists
{
    char pad00[0x50];
    FreeNode** small;     // 0x50
    FreeBucket* large;    // 0x58
    char pad60[0x68];
    int32_t count;                  // 0xc8

    void bhkThreadMemorySource_AddFreeBlock(FreeNode* node, uint64_t size);
};

void FreeLists::bhkThreadMemorySource_AddFreeBlock(FreeNode* apBlock, uint64_t ainBytes)
{
    apBlock->next = 0;
    apBlock->prev = 0;
    int units = (int)((ainBytes + 15) >> 4);
    if (units < 41)
    {
        FreeNode* head = small[units];
        if (head)
        {
            apBlock->next = head;
            apBlock->prev = head->prev;
            if (apBlock->prev)
                apBlock->prev->next = apBlock;
            head->prev = apBlock;
        }
        small[units] = apBlock;
    }
    else
    {
        unsigned long index = 0;
        _BitScanReverse(&index, (unsigned long)((ainBytes + 1023) >> 10));
        HeapBlockFreeHead_TreeInsert((FreeBucket*)((char*)large + (int64_t)(int)index * 8), apBlock);
    }
    ++count;
}
