#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "types/hkBlockStreamAllocator.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


struct hkBlockStreamBase
{
    struct Stream;

    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0000
        int m_blockIndexInStream;                 // 0x0004
        Block* m_next;                            // 0x0008
        hkBlockStreamAllocator* m_allocator;      // 0x0010
        Stream* m_blockStream;                    // 0x0018
        unsigned char m_data[4064];               // 0x0020
    };
};

// src: PC_PDB_2019 0x141d7c9c0
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Policy>
    class PtrMultiProdCons
    {
    public:
        bool TryAdd(T* apItem);
    };
}

// src: PC_PDB_2019, spin-wait back-off counter used by engine spinlocks.
struct BSSafeSleep
{
    unsigned int uiCount;

    BSSafeSleep() : uiCount(0) {}

    void DoSleep()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// src: PC_PDB_2019, non-reentrant spinlock (size 0x4).
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleep;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            sleep.DoSleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

private:
    volatile long uiLock;   // 0x00
};

// src: PC_PDB_2019 0x141d7cfa0 (BSHavok/bhkWorld.cpp)
template <int RootCount>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    virtual void blockFreeBatch(hkBlockStreamBase::Block** apBlocksA, int ainBlocks);

private:
    typedef hkBlockStreamBase::Block Block;

    bool IsRootBlock(const Block* apBlock) const
    {
        return apBlock >= pRootBlocks && apBlock < pRootBlocks + RootCount;
    }

    BSTLocklessQueue::PtrMultiProdCons<Block, 4096, 0>* pBlockQueue;   // 0x10
    Block* pRootBlocks;                                                // 0x18
    Block* pFreeRootBlocks;                                            // 0x20
    BSNonReentrantSpinLock FreeRootBlocksProtect;                      // 0x28
    volatile long iAllocatedBytes;                                     // 0x2c
    volatile long iMaxAllocatedBytes;                                  // 0x30
    volatile long iNonRootsOnQueue;                                    // 0x34
};

// src: PC_PDB_2019 0x141d7cfa0
template <>
void bhkBlockStreamAllocator<2048>::blockFreeBatch(hkBlockStreamBase::Block** apBlocksA, int ainBlocks)
{
    int iFreedBlocks = 0;
    int iQueuedNonRoots = 0;
    Block* pFreeRoots = 0;

    for (; ainBlocks; ++iFreedBlocks, --ainBlocks) {
        if (!pBlockQueue->TryAdd(apBlocksA[iFreedBlocks])) {
            break;
        }
        iQueuedNonRoots += !IsRootBlock(apBlocksA[iFreedBlocks]);
    }

    for (; ainBlocks; ++iFreedBlocks) {
        --ainBlocks;
        // Q14: bind array slot by reference so m_next store aliases the slot on the root path,
        // while copying to a local pointer keeps the block across TlsGetValue on the heap-free path.
        Block*& rpBlock = apBlocksA[iFreedBlocks];
        if (IsRootBlock(rpBlock)) {
            rpBlock->m_next = pFreeRoots;
            pFreeRoots = rpBlock;
        } else {
            Block* pBlock = rpBlock;
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), pBlock);
        }
    }

    if (pFreeRoots) {
        BSAutoLock<BSNonReentrantSpinLock> lock(FreeRootBlocksProtect);
        do {
            Block* pNext = pFreeRoots->m_next;
            pFreeRoots->m_next = pFreeRootBlocks;
            pFreeRootBlocks = pFreeRoots;
            pFreeRoots = pNext;
        } while (pFreeRoots);
    }

    if (iQueuedNonRoots) {
        int iCurrent = iNonRootsOnQueue;
        int iPrevious;
        do {
            iPrevious = iCurrent;
            iCurrent = _InterlockedCompareExchange(&iNonRootsOnQueue, iCurrent + iQueuedNonRoots, iPrevious);
        } while (iCurrent != iPrevious);
    }

    int iBytes = iAllocatedBytes;
    int iPrevious;
    const int iFreedBytes = iFreedBlocks * static_cast<int>(sizeof(Block));
    do {
        iPrevious = iBytes;
        iBytes = _InterlockedCompareExchange(&iAllocatedBytes, iBytes - iFreedBytes, iPrevious);
    } while (iBytes != iPrevious);
}
