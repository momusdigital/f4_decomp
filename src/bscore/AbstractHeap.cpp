// Functions of bscore/AbstractHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include "fields/AbstractHeap.h"
#include "fields/HeapBlock.h"
#include "types/HeapBlock.h"
#include "types/HeapBlockFreeHead.h"

// @f4 0x141b1e110  bscore/AbstractHeap.cpp:43
namespace ns_AbstractHeap_ctor {
struct ConstructedObject;
void IMemoryStore_ctor(ConstructedObject*);

extern const char AbstractHeap_vftable;

struct AbstractHeap {
    const void* vtable;
    CRITICAL_SECTION lock;
    uint64_t pName;
    uint64_t MinFreeBlockSize;
    uint32_t iPageSize;
    uint32_t iPageSizeFlag;
    uint64_t MemHeapSize;
    uint64_t iInitialSize;
    uint64_t iCurrentSize;
    uint64_t iWastedMemory;
    uint64_t iMemAllocated;
    uint64_t iMemAllocatedHigh;
    uint64_t iBlockMemAllocated;
    uint64_t pMemHeap;
    uint32_t iNumBlocks;
    uint64_t pBlockHead;
    uint64_t pBlockTail;
    uint32_t iNumFreeBlocks;
    uint8_t bAllowDecommits;
    uint8_t bSupportsSwapping;
};

AbstractHeap* AbstractHeap_ctor(AbstractHeap* self, uint64_t aiSize, uint64_t aiInitialSize, uint64_t apName, uint32_t aiPageSize, bool abSupportsSwapping, bool abAllowDecommits)
{
    IMemoryStore_ctor((ConstructedObject*)self);
    self->vtable = &AbstractHeap_vftable;
    InitializeCriticalSection(&self->lock);
    self->iPageSize = aiPageSize;
    self->iWastedMemory = 0;
    self->iMemAllocated = 0;
    self->iMemAllocatedHigh = 0;
    self->iBlockMemAllocated = 0;
    self->pMemHeap = 0;
    self->iNumBlocks = 0;
    self->pBlockHead = 0;
    self->pBlockTail = 0;
    self->iNumFreeBlocks = 0;
    self->bAllowDecommits = abAllowDecommits;
    self->pName = apName;
    self->bSupportsSwapping = abSupportsSwapping;
    self->MemHeapSize = aiSize;
    self->iInitialSize = aiInitialSize;
    self->iCurrentSize = aiInitialSize;
    self->iPageSizeFlag = 0;
    self->MinFreeBlockSize = 0x30;
    return self;
}
}   // namespace ns_AbstractHeap_ctor

// @f4 0x141b1e1e0  bscore/AbstractHeap.cpp:66
uint64_t IMemoryHeap_dtor(uint64_t);

extern unsigned char AbstractHeap_vftable[];

uint64_t AbstractHeap_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(AbstractHeap_vftable);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>((self + 8)));
    return IMemoryHeap_dtor(self);
}

// @f4 0x141b1e220  bscore/AbstractHeap.cpp:71
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* AbstractHeap_GetName(UnkObject* self) {
    return self->unk30;
}

// @f4 0x141b1e230  bscore/AbstractHeap.cpp:1056
namespace ns_AbstractHeap_GetHeapStats {
class _RTL_CRITICAL_SECTION_DEBUG;
struct BSCriticalSection {
    _RTL_CRITICAL_SECTION_DEBUG* CriticalSection_DebugInfo;
    long lockCount, recursionCount;
    void* CriticalSection_OwningThread;
    void* CriticalSection_LockSemaphore;
    size_t CriticalSection_SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection*);

struct HeapStats {
    const char* pName;
    size_t iMemHeapSize, iCurrentSize, iMemAllocated;
    int iNumBlocks, iNumFreeBlocks;
    size_t iFreeSize, iUsedSize, iMinFreeBlock, iMaxFreeBlock;
    size_t iHeapStructSize, iFreeListBytes, iBlockTableBytes, iTotalFree;
};
struct HeapBlock {
    size_t sizeAndFlags;
    size_t GetSize() const { return sizeAndFlags & 0x1fffffffffffffffULL; }
    bool Flag(unsigned bit) const { return ((sizeAndFlags >> bit) & 1) != 0; }
    bool IsFree() const { return Flag(62) && !Flag(61); }
    HeapBlock* links[3];

    HeapBlock* GetNext() {
        return reinterpret_cast<HeapBlock*>(reinterpret_cast<char*>(this + 1) + GetSize());
    }
};
struct HeapLockGuard {
    BSCriticalSection* lock;
    explicit HeapLockGuard(BSCriticalSection* section) : lock(section) { EnterCriticalSection(lock); }
    ~HeapLockGuard() { if (lock) LeaveCriticalSection(lock); }
};
class AbstractHeap {
public:
    virtual void GetHeapStats(HeapStats*, bool);
    BSCriticalSection CriticalSectionO;
    const char* pName;
    size_t MinFreeBlockSize;
    unsigned iPageSize, iPageSizeFlag;
    size_t MemHeapSize, iInitialSize, iCurrentSize, iWastedMemory, iMemAllocated,
           iMemAllocatedHigh, iBlockMemAllocated;
    char* pMemHeap;
    int iNumBlocks;
    HeapBlock* pBlockHead;
    HeapBlock* pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits, bSupportsSwapping;
    HeapBlock* SmallFreeListsA[32];
    class HeapBlockFreeHead* LargeFreeTreeA[32];
};

// src: PC_PDB_2019 0x141b1e230
void AbstractHeap::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo) {
    HeapLockGuard guard(&CriticalSectionO);
    apStats->pName = pName;
    apStats->iMemHeapSize = static_cast<unsigned>(MemHeapSize);
    apStats->iCurrentSize = static_cast<unsigned>(iCurrentSize);
    apStats->iMemAllocated = static_cast<int>(iMemAllocated);
    apStats->iNumBlocks = iNumBlocks;
    apStats->iNumFreeBlocks = iNumFreeBlocks;
    apStats->iHeapStructSize = sizeof(*this);
    apStats->iFreeListBytes = sizeof(SmallFreeListsA) + sizeof(LargeFreeTreeA);
    apStats->iBlockTableBytes = iNumBlocks * static_cast<int>(sizeof(HeapBlock));
    HeapBlock* block = pBlockHead;
    apStats->iFreeSize = static_cast<int>(iMemAllocated - iBlockMemAllocated);
    apStats->iUsedSize = static_cast<int>(iBlockMemAllocated);
    apStats->iMinFreeBlock = 0xfffffff;
    apStats->iMaxFreeBlock = 0;
    if (abFullBlockInfo) {
        apStats->iFreeSize = 0;
        apStats->iUsedSize = 0;
        while (block) {
            if (block->IsFree()) {
                size_t size = block->GetSize();
                apStats->iFreeSize += static_cast<int>(size + sizeof(HeapBlock));
                if (size < apStats->iMinFreeBlock)
                    apStats->iMinFreeBlock = static_cast<int>(size);
                if (size > apStats->iMaxFreeBlock)
                    apStats->iMaxFreeBlock = static_cast<int>(size);
            } else {
                apStats->iUsedSize += static_cast<int>(block->GetSize() + sizeof(HeapBlock));
            }
            block = block == pBlockTail ? 0 : block->GetNext();
        }
        if (!apStats->iNumFreeBlocks)
            apStats->iMinFreeBlock = 0;
    }
    apStats->iTotalFree = apStats->iMemHeapSize - apStats->iMemAllocated + apStats->iFreeSize;
}
}   // namespace ns_AbstractHeap_GetHeapStats

// @f4 0x141b1e3b0  bscore/AbstractHeap.cpp:1130
namespace ns_AbstractHeap_GetMemoryStats {
struct AbstractHeap {
    char unk00[0x30];
    void* pName;            // 30
    char unk38[0x10];
    unsigned int blocks;   // 48
    char unk4c[0xc];
    unsigned int capacity; // 58
    char unk5c[0xc];
    unsigned int used;     // 68
    char unk6c[0xc];
    unsigned int freeSize; // 78
    char unk7c[0xc];
    unsigned int iNumBlocks;    // 88
};

struct MemoryStats {
    void* pName;                 // 00
    unsigned long long used;    // 08
    unsigned long long capacity;// 10
    unsigned long long blocks;  // 18
    unsigned int uiOverhead;      // 20
    unsigned int unk24;         // 24
    unsigned long long inUse;   // 28
};

// src: reasoned; fills the heap statistics. Name unknown.
void AbstractHeap_GetMemoryStats(AbstractHeap* heap, MemoryStats* apStats)
{
    apStats->pName = heap->pName;
    apStats->used = heap->used;
    apStats->capacity = heap->capacity;
    apStats->blocks = heap->blocks;
    apStats->uiOverhead = heap->iNumBlocks * 32 + 0x2a8;
    apStats->inUse = heap->capacity - heap->freeSize;
}
}   // namespace ns_AbstractHeap_GetMemoryStats

// @f4 0x141b1e3f0  bscore/AbstractHeap.cpp:1146
class MemoryHeap;

bool AbstractHeap_ShouldTrySmallBlockPools(const MemoryHeap*)
{
    return true;
}

// @f4 0x141b1e400  bscore/AbstractHeap.cpp:76
namespace ns_AbstractHeap_GetPageSize {
struct AbstractHeap
{
    uint8_t unk00[0x40];
    uint32_t iPageSize; // 0x40
};

// Returns the 32-bit field at offset 0x40.
uint32_t AbstractHeap_GetPageSize(const AbstractHeap* object)
{
    return object->iPageSize;
}
}   // namespace ns_AbstractHeap_GetPageSize

// @f4 0x141b1e410  bscore/AbstractHeap.cpp:96
struct AllocationContext;

struct AllocationDispatch
{
    void (*allocationOperations[15])();
    void* (*reserve)(AllocationContext*, size_t, size_t);
};

struct AllocationContext
{
    AllocationDispatch* dispatch;
    uint8_t allocatorState[0x40];
    size_t reserveSize;
    size_t committedSize;
    size_t alignment;
    uint8_t arenaState[0x20];
    void* reservation;
    uint8_t trackingState[0x20];
    uint8_t availableBins[256];
    uint8_t occupiedBins[256];
};

void AbstractHeap_InitHeap(AllocationContext* context)
{
    context->reservation = context->dispatch->reserve(context, context->reserveSize, context->alignment);
    if (!context->reservation)
        exit(0);

    memset(context->availableBins, 0, sizeof(context->availableBins));
    memset(context->occupiedBins, 0, sizeof(context->occupiedBins));
}

// @f4 0x141b1e470  bscore/AbstractHeap.cpp:111
namespace ns_AbstractHeap_DeleteHeap {
extern "C" void HeapBlockFreeHead_TreeRemove(void* node);

struct Node {
    uint64_t flags;
    uint8_t unk08[8];
    Node* prev;
    Node* next;
};

struct AbstractHeap {
    uint8_t unk00[0x48];
    uint8_t unk48[0x38];
    uint8_t unk80[0x20];
    uint32_t iNumFreeBlocks;
    uint8_t unk_a4[4];
    Node* buckets_a8[0x20];
    Node* buckets_1a8[0x20];
};

extern "C" void AbstractHeap_DeleteHeap(AbstractHeap* self)
{
    const uint64_t mask = 0x1fffffffffffffffULL;
    const uint64_t clearMask = 0xbfffffffffffffffULL;

    Node** bucket = self->buckets_a8;
    for (uint32_t i = 0; i < 0x20; ++i) {
        Node* node = *bucket;
        while (node != nullptr) {
            uint64_t v = (node->flags & mask) + 0xf;
            v >>= 4;
            uint64_t idx = v > 1 ? v : 1;
            --idx;
            if (idx < 0x20) {
                if (self->buckets_a8[idx] == node) {
                    self->buckets_a8[idx] = node->next;
                }
                Node* prev = node->prev;
                Node* next = node->next;
                if (prev != nullptr) {
                    prev->next = next;
                }
                if (next != nullptr) {
                    next->prev = prev;
                }
                node->prev = nullptr;
                node->next = nullptr;
            } else {
                HeapBlockFreeHead_TreeRemove(node);
            }
            node->flags &= clearMask;
            --self->iNumFreeBlocks;
            node = *bucket;
        }
        ++bucket;
    }

    Node** bucket2 = self->buckets_1a8;
    for (uint32_t i = 0; i < 0x20; ++i) {
        Node* node = *bucket2;
        while (node != nullptr) {
            uint64_t v = (node->flags & mask) + 0xf;
            v >>= 4;
            uint64_t idx = v > 1 ? v : 1;
            --idx;
            if (idx < 0x20) {
                if (self->buckets_a8[idx] == node) {
                    self->buckets_a8[idx] = node->next;
                }
                Node* prev = node->prev;
                Node* next = node->next;
                if (prev != nullptr) {
                    prev->next = next;
                }
                if (next != nullptr) {
                    next->prev = prev;
                }
                node->prev = nullptr;
                node->next = nullptr;
            } else {
                HeapBlockFreeHead_TreeRemove(node);
            }
            node->flags &= clearMask;
            --self->iNumFreeBlocks;
            node = *bucket2;
        }
        ++bucket2;
    }

    void** vtbl = *reinterpret_cast<void***>(self);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x80);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0x10])(self, arg);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x80) = nullptr;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x48) = nullptr;
}
}   // namespace ns_AbstractHeap_DeleteHeap

// @f4 0x141b1ee20  bscore/AbstractHeap.cpp:582
namespace ns_AbstractHeap_BaseFree {
class AbstractHeap;
class HeapBlock;
class AbstractHeap {
protected:
    void BaseFree(void * apPointer);
    void TryAndDefragment(HeapBlock *);
    void AddBlockToFreeList(HeapBlock *);
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x141b1ee20
void AbstractHeap::BaseFree(void * apPointer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apPointer;
    struct { uint8_t * v; } w_lpCriticalSection;

    if (a1 != (uint8_t *)0x0) {
        w_lpCriticalSection.v = (uint8_t *)(self + 8);
        EnterCriticalSection(w_lpCriticalSection.v);
        *(uint64_t *)(self + 0x78) = *(int64_t *)(self + 0x78) + (-0x20 - ((*(uint64_t *)((int64_t)a1 + -0x20) & 0x1fffffffffffffff) + 0xf & 0xfffffffffffffff0));
        ((AbstractHeap *)(self))->AddBlockToFreeList((HeapBlock *)((uint8_t *)((int64_t)a1 + -0x20)));
        ((AbstractHeap *)(self))->TryAndDefragment((HeapBlock *)((uint8_t *)((int64_t)a1 + -0x20)));
        if (w_lpCriticalSection.v != (uint8_t *)0x0) {
            LeaveCriticalSection(w_lpCriticalSection.v);
        }
    }
    return;
}
}   // namespace ns_AbstractHeap_BaseFree

// @f4 0x141b1eeb0  bscore/AbstractHeap.cpp:81
class AbstractHeap;

int AbstractHeap_CreateMorePages(const AbstractHeap*)
{
    return 0;
}

// @f4 0x141b1eec0  bscore/AbstractHeap.cpp:86
class AbstractHeap;

int AbstractHeap_CleanExtraPages(const AbstractHeap*)
{
    return 0;
}

// @f4 0x141b1eed0  bscore/AbstractHeap.cpp:90
class AbstractHeap;

void AbstractHeap_DecommitPages(AbstractHeap*)
{
}

// @f4 0x141b1eee0  bscore/AbstractHeap.cpp:92
class MemoryHeap;

void AbstractHeap_CommitPages(MemoryHeap*)
{
}

// @f4 0x141b1eef0  bscore/AbstractHeap.cpp:644
namespace ns_AbstractHeap_MergeFreeBlocks {

class AbstractHeap
{
public:
    void MergeFreeBlocks(HeapBlock* apFree1, HeapBlock* apFree2);

private:
    char pad00[0x88];
    int iNumFreeBlocks;
    char pad8C[0xC];
    HeapBlock* pBlockTail;
    char padA0[0x580];

    void RemoveBlockFromFreeList(HeapBlock* block);
    void AddBlockToFreeList(HeapBlock* block);
};

extern "C" void AbstractHeap_AddBlockToFreeList(AbstractHeap* heap, HeapBlock* block);
extern "C" void AbstractHeap_RemoveBlockFromFreeList(AbstractHeap* heap, HeapBlock* block);

// src: PC_PDB_2019 0x141b1eef0
void AbstractHeap::MergeFreeBlocks(HeapBlock* apFree1, HeapBlock* apFree2)
{
    AbstractHeap_RemoveBlockFromFreeList(this, apFree1);
    AbstractHeap_RemoveBlockFromFreeList(this, apFree2);

    uint64_t flag = apFree2->uiMemSize & 0x2000000000000000ull;
    apFree1->uiMemSize |= flag;

    uint64_t mask = 0x1fffffffffffffffull;
    uint64_t size = apFree2->uiMemSize & mask;
    uint64_t sizeFlags = apFree1->uiMemSize & mask;
    uint64_t highFlags = apFree1->uiMemSize & 0xe000000000000000ull;

    size = (size + 0xF) & 0xfffffffffffffff0ull;
    sizeFlags = sizeFlags + 0x20 + size;
    apFree1->uiMemSize = sizeFlags | highFlags;

    if (apFree2 == pBlockTail)
        pBlockTail = apFree1;
    else
        *(HeapBlock**)((uint8_t*)apFree2 + (apFree2->uiMemSize & mask) + 0x28) = apFree1;

    --iNumFreeBlocks;
    AbstractHeap_AddBlockToFreeList(this, apFree1);
}
}   // namespace ns_AbstractHeap_MergeFreeBlocks

// @f4 0x141b1efb0  bscore/AbstractHeap.cpp:732
__int64 AbstractHeap_MergeFreeBlocks(__int64, __int64, __int64);
void AbstractHeap_CleanEnd(__int64);
void AbstractHeap_AddBlockToFreeList(__int64, __int64);
void AbstractHeap_RemoveBlockFromFreeList(__int64, __int64);

void AbstractHeap_TryAndDefragment(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value;
    __int64 value2;
    __int64 ptr3;
    __int64 value3;
    ptr = obj2;
    if (obj2 != 0) {
        ptr2 = *(__int64 *)&((fields::HeapBlock *)obj2)->pPrevious;
        if (ptr2 != 0) {
            again:
            value = (unsigned __int64)*(__int64*)ptr2 >> 62;
            if (((unsigned char)value & 1) != 0) {
                value = AbstractHeap_MergeFreeBlocks(obj, ptr2, ptr);
                ptr = ptr2;
                ptr2 = *(__int64*)(ptr2 + 8);
                if (ptr2 != 0) goto again;
            }
        }
        if (ptr != *(__int64 *)&((fields::AbstractHeap *)obj)->pBlockTail) {
            value2 = -2305843009213693952;
            again2:
            ptr3 = (*(__int64*)ptr & 2305843009213693951) + 32 + ptr;
            if (((unsigned char)(__int64)((unsigned __int64)*(__int64*)ptr3 >> 62) & 1) != 0) {
                AbstractHeap_RemoveBlockFromFreeList(obj, ptr);
                AbstractHeap_RemoveBlockFromFreeList(obj, ptr3);
                *(__int64*)ptr |= *(__int64*)ptr3 & 2305843009213693952;
                value3 = *(__int64*)ptr;
                *(__int64*)ptr = ((((*(__int64*)ptr3 & 2305843009213693951) + 15) & -16) + 32 + (value3 & 2305843009213693951)) | (value3 & value2);
                if (ptr3 == *(__int64 *)&((fields::AbstractHeap *)obj)->pBlockTail) {
                    *(__int64 *)&((fields::AbstractHeap *)obj)->pBlockTail = ptr;
                } else {
                    *(__int64*)((char*)(*(__int64*)ptr3 & 2305843009213693951) + ptr3 + 40) = ptr;
                }
                ((fields::AbstractHeap *)obj)->iNumBlocks -= 1;
                AbstractHeap_AddBlockToFreeList(obj, ptr);
                if (ptr != *(__int64 *)&((fields::AbstractHeap *)obj)->pBlockTail) goto again2;
            }
        }
    }
    AbstractHeap_CleanEnd(obj);
}

// @f4 0x141b1f110  bscore/AbstractHeap.cpp:685
namespace ns_AbstractHeap_CleanEnd {
class HeapBlock {
public:
    unsigned __int64 GetSize() const { return uiHeader & 0x1fffffffffffffffull; }
    bool IsFree() const { return (uiHeader >> 62) & 1; }

    unsigned __int64 uiHeader;
    HeapBlock* pPrev;
    HeapBlock* pNext;
    HeapBlock* pUnk18;
};


struct BSCriticalSection {
    char data[40];
};

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();
    virtual unsigned __int64 Vfn18(char* apBase, unsigned __int64 auiCurrentSize, unsigned __int64 auiAmount);
};

class AbstractHeap : public IMemoryHeap {
protected:
    void RemoveBlockFromFreeList(HeapBlock* apBlock);
    void CleanEnd();

    BSCriticalSection CriticalSectionO;
    const char* pName;
    unsigned __int64 MinFreeBlockSize;
    unsigned int iPageSize;
    unsigned int iPageSizeFlag;
    unsigned __int64 MemHeapSize;
    unsigned __int64 iInitialSize;
    unsigned __int64 iCurrentSize;
    unsigned __int64 iWastedMemory;
    unsigned __int64 iMemAllocated;
    unsigned __int64 iMemAllocatedHigh;
    unsigned __int64 iBlockMemAllocated;
    char* pMemHeap;
    int iNumBlocks;
    HeapBlock* pBlockHead;
    HeapBlock* pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits;
    bool bSupportsSwapping;
    HeapBlock* SmallFreeListsA[32];
    HeapBlockFreeHead* LargeFreeTreeA[32];
};

// src: PC_PDB_2019 0x141b1f110
void AbstractHeap::CleanEnd()
{
    char* pEnd = pMemHeap + iMemAllocated;
    HeapBlock* pBlock = pBlockTail;
    HeapBlock* pFirst = pBlockHead;
    while (pBlock) {
        if (!pBlock->IsFree() || (char*)(pBlock + 1) + pBlock->GetSize() != pEnd)
            break;
        RemoveBlockFromFreeList(pBlock);
        pEnd -= sizeof(HeapBlock) + ((pBlock->GetSize() + 15) & ~15ull);
        --iNumBlocks;
        if (pFirst == pBlock) {
            pBlock = 0;
            pBlockHead = 0;
            break;
        }
        pBlock = pBlock->pPrev;
    }
    pBlockTail = pBlock;
    iMemAllocated = pEnd - pMemHeap;

    if (iPageSize) {
        unsigned __int64 uiExcess = iCurrentSize - iMemAllocated;
        if (iCurrentSize - uiExcess < iInitialSize)
            uiExcess = iCurrentSize - iInitialSize;
        if (uiExcess >= iPageSize && bAllowDecommits)
            iCurrentSize -= Vfn18(pMemHeap, iCurrentSize, uiExcess);
    }
}
}   // namespace ns_AbstractHeap_CleanEnd

// @f4 0x141b1f270  bscore/AbstractHeap.cpp:866
namespace ns_AbstractHeap_AddBlockToFreeList {
class HeapBlock
{
public:
    unsigned __int64 uiMemSize;     // 0x00
    HeapBlock* pPrevious;           // 0x08
    union
    {
        HeapBlock* pPrevFree;
    } FreeOrUsed;                   // 0x10
    HeapBlock* pNextFree;           // 0x18

    unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
};

class HeapBlockFreeHead
{
public:
    static void TreeInsert(HeapBlockFreeHead*& arpRoot, HeapBlock* apBlock);
};

class AbstractHeap
{
public:
    void* vtable;                           // 0x00 (IMemoryHeap)
    char CriticalSectionO[0x28];            // 0x08
    const char* pName;                      // 0x30
    unsigned __int64 MinFreeBlockSize;      // 0x38
    unsigned int iPageSize;                 // 0x40
    unsigned int iPageSizeFlag;             // 0x44
    unsigned __int64 MemHeapSize;           // 0x48
    unsigned __int64 iInitialSize;          // 0x50
    unsigned __int64 iCurrentSize;          // 0x58
    unsigned __int64 iWastedMemory;         // 0x60
    unsigned __int64 iMemAllocated;         // 0x68
    unsigned __int64 iMemAllocatedHigh;     // 0x70
    unsigned __int64 iBlockMemAllocated;    // 0x78
    char* pMemHeap;                         // 0x80
    int iNumBlocks;                         // 0x88
    HeapBlock* pBlockHead;                  // 0x90
    HeapBlock* pBlockTail;                  // 0x98
    int iNumFreeBlocks;                     // 0xA0
    bool bAllowDecommits;                   // 0xA4
    bool bSupportsSwapping;                 // 0xA5
    HeapBlock* SmallFreeListsA[32];         // 0xA8
    HeapBlockFreeHead* LargeFreeTreeA[32];  // 0x1A8

protected:
    void AddBlockToFreeList(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141b1f270
void AbstractHeap::AddBlockToFreeList(HeapBlock* apBlock)
{
    apBlock->uiMemSize |= 0x4000000000000000ull;
    unsigned __int64 size = apBlock->GetSize();
    apBlock->pNextFree = 0;
    apBlock->FreeOrUsed.pPrevFree = 0;
    unsigned __int64 units = (size + 0xf) >> 4;
    unsigned __int64 index = (units > 1 ? units : 1) - 1;
    if (index < 32)
    {
        HeapBlock* pHead = SmallFreeListsA[index];
        if (pHead)
        {
            apBlock->pNextFree = pHead;
            HeapBlock* pPrev = pHead->FreeOrUsed.pPrevFree;
            apBlock->FreeOrUsed.pPrevFree = pPrev;
            if (pPrev)
                pPrev->pNextFree = apBlock;
            pHead->FreeOrUsed.pPrevFree = apBlock;
        }
        SmallFreeListsA[index] = apBlock;
    }
    else
    {
        unsigned long bit = 0;
        _BitScanReverse64(&bit, (size + 0x3ff) >> 10);
        HeapBlockFreeHead::TreeInsert(LargeFreeTreeA[bit], apBlock);
    }
    ++iNumFreeBlocks;
}
}   // namespace ns_AbstractHeap_AddBlockToFreeList

// @f4 0x141b1f330  bscore/AbstractHeap.cpp:901
namespace ns_AbstractHeap_RemoveBlockFromFreeList {
extern "C" void HeapBlockFreeHead_TreeRemove(void* node);

struct AbstractHeap {
    uint8_t unk00[0xa0];
    uint32_t iNumFreeBlocks;
    uint8_t unk_a4[4];
    void* buckets[0x20];
};

struct HeapBlock {
    uint64_t uiMemSize;
    uint8_t unk08[8];
    HeapBlock* FreeOrUsed;
    HeapBlock* pNextFree;
};

extern "C" void AbstractHeap_RemoveBlockFromFreeList(AbstractHeap* self, HeapBlock* apBlock)
{
    uint64_t rax = apBlock->uiMemSize;
    uint64_t rcx = 0x1fffffffffffffffULL;
    rax &= rcx;
    rcx = 1;
    if (((rax + 0xf) >> 4) > rcx) {
        rcx = (rax + 0xf) >> 4;
    }
    --rcx;
    if (rcx < 0x20) {
        if (self->buckets[rcx] == apBlock) {
            self->buckets[rcx] = apBlock->pNextFree;
        }
        HeapBlock* prev = apBlock->FreeOrUsed;
        HeapBlock* next = apBlock->pNextFree;
        if (prev != nullptr) {
            prev->pNextFree = next;
        }
        if (next != nullptr) {
            next->FreeOrUsed = prev;
        }
        apBlock->FreeOrUsed = nullptr;
        apBlock->pNextFree = nullptr;
    } else {
        HeapBlockFreeHead_TreeRemove(apBlock);
    }
    apBlock->uiMemSize &= 0xbfffffffffffffffULL;
    --self->iNumFreeBlocks;
}
}   // namespace ns_AbstractHeap_RemoveBlockFromFreeList

// @f4 0x141b1f3e0  bscore/AbstractHeap.cpp:157
// src: reasoned; the index of the highest set bit of the size in KB (rounded up), a size class. Name unknown.
unsigned long AbstractHeap_GetLargeFreeTreeForSize(unsigned long long size)
{
    unsigned long index = 0;
    _BitScanReverse64(&index, (size + 0x3ff) >> 10);
    return index;
}

// @f4 0x141b1f400  bscore/AbstractHeap.cpp:141
namespace ns_AbstractHeap_AllocateAlignImpl {
// Allocates an aligned block from the heap.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
public:
    void* AbstractHeap_AllocateAlignImpl(size_t size, uint32_t alignment);   // AbstractHeap's AllocateAlignImpl (slot 04)
    void* AbstractHeap_BaseAllocate(size_t size, size_t alignment, bool);   // the heap's own allocation
};

void* AbstractHeap::AbstractHeap_AllocateAlignImpl(size_t auiSize, uint32_t auiAlignment)
{
    return AbstractHeap_BaseAllocate(auiSize, auiAlignment, true);
}
}   // namespace ns_AbstractHeap_AllocateAlignImpl

// @f4 0x141b1f420  bscore/AbstractHeap.cpp:152
void* AbstractHeap_BaseAllocate(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; AbstractHeap_BaseAllocate with the 32-bit size widened and the flag clear. Name unknown.
void* AbstractHeap_TryAllocateImpl(void* heap, void* memory, unsigned int size)
{
    return AbstractHeap_BaseAllocate(heap, memory, size, false);
}

// @f4 0x141b1f430
namespace ns_AbstractHeap_scalar_deleting_dtor {
struct AbstractHeap;

struct AbstractHeap
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char AbstractHeap_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* IMemoryHeap_dtor(void*);

void* AbstractHeap_scalar_deleting_dtor(AbstractHeap* apArg1, int apArg2)
{
    apArg1->m0 = AbstractHeap_vftable;
    DeleteCriticalSection(&apArg1->m8);
    IMemoryHeap_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AbstractHeap_scalar_deleting_dtor
