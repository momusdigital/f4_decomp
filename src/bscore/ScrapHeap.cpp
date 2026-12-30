// Functions of bscore/ScrapHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/IMemoryStore.h"

// @f4 0x141b13d90  bscore/ScrapHeap.cpp:677
void ScrapHeap_Allocate(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void ScrapHeap_AllocateAlignImpl(void* a, void* b, uint32_t value)
{
    ScrapHeap_Allocate(a, b, value);
}

// @f4 0x141b13da0  bscore/ScrapHeap.cpp:684
void ScrapHeap_Deallocate(void* heap, void* memory);

// src: modding community (ScrapHeap::Deallocate is ScrapHeap_Deallocate); frees *pointer from the heap and clears it.
void ScrapHeap_DeallocateAlignImpl(void* heap, void** pointer)
{
    ScrapHeap_Deallocate(heap, *pointer);
    *pointer = 0;
}

// @f4 0x141b13dd0  bscore/ScrapHeap.cpp:669
namespace ns_ScrapHeap_ContainsBlockImpl {
struct ScrapHeap
{
    uint8_t unk00[0x48];
    uint64_t pBaseAddress;
    uint64_t pEndAddress;
};

extern "C" bool ScrapHeap_ContainsBlockImpl(const ScrapHeap* self, uint64_t apBlock)
{
    if (apBlock >= self->pBaseAddress && apBlock <= self->pEndAddress)
    {
        return true;
    }
    return false;
}
}   // namespace ns_ScrapHeap_ContainsBlockImpl

// @f4 0x141b13df0  bscore/ScrapHeap.cpp:193
namespace ns_ScrapHeap_ctor {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

// The memory-store interface ScrapHeap derives from (constructor at 0x141b1dfc0).
class IMemoryStore_ctor_
{
public:
    IMemoryStore_ctor_() throw();
    virtual void Unknown00();
};

struct Block
{
    uint64_t SizeFlags;          // 0x00
    Block* pPrev;       // 0x08
};

// src: RTTI
class ScrapHeap : public IMemoryStore_ctor_
{
public:
    ScrapHeap(size_t maxSize, size_t minCommit);

    virtual void Unknown00();

    void InsertFreeBlock(Block* block) throw();

    void* smallBlocks[6];       // 0x08
    void* freeList;             // 0x38
    Block* lastBlock;      // 0x40
    char* baseAddress;          // 0x48
    char* endAddress;           // 0x50
    char* commitEnd;            // 0x58
    size_t reserveSize;         // 0x60
    size_t minCommit;           // 0x68
    size_t totalAllocated;      // 0x70
    uint64_t freeBlocks;        // 0x78
    uint64_t activeBlocks;      // 0x80
    uint32_t keepPages;         // 0x88
};

ScrapHeap::ScrapHeap(size_t aReserveSize, size_t aMinCommit)
    : freeList(0), lastBlock(0), baseAddress(0), endAddress(0), commitEnd(0),
      totalAllocated(0), freeBlocks(0), activeBlocks(0), keepPages(0)
{
    reserveSize = (aReserveSize + 0xffff) & 0xffffffffffff0000ULL;
    size_t commit = ((aMinCommit > 0x10000 ? aMinCommit : 0x10000) + 0xffff) & 0xffffffffffff0000ULL;
    minCommit = reserveSize < commit ? reserveSize : commit;
    memset(smallBlocks, 0, sizeof(smallBlocks));
    baseAddress = (char*)VirtualAlloc(0, reserveSize, 0x2000, 4);
    if (VirtualAlloc(baseAddress, minCommit, 0x1000, 4))
    {
        lastBlock = (Block*)baseAddress;
        commitEnd = baseAddress + minCommit;
        endAddress = baseAddress + aReserveSize;
        lastBlock->SizeFlags = minCommit - 0x10;
        lastBlock->pPrev = 0;
        InsertFreeBlock(lastBlock);
    }
}
}   // namespace ns_ScrapHeap_ctor

// @f4 0x141b13f30  bscore/ScrapHeap.cpp:216
extern "C" void* ScrapHeap_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void IMemoryStore_dtor(void* self);

extern "C" void ScrapHeap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &ScrapHeap_vftable;
    void* block = *reinterpret_cast<void**>(p + 0x48);
    reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    IMemoryStore_dtor(self);
}

// @f4 0x141b13f70  bscore/ScrapHeap.cpp:406
namespace ns_ScrapHeap_Allocate {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

class IMemoryHeap;

// MemoryManager::ProcessMemoryProblem; not yet declared in MemoryManager.h.
unsigned int MemoryManager_ProcessMemoryProblem(MemoryManager* apManager, IMemoryHeap* apHeap, int aState, bool* apRetry, unsigned __int64 aSize);

// src: PC_PDB_2019 (ScrapHeap layout, 144 bytes)
class ScrapHeap : public IMemoryStore {
public:
    struct Block {
        static const unsigned __int64 kAllocated = 0x8000000000000000ui64;
        static const unsigned __int64 kInTree = 0x4000000000000000ui64;
        static const unsigned __int64 kSizeMask = 0x3FFFFFFFFFFFFFFFui64;

        unsigned __int64 uiSizeAndFlags;
        Block* pPrevBlock;
    };

    struct FreeBlock : Block {
        FreeBlock* pPrevFree;
        FreeBlock* pNextFree;
    };

    struct FreeTreeNode : FreeBlock {
        FreeTreeNode** ppRoot;
        FreeTreeNode* pLeft;
        FreeTreeNode* pRight;
        uintptr_t uiParentAndColor;
    };

    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);

private:
    void InsertFreeBlock(FreeBlock* apBlock);
    void RemoveFreeBlock(FreeBlock* apBlock);

    inline Block* GetNextBlock(Block* apBlock) const
    {
        return apBlock == pLastBlock ? 0 : reinterpret_cast<Block*>(reinterpret_cast<char*>(apBlock + 1) + (apBlock->uiSizeAndFlags & Block::kSizeMask));
    }

    FreeBlock* pSmallBlockA[6];
    FreeTreeNode* pFreeList;
    Block* pLastBlock;
    void* pBaseAddress;
    char* pEndAddress;
    char* pCommitEnd;
    unsigned __int64 ReserveSize;
    unsigned __int64 MinCommit;
    unsigned __int64 TotalAllocated;
    unsigned int KeepPagesRequest;
    unsigned int TotalFreeBlocks;
    unsigned int FreeSmallBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int PMPBarrier;
};

namespace {
    struct FreeTreeNodeAccess;

    // src: PC_PDB_2019 0x141b14b50
    inline bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpData)
    {
        char* pStart = reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1);
        char* pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
        unsigned __int64 uiPadding = pData - pStart;
        if (uiPadding)
            pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(ScrapHeap::FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
        if (pData + aSize <= reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1) + (apBlock->uiSizeAndFlags & ScrapHeap::Block::kSizeMask)) {
            arpData = pData;
            return true;
        }
        return false;
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree {
public:
    struct LeftRight;
    template <class Direction>
    static T* Iterate(T* apNode);
};

typedef BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess> FreeTree;

// src: PC_PDB_2019 0x141b14be0
template <>
template <>
inline ScrapHeap::FreeTreeNode* FreeTree::Iterate<FreeTree::LeftRight>(ScrapHeap::FreeTreeNode* apNode)
{
    ScrapHeap::FreeTreeNode* pNext = 0;
    if (apNode) {
        if (apNode->pRight) {
            pNext = apNode->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        } else {
            ScrapHeap::FreeTreeNode* pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
            while (pParent && !pNext) {
                if (pParent->pLeft == apNode) {
                    pNext = pParent;
                } else {
                    apNode = pParent;
                    pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
                }
            }
        }
    }
    return pNext;
}

// src: PC_PDB_2019 0x141b13f70
void* ScrapHeap::Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment)
{
    FreeBlock* pBlock = 0;
    char* pData = 0;
    unsigned int uiProblemState = 0;
    bool bRetry = false;
    unsigned __int64 uiAlign = ((aAlignment > 8 ? aAlignment : 8) + 7) & ~7ui64;
    unsigned __int64 uiSize = ((aSize > 16 ? aSize : 16) + 7) & ~7ui64;

    do {
        if (FreeSmallBlocks) {
            unsigned int uiIndex = static_cast<unsigned int>((uiSize + 7) / 8) - 1;
            for (; uiIndex < 6 && !pBlock; ++uiIndex) {
                FreeBlock* pHead = pSmallBlockA[uiIndex];
                if (pHead) {
                    FreeBlock* pCurrent = pHead;
                    do {
                        if (!(reinterpret_cast<uintptr_t>(static_cast<Block*>(pCurrent) + 1) & (uiAlign - 1))) {
                            pBlock = pCurrent;
                            pData = reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1);
                        } else {
                            pCurrent = pCurrent->pNextFree;
                        }
                    } while (!pBlock && pCurrent != pHead);
                }
            }
        }

        if (!pBlock) {
            if (!(pLastBlock->uiSizeAndFlags & Block::kAllocated) &&
                GetCanService(static_cast<FreeBlock*>(pLastBlock), uiSize, uiAlign, pData))
                pBlock = static_cast<FreeBlock*>(pLastBlock);

            if (!pBlock && pFreeList) {
                FreeTreeNode* pNode = pFreeList;
                FreeTreeNode* pBest = 0;
                unsigned __int64 uiBestSize = ~0ui64;
                while (pNode && uiBestSize != uiSize) {
                    unsigned __int64 uiNodeSize = pNode->uiSizeAndFlags & Block::kSizeMask;
                    if (uiSize <= uiNodeSize && uiNodeSize < uiBestSize) {
                        pBest = pNode;
                        uiBestSize = uiNodeSize;
                    }
                    if (uiSize < uiNodeSize)
                        pNode = pNode->pLeft;
                    else if (uiSize > uiNodeSize)
                        pNode = pNode->pRight;
                }
                pNode = pBest;
                while (pNode && !pBlock) {
                    unsigned __int64 uiBestCost = 0xFFFFFFFF;
                    FreeBlock* pCurrent = pNode;
                    do {
                        char* pCandidate;
                        if (GetCanService(pCurrent, uiSize, uiAlign, pCandidate)) {
                            unsigned __int64 uiCost = pCandidate - reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1) +
                                                      ((pCurrent->uiSizeAndFlags & Block::kInTree) != 0);
                            if (uiCost < uiBestCost) {
                                pBlock = pCurrent;
                                pData = pCandidate;
                                uiBestCost = uiCost;
                            }
                        }
                        pCurrent = pCurrent->pNextFree;
                    } while (pCurrent != pNode);
                    pNode = FreeTree::Iterate<FreeTree::LeftRight>(pNode);
                }
            }
        }

        if (!pBlock) {
            if (pLastBlock->uiSizeAndFlags & Block::kAllocated) {
                Block* pLast = pLastBlock;
                char* pEnd = reinterpret_cast<char*>(pLast + 1) + (pLast->uiSizeAndFlags & Block::kSizeMask);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                if (static_cast<unsigned __int64>(pNewData - pEnd) > 0 && static_cast<unsigned __int64>(pNewData - pEnd) < sizeof(FreeBlock) + sizeof(Block))
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(FreeBlock) + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pLastBlock + 1) + (pLastBlock->uiSizeAndFlags & Block::kSizeMask));
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pBlock->pPrevBlock = pLastBlock;
                    pLastBlock = pBlock;
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            } else {
                char* pStart = reinterpret_cast<char*>(pLastBlock + 1);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + uiAlign - 1) & ~(uiAlign - 1));
                if (pNewData != pStart)
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = static_cast<FreeBlock*>(pLastBlock);
                    RemoveFreeBlock(pBlock);
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            }
        } else {
            RemoveFreeBlock(pBlock);
        }

        if (!pBlock) {
            if (++PMPBarrier == 1) {
                bool bscratch = false;
                uiProblemState = MemoryManager_ProcessMemoryProblem(&MemoryManager::Instance(), 0, uiProblemState, &bscratch, aSize);
                --PMPBarrier;
                bRetry = true;
            }
        } else {
            bRetry = false;
        }
    } while (bRetry);

    if (pBlock) {
        unsigned __int64 uiBlockSize = pBlock->uiSizeAndFlags & Block::kSizeMask;
        Block* pAllocated = reinterpret_cast<Block*>(pData) - 1;
        if (pAllocated != pBlock) {
            uiBlockSize = reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1) + (pBlock->uiSizeAndFlags & Block::kSizeMask) - pData;
            pAllocated->pPrevBlock = pBlock;
            pAllocated->uiSizeAndFlags = uiBlockSize;
            pBlock->uiSizeAndFlags = reinterpret_cast<char*>(pAllocated) - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
            InsertFreeBlock(pBlock);
            if (pBlock == pLastBlock)
                pLastBlock = pAllocated;
            else
                GetNextBlock(pAllocated)->pPrevBlock = pAllocated;
        }

        if (uiBlockSize - uiSize > sizeof(FreeBlock)) {
            FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pData + uiSize);
            pRemainder->uiSizeAndFlags = uiBlockSize - uiSize - sizeof(Block);
            pRemainder->pPrevBlock = pAllocated;
            InsertFreeBlock(pRemainder);
            if (pAllocated == pLastBlock)
                pLastBlock = pRemainder;
            else
                GetNextBlock(pRemainder)->pPrevBlock = pRemainder;
            uiBlockSize = uiSize;
        }

        pAllocated->uiSizeAndFlags = uiBlockSize | Block::kAllocated;
        TotalAllocated += uiBlockSize;
        ++TotalAllocatedBlocks;
    } else {
        pData = 0;
    }
    return pData;
}
}   // namespace ns_ScrapHeap_Allocate

// @f4 0x141b14580  bscore/ScrapHeap.cpp:611
namespace ns_ScrapHeap_Deallocate {
extern "C" void ScrapHeap_RemoveFreeBlock(void* self, void* node);
extern "C" void* ScrapHeap_GetSuccessor(void* self, void* node);
extern "C" void ScrapHeap_InsertFreeBlock(void* self, void* node);
extern "C" void ScrapHeap_Clean(void* self);

struct ScrapHeap {
    uint8_t unk00[0x40];
    void* pLastBlock;
    void* pBaseAddress;
    void* pEndAddress;
    uint8_t unk58[0x18];
    uint64_t TotalAllocated;
    uint8_t unk78[0xc];
    uint32_t TotalAllocatedBlocks;
};

extern "C" void ScrapHeap_Deallocate(ScrapHeap* self, void* apMem)
{
    if (apMem == nullptr) {
        return;
    }
    if (apMem < self->pBaseAddress || apMem > self->pEndAddress) {
        return;
    }
    self->TotalAllocatedBlocks--;
    uint8_t* node = static_cast<uint8_t*>(apMem) - 0x10;
    uint64_t header = *reinterpret_cast<uint64_t*>(node);
    self->TotalAllocated -= header & 0x3fffffffffffffffULL;
    void* next = *reinterpret_cast<void**>(node + 8);
    while (next != nullptr) {
        if ((*reinterpret_cast<uint64_t*>(next) & 0x8000000000000000ULL) != 0) {
            break;
        }
        ScrapHeap_RemoveFreeBlock(self, next);
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        *reinterpret_cast<uint64_t*>(next) += h + 0x10;
        if (node == self->pLastBlock) {
            self->pLastBlock = next;
        }
        node = static_cast<uint8_t*>(next);
        next = *reinterpret_cast<void**>(static_cast<uint8_t*>(next) + 8);
    }
    void* rbx;
    if (node == self->pLastBlock) {
        rbx = nullptr;
    } else {
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        rbx = node + 0x10 + h;
        while (rbx != nullptr) {
            if ((*reinterpret_cast<uint64_t*>(rbx) & 0x8000000000000000ULL) != 0) {
                break;
            }
            ScrapHeap_RemoveFreeBlock(self, rbx);
            if (rbx == self->pLastBlock) {
                self->pLastBlock = node;
            }
            uint64_t h2 = *reinterpret_cast<uint64_t*>(rbx) & 0x3fffffffffffffffULL;
            *reinterpret_cast<uint64_t*>(node) += h2 + 0x10;
            rbx = ScrapHeap_GetSuccessor(self, node);
        }
    }
    *reinterpret_cast<uint64_t*>(node) &= 0x7fffffffffffffffULL;
    ScrapHeap_InsertFreeBlock(self, node);
    if (rbx != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + 8) = node;
    } else {
        self->pLastBlock = node;
    }
    ScrapHeap_Clean(self);
}
}   // namespace ns_ScrapHeap_Deallocate

// @f4 0x141b146d0  bscore/ScrapHeap.cpp:733
class ScrapHeap;

void ScrapHeap_GetMemoryStats(ScrapHeap*)
{
}

// @f4 0x141b146e0  bscore/ScrapHeap.cpp:160
// src: reasoned; the 62-bit value of the word (the two top bits are flags). Name unknown.
unsigned long long ScrapHeap_Size(void* unused, const unsigned long long* word)
{
    return *word & 0x3fffffffffffffff;
}

// @f4 0x141b14700  bscore/ScrapHeap.cpp:167
namespace ns_ScrapHeap_IsHeapOf {
struct ScrapHeap
{
    uint8_t unk00[0x48];
    uint64_t pBaseAddress;
    uint64_t pEndAddress;
};

extern "C" bool ScrapHeap_IsHeapOf(const ScrapHeap* self, uint64_t apMem)
{
    if (apMem >= self->pBaseAddress && apMem <= self->pEndAddress)
    {
        return true;
    }
    return false;
}
}   // namespace ns_ScrapHeap_IsHeapOf

// @f4 0x141b14720  bscore/ScrapHeap.cpp:236
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
void ScrapHeap_SetKeepPages(UnknownRecord* record)
{
    ++record->unk78;
}

// @f4 0x141b14730  bscore/ScrapHeap.cpp:396
// A memory region whose release work is held off while the counter at +0x78 is not zero (its earlier fields are not
// known here).
struct DeferredRegion
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	int m_holdCount;  // 78

	void ScrapHeap_Clean();
	void ScrapHeap_ClearKeepPages();
};

// Drops one hold, then lets the region do the work that was held off (it checks the counter itself).
void DeferredRegion::ScrapHeap_ClearKeepPages()
{
	--m_holdCount;
	ScrapHeap_Clean();
}

// @f4 0x141b14740  bscore/ScrapHeap.cpp:349
namespace ns_ScrapHeap_Clean {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Block
{
    uint64_t size;              // 0x00 (top bit = in use)
    Block* next;      // 0x08
};

struct ScrapHeap
{
    char pad00[0x40];
    Block* pLastBlock;  // 0x40
    uint64_t pBaseAddress;              // 0x48
    char pad50[8];
    uint64_t pCommitEnd;               // 0x58
    char pad60[8];
    uint64_t MinCommit;           // 0x68
    char pad70[8];
    int32_t KeepPagesRequest;               // 0x78

    void ScrapHeap_InsertFreeBlock(Block* block);
    void ScrapHeap_RemoveFreeBlock(Block* block);
    void ScrapHeap_Clean();
};

void ScrapHeap::ScrapHeap_Clean()
{
    if (KeepPagesRequest != 0)
        return;
    Block* block = pLastBlock;
    if (block->size & 0x8000000000000000ULL)
        return;
    uint64_t end = ((uint64_t)block + 0xffff) & 0xffffffffffff0000ULL;
    if (end >= pCommitEnd)
        return;
    if (end - pBaseAddress <= MinCommit)
        return;
    uint64_t gap = end - (uint64_t)block;
    if (gap == 0)
    {
        pLastBlock = block->next;
        ScrapHeap_RemoveFreeBlock(block);
    }
    else if (gap >= 0x20)
    {
        ScrapHeap_RemoveFreeBlock(block);
        block->size = gap - 0x10;
        ScrapHeap_InsertFreeBlock(block);
    }
    else
        return;
    VirtualFree((void*)end, pCommitEnd - end, 0x4000);
    pCommitEnd = end;
}
}   // namespace ns_ScrapHeap_Clean

// @f4 0x141b14810  bscore/ScrapHeap.cpp:690
// Does nothing (an empty override or callback).
void ScrapHeap_SetMaxMemory()
{
}

// @f4 0x141b14820  bscore/ScrapHeap.cpp:223
// src: reasoned; the number of 8-byte units needed for the size, minus one. Name unknown.
unsigned long long ScrapHeap_GetSmallBlockIndex(unsigned long long size)
{
    return ((size + 7) >> 3) - 1;
}

// @f4 0x141b14840  bscore/ScrapHeap.cpp:231
namespace ns_ScrapHeap_GetSuccessor {
struct ScrapHeap {
    char pad[0x40];
    char* pLastBlock;     // 0x40
    char* GetSuccessor(char* block) const;
};

// Returns the block following the one at the given address (header holds the size in its low 62 bits), or null at the end.
char*ScrapHeap::GetSuccessor(char* apBlock) const {
    if (apBlock == pLastBlock)
        return 0;
    return apBlock + 0x10 + (*(uint64_t*)apBlock & 0x3fffffffffffffffULL);
}
}   // namespace ns_ScrapHeap_GetSuccessor

// @f4 0x141b14870  bscore/ScrapHeap.cpp:242
namespace ns_ScrapHeap_InsertFreeBlock {
struct FreeBlock
{
    uint64_t sizeAndFlags;  // 00
    uint64_t unk08;         // 08
    FreeBlock* prev;        // 10
    FreeBlock* next;        // 18

    void InsertBefore(FreeBlock* pos)
    {
        next = pos;
        prev = pos->prev;
        pos->prev->next = this;
        pos->prev = this;
    }
};

struct FreeBlockTree
{
    uint64_t unk00;  // 00
};

void BSTIntrusiveRBTree_Insert_ScrapHeap(FreeBlockTree* tree, FreeBlock* block, FreeBlock** found);

struct ScrapHeap
{
    uint64_t unk00;           // 00
    FreeBlock* smallBins[6];  // 08
    FreeBlockTree largeTree;  // 38
    uint64_t pLastBlock;           // 40
    uint64_t pBaseAddress;           // 48
    uint64_t pEndAddress;           // 50
    uint64_t pCommitEnd;           // 58
    uint64_t ReserveSize;           // 60
    uint64_t MinCommit;           // 68
    uint64_t TotalAllocated;           // 70
    uint32_t KeepPagesRequest;           // 78
    uint32_t TotalFreeBlocks;       // 7C
    uint32_t FreeSmallBlocks;  // 80

    void ScrapHeap_InsertFreeBlock(FreeBlock* block);
};

void ScrapHeap::ScrapHeap_InsertFreeBlock(FreeBlock* apBlock)
{
    uint32_t bin = (uint32_t)((apBlock->sizeAndFlags + 7) >> 3) - 1;
    if (bin < 6) {
        FreeBlock** head = &smallBins[bin];
        if (*head) {
            apBlock->next = *head;
            apBlock->prev = (*head)->prev;
            (*head)->prev->next = apBlock;
            (*head)->prev = apBlock;
        } else {
            apBlock->next = apBlock;
            apBlock->prev = apBlock;
        }
        *head = apBlock;
        ++FreeSmallBlocks;
    } else {
        FreeBlock* pcurrent = 0;
        BSTIntrusiveRBTree_Insert_ScrapHeap(&largeTree, apBlock, &pcurrent);
        if (pcurrent == apBlock) {
            apBlock->next = apBlock;
            apBlock->prev = apBlock;
            apBlock->sizeAndFlags |= 0x4000000000000000ull;
        } else {
            apBlock->InsertBefore(pcurrent);
        }
    }
    ++TotalFreeBlocks;
}
}   // namespace ns_ScrapHeap_InsertFreeBlock

// @f4 0x141b14970  bscore/ScrapHeap.cpp:289
namespace ns_ScrapHeap_RemoveFreeBlock {
// src: PC_PDB_2019 0x141b14970

struct TaggedRBNode;
void UnlinkTaggedRBNode(TaggedRBNode* node);

struct FreeBlock {
    uint64_t sizeAndFlags;
    uint8_t unk08[8];
    FreeBlock* prev;
    FreeBlock* next;
    FreeBlock** rootPtr;
    FreeBlock* left;
    FreeBlock* right;
    uint64_t parentAndColor;

    inline FreeBlock* parent() const {
        return (FreeBlock*)(parentAndColor & ~1ULL);
    }
    inline void setParent(FreeBlock* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
};

struct ScrapHeap {
    uint8_t unk00[8];
    FreeBlock* smallBins[6];
    FreeBlock* largeRoot;
    uint8_t unk40[0x3c];
    uint32_t numFreeBlocks;
    uint32_t numSmallBlocks;
};

void target(ScrapHeap* self, FreeBlock* apBlock) {
    uint64_t sz = apBlock->sizeAndFlags;
    uint32_t idx = (uint32_t)((sz + 7) >> 3) - 1;
    if (idx < 6) {
        FreeBlock* n = apBlock->next;
        if (n == apBlock) {
            self->smallBins[idx] = 0;
        } else {
            if (self->smallBins[idx] == apBlock) {
                self->smallBins[idx] = n;
            }
            n->prev = apBlock->prev;
            apBlock->prev->next = n;
        }
        --self->numSmallBlocks;
        --self->numFreeBlocks;
        return;
    }

    if (sz & 0x4000000000000000ULL) {
        FreeBlock* n = apBlock->next;
        if (n != apBlock) {
            FreeBlock** rootPtr = &self->largeRoot;
            n->parentAndColor = (apBlock->parentAndColor & 1) ? (n->parentAndColor | 1ULL) : (n->parentAndColor & ~1ULL);
            FreeBlock* p = apBlock->parent();
            n->setParent(p);
            if (!p) {
                *rootPtr = n;
            } else if (p->left == apBlock) {
                p->left = n;
            } else {
                p->right = n;
            }
            FreeBlock* l = apBlock->left;
            n->left = l;
            if (l) {
                l->setParent(n);
            }
            FreeBlock* r = apBlock->right;
            n->right = r;
            if (r) {
                r->setParent(n);
            }
            n->sizeAndFlags |= 0x4000000000000000ULL;
            n->rootPtr = rootPtr;
            n->prev = apBlock->prev;
            apBlock->prev->next = n;
            apBlock->sizeAndFlags &= ~0x4000000000000000ULL;
            --self->numFreeBlocks;
            return;
        }
        UnlinkTaggedRBNode((TaggedRBNode*)apBlock);
        apBlock->sizeAndFlags &= ~0x4000000000000000ULL;
        --self->numFreeBlocks;
        return;
    }

    apBlock->next->prev = apBlock->prev;
    apBlock->prev->next = apBlock->next;
    --self->numFreeBlocks;
}
}   // namespace ns_ScrapHeap_RemoveFreeBlock

// @f4 0x141b14b50  bscore/ScrapHeap.cpp:114
namespace ns_GetCanService {
// src: PC_PDB_2019 (ScrapHeap::Block / ScrapHeap::FreeBlock; Block's members are reasoned: a 16-byte header whose
// first word is the block size with two flag bits on top, then the previous block)
class ScrapHeap
{
public:
    struct Block
    {
        unsigned __int64 GetSize() const { return uiSizeFlags & 0x3FFFFFFFFFFFFFFFull; }
        char* GetData() { return reinterpret_cast<char*>(this + 1); }

        unsigned __int64 uiSizeFlags;  // +0x00
        Block* pPrev;                  // +0x08
    };

    struct FreeBlock : public Block
    {
        FreeBlock* pLeft;   // +0x10
        FreeBlock* pRight;  // +0x18
    };
};

namespace {
// src: PC_PDB_2019 0x141b14b50
bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpOutAlignedAddress)
{
    char* pStart = apBlock->GetData();
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
    // A padded start leaves room for a free block in front of the aligned address.
    // Q14: the padding is tested as a difference (pAligned != pStart compiles with other registers).
    const unsigned __int64 uiPadding = pAligned - pStart;
    if (uiPadding != 0)
        pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + sizeof(ScrapHeap::FreeBlock) + aAlignment - 1) & ~(aAlignment - 1));
    if (pAligned + aSize <= apBlock->GetData() + apBlock->GetSize()) {
        arpOutAlignedAddress = pAligned;
        return true;
    }
    return false;
}
}
}   // namespace ns_GetCanService

// @f4 0x141b14be0  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141b14c50  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, w);
            w = arpParent->right;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b14d90  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->left;
    }
    TaggedRBNode* wl = w->right;
    TaggedRBNode* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, w);
            w = arpParent->left;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b14ed0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& apNode, TaggedRBNode*& apParent, TaggedRBNode* apGrandparent) {
    TaggedRBNode* uncle = apGrandparent->right;
    if (uncle != 0 && uncle->IsRed()) {
        apParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (apParent->parentAndColor & 1) ? true : false;
    } else {
        if (apNode == apParent->right) {
            RotateInner(arpTreeRoot, apParent);
            TaggedRBNode* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->parentAndColor |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b15020  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& apNode, TaggedRBNode*& apParent, TaggedRBNode* apGrandparent) {
    TaggedRBNode* uncle = apGrandparent->left;
    if (uncle != 0 && uncle->IsRed()) {
        apParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (apParent->parentAndColor & 1) ? true : false;
    } else {
        if (apNode == apParent->left) {
            RotateInner(arpTreeRoot, apParent);
            TaggedRBNode* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->parentAndColor |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b15170  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight {
// Left rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* pChange;
	void* RefCount;
	void* pNative;
	void* pRenderer;
	void* pParent;
	TreeNode* left;
	TreeNode* right;
	uintptr_t parentAndColor;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct FreeTreeNode
{
	TreeNode* SizeFlags;

	void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TreeNode* a_node);
};

void FreeTreeNode::BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TreeNode* apNode)
{
	TreeNode* pivot = apNode->right;
	TreeNode* parent = apNode->GetParent();
	TreeNode* inner = pivot->left;
	pivot->left = apNode;
	apNode->SetParent(pivot);
	apNode->right = inner;
	if (inner)
		inner->SetParent(apNode);
	if (!parent)
		SizeFlags = pivot;
	else if (parent->left == apNode)
		parent->left = pivot;
	else
		parent->right = pivot;
	pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight

// @f4 0x141b151e0  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft {
// A red-black tree node.  src: reasoned name
// (the link block starts at +0x28: left, right, parent; the parent pointer's
// low bit carries the node colour)
struct FreeTreeNode {
    uint8_t pad000[0x28];  // 0x00
    FreeTreeNode* pLeftNode;        // 0x28
    FreeTreeNode* pRightNode;       // 0x30
    FreeTreeNode* ParentAndBlack;      // 0x38 (low bit: colour)
};

// Stores a parent pointer while keeping the node's colour bit.
// src: reasoned name (tagged parent update)
static inline void SetParent(FreeTreeNode* node, FreeTreeNode* parent)
{
    node->ParentAndBlack = reinterpret_cast<FreeTreeNode*>(
        reinterpret_cast<uintptr_t>(parent) |
        (reinterpret_cast<uintptr_t>(node->ParentAndBlack) & static_cast<uintptr_t>(1)));
}

// Rotates the subtree rooted at x to the right, relinking x's left child in its
// place and keeping every parent pointer's colour bit.  src: reasoned name
// (red-black tree right rotation; the first argument is the tree's root slot)
void BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(FreeTreeNode** arpTreeRoot, FreeTreeNode* apNode)
{
    FreeTreeNode* y = apNode->pLeftNode;
    FreeTreeNode* parent = apNode->ParentAndBlack;
    FreeTreeNode* moved = y->pRightNode;

    y->pRightNode = apNode;
    SetParent(apNode, y);

    parent = reinterpret_cast<FreeTreeNode*>(
        reinterpret_cast<uintptr_t>(parent) & ~static_cast<uintptr_t>(1));

    apNode->pLeftNode = moved;
    if (moved)
        SetParent(moved, apNode);

    if (parent == 0)
        *arpTreeRoot = y;
    else if (parent->pRightNode == apNode)
        parent->pRightNode = y;
    else
        parent->pLeftNode = y;

    SetParent(y, parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft

// @f4 0x141b15250  VC/type_traits:1790
void* std_move_ScrapHeap_FreeTreeNode(void* value)
{
    return value;
}

// @f4 0x141b15260
namespace ns_ScrapHeap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class HeapBase_IMemoryStore_dtor
{
public:
    virtual ~HeapBase_IMemoryStore_dtor() throw();

    char pad[0x40];
};

class Region
{
public:
    ~Region() throw() { VirtualFree(block, 0, 0x8000); }

    void* block;
};

class ScrapHeap : public HeapBase_IMemoryStore_dtor
{
public:
    virtual ~ScrapHeap() throw() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* ScrapHeap_scalar_deleting_dtor(uint32_t flags);

    Region region;
};

void* ScrapHeap::ScrapHeap_scalar_deleting_dtor(uint32_t flags)
{
    this->ScrapHeap::~ScrapHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_ScrapHeap_scalar_deleting_dtor

// @f4 0x141b152e0  bscore/win32/bscorememory_win32.inl:36
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, unsigned long long size, unsigned long allocationType, unsigned long protect);

// src: Windows import (VirtualAlloc with MEM_COMMIT, PAGE_READWRITE); true when the pages were committed. Name unknown.
bool BSPlatformVirtualCommit(void* unused, void* address, unsigned long long size)
{
    return VirtualAlloc(address, size, 0x1000, 4) != 0;
}

// @f4 0x141b15310  bscore/win32/bscorememory_win32.inl:44
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_DECOMMIT); true when the pages were decommitted. Name unknown.
bool BSPlatformVirtualDeCommit(void* address, unsigned long long size)
{
    return VirtualFree(address, size, 0x4000) == 1;
}

// @f4 0x141b15370  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_ScrapHeap {
struct ScrapHeap_FreeBlock {
    unsigned __int64 SizeFlags;
    char pad[24];
};

struct FreeTreeNode : public ScrapHeap_FreeBlock {
    FreeTreeNode **ppRoot;
    FreeTreeNode *pLeftNode;
    FreeTreeNode *pRightNode;
    unsigned __int64 ParentAndBlack;
};

inline bool IsRed(FreeTreeNode *node)
{
    return ~(unsigned int)node->ParentAndBlack & 1;
}

char BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(FreeTreeNode **arpTreeRoot, FreeTreeNode **pcurrent, FreeTreeNode **pparent, FreeTreeNode *pnode);
char BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(FreeTreeNode **arpTreeRoot, FreeTreeNode **pcurrent, FreeTreeNode **pparent, FreeTreeNode *pnode);

void BSTIntrusiveRBTree_Insert_ScrapHeap(FreeTreeNode **arpTreeRoot, FreeTreeNode *apInsertNode, FreeTreeNode **arpCurrent) {
    FreeTreeNode *pCurrent = *arpTreeRoot;
    if (pCurrent == nullptr) {
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 insertKey = apInsertNode->SizeFlags & 0x3FFFFFFFFFFFFFFFULL;
    char found = 0;
    FreeTreeNode *pParent;
    FreeTreeNode *pparent;
    while (true) {
        unsigned __int64 sizeFlags = pCurrent->SizeFlags;
        pParent = pCurrent;
        pparent = pCurrent;
        unsigned __int64 currentKey = sizeFlags & 0x3FFFFFFFFFFFFFFFULL;
        if (insertKey < currentKey) {
            pCurrent = pCurrent->pLeftNode;
        } else if (insertKey > currentKey) {
            pCurrent = pCurrent->pRightNode;
        } else {
            *arpCurrent = pCurrent;
            found = 1;
        }
        if (pCurrent == nullptr) {
            break;
        }
        if (found) {
            return;
        }
    }

    if (!found) {
        FreeTreeNode *pcurrent = apInsertNode;
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = (unsigned __int64)pParent & 0xFFFFFFFFFFFFFFFEuLL;
        (&apInsertNode->ppRoot)[0] = arpTreeRoot;
        if (insertKey < (pParent->SizeFlags & 0x3FFFFFFFFFFFFFFFULL)) {
            pParent->pLeftNode = apInsertNode;
        } else {
            pParent->pRightNode = apInsertNode;
        }
        if (IsRed(pParent)) {
            while (true) {
                FreeTreeNode *pnode = (FreeTreeNode *)((unsigned __int64)pParent->ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                char result;
                if (pParent == pnode->pLeftNode) {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(arpTreeRoot, &pcurrent, &pparent, pnode);
                } else {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(arpTreeRoot, &pcurrent, &pparent, pnode);
                }
                if (result) {
                    break;
                }
                pParent = pparent;
            }
        }
        *arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_ScrapHeap

// @f4 0x141b15580  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_ScrapHeap {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode** rootPtr;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_ScrapHeap_FreeTreeNode_uint64_FreeTreeNodeAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_ScrapHeap
