// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141b180c0  bscore/CompactingStore.cpp:395
namespace ns_CompactingStore_Store_NewStoreBlock {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

enum
{
    MEM_COMMIT = 0x1000,
    PAGE_READWRITE = 0x04,
};

namespace CompactingStore
{
    struct FreeBlock;
    struct BlockHeader;

    // The handle record of one stored allocation; free records are chained through the same slot.
    struct StoreBlock
    {
        union
        {
            void* pAddress;
            StoreBlock* pNext;
        };
        volatile unsigned int uiAccessFlags;
    };

    struct BSNonReentrantSpinLock
    {
        volatile long iLock;
    };

    class Store
    {
    public:
        StoreBlock* NewStoreBlock();


        void* pVTable;
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
    };

    // src: PC_PDB_2019 0x141b180c0
    // Takes a block record from the free list, or carves one from the record area that grows down from the
    // top of the store, committing another 64 KB page of it when it runs out.
    StoreBlock* Store::NewStoreBlock()
    {
        StoreBlock* pBlock = pFreeStoreBlockList;
        if (pBlock)
        {
            pFreeStoreBlockList = pBlock->pNext;
        }
        else if (pNextStoreBlock > pStoreBlockMin)
        {
            pBlock = pNextStoreBlock;
            pNextStoreBlock = pBlock - 1;
        }
        else
        {
            char* pCommit = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStoreBlockMin) - 0x10000) & 0xFFFF0000u);
            if (pCommit >= pAllocEnd && VirtualAlloc(pCommit, 0x10000, MEM_COMMIT, PAGE_READWRITE))
            {
                pStoreBlockMin -= pStoreBlockMin - reinterpret_cast<StoreBlock*>(pCommit);
                pBlock = pNextStoreBlock;
                pNextStoreBlock = pBlock - 1;
            }
        }
        if (pBlock)
            pBlock->pNext = 0;
        return pBlock;
    }
}
}   // namespace ns_CompactingStore_Store_NewStoreBlock

// @f4 0x141b181b0  bscore/CompactingStore.cpp:1061
namespace ns_CompactingStore_Store_AddPages {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long type, unsigned long protect);

namespace CompactingStore {

struct BlockHeader
{
    uint64_t uiSizeAndFlags;        // 0x00
};

struct FreeBlock : BlockHeader
{
    FreeBlock* pLeft;               // 0x08
    FreeBlock* pRight;              // 0x10
};

struct StoreBlock;

class Store
{
public:
    FreeBlock* AddPages(uint64_t auiAmount);

    virtual void Slot0();
    char pad08[8];
    void* pAllocBase;               // 0x10
    void* pAllocEndMin;             // 0x18
    void* pAllocEnd;                // 0x20
    void* pStoreEnd;                // 0x28
    BlockHeader* pLastBlock;        // 0x30
    char pad38[0x258 - 0x38];
    StoreBlock* pStoreBlockMin;     // 0x258
    char pad260[0x288 - 0x260];
    uint64_t uiFree;                // 0x288

private:
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize);
};

// src: PC_PDB_2019 0x141b181b0
FreeBlock* Store::AddPages(uint64_t auiAmount)
{
    FreeBlock* result = 0;
    BlockHeader* last = pLastBlock;
    bool lastIsFree = last && !(last->uiSizeAndFlags & 1);
    char* allocEnd = (char*)pAllocEnd;
    char* start = lastIsFree ? (char*)last : allocEnd;
    uint64_t limit = (uint64_t)pStoreBlockMin & 0xffff0000;
    char* newEnd = (char*)(((uint64_t)(start + auiAmount + 0x10017)) & 0xffff0000);
    uint64_t size = newEnd - allocEnd;
    if ((uint64_t)newEnd <= limit)
    {
        if (VirtualAlloc(allocEnd, size, 0x1000, 4))
        {
            BlockHeader* block = (BlockHeader*)start;
            if (lastIsFree)
                RemoveFreeBlock(block, block->uiSizeAndFlags);
            else
                pLastBlock = block;
            pAllocEnd = newEnd;
            block->uiSizeAndFlags = (uint32_t)(newEnd - start);
            result = (FreeBlock*)block;
            uiFree += size;
        }
    }
    return result;
}

}
}   // namespace ns_CompactingStore_Store_AddPages
