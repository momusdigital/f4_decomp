// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/IMemoryStore.h"

// @f4 0x141b1b910  bscore/BSSmallBlockAllocator.cpp:118
struct Member
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0x1FE0];
    Member member; // 0x1FE0
};

// The owner of the member (the member lives at 0x1FE0).
Owner* BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(Member* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0x1FE0);
}

// @f4 0x141b1b920  bscore/BSSmallBlockAllocator.cpp:127
namespace ns_BSSmallBlockAllocatorUtil_Pool_ctor {
struct Pool
{
    uint64_t pPageList;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Pool* BSSmallBlockAllocatorUtil_Pool_ctor(Pool* self)
{
    self->pPageList = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_ctor

// @f4 0x141b1b940  bscore/BSSmallBlockAllocator.cpp:130
// Does nothing (an empty override or callback).
void BSSmallBlockAllocatorUtil_Pool_dtor()
{
}

// @f4 0x141b1b950  bscore/BSSmallBlockAllocator.cpp:136
struct ListNode {
    ListNode* prev;
    ListNode* next;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint16_t unk1a;
};

struct ListHead {
    ListNode* head;
    ListNode* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

void BSSmallBlockAllocatorUtil_Pool_RemovePage(ListHead* list, ListNode* node)
{
    ListNode* next = node->next;

    if (next == node) {
        list->head = 0;
    } else {
        if (node == list->head)
            list->head = next;
        next->prev = node->prev;
        node->prev->next = next;
    }

    if (node == list->tail)
        list->tail = 0;

    uint16_t end = node->unk1a;
    list->unk10 -= end;
    uint16_t start = node->unk18;
    list->unk18 += 0xffffe000;
    list->unk14 += (uint32_t)(end - start);

    node->next = 0;
    node->prev = 0;
}

// @f4 0x141b1b9b0  bscore/BSSmallBlockAllocator.cpp:206
namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPageExternal {
struct BlockPage {
    BlockPage* pLeft;       // 0x00
    BlockPage* pRight;       // 0x08
    void* pBlocks;             // 0x10
    uint16_t count;             // 0x18
    uint16_t total;             // 0x1a
};

struct Pool {
    BlockPage* head;       // 0x00
    BlockPage* tail;       // 0x08
    uint32_t freeCount;         // 0x10
    uint32_t usedCount;         // 0x14
    uint32_t totalBytes;        // 0x18
    uint32_t elementSize;       // 0x1c
    void AddPageExternal(BlockPage* page);
};

// BSSmallBlockAllocatorUtil_Pool_AddPageExternal
void Pool::AddPageExternal(BlockPage* apPage)
{
    apPage->pLeft = 0;
    apPage->pRight = 0;
    uint32_t size = elementSize;
    uint32_t remaining = 0x1fe0;
    char* element = (char*)apPage - 0x1fe0;
    void* last = 0;
    uint16_t count = 0;
    while (size <= remaining) {
        remaining -= size;
        *(void**)element = last;
        last = element;
        element += size;
        ++count;
    }
    apPage->count = count;
    apPage->total = count;
    apPage->pBlocks = last;
    freeCount += count;
    usedCount += apPage->count - count;
    totalBytes += 0x2000;
    if (head) {
        apPage->pRight = head;
        apPage->pLeft = head->pLeft;
        head->pLeft->pRight = apPage;
        head->pLeft = apPage;
    } else {
        apPage->pRight = apPage;
        apPage->pLeft = apPage;
    }
    head = apPage;
    if (!tail)
        tail = apPage;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPageExternal

// @f4 0x141b1bb40  bscore/BSSmallBlockAllocator.cpp:295
namespace ns_BSSmallBlockAllocatorUtil_Pool_AllocateFromPage {
// Fixed-size item block: a free list of items and its link in the owner's block ring.
struct BlockPage {
    BlockPage* pRight;
    BlockPage* pLeft;
    void** freeList;
    uint16_t capacity;
    uint16_t freeCount;
};

// Ring of item blocks with running item and byte totals.
struct Pool {
    BlockPage* head;
    BlockPage* cursor;
    int32_t freeItems;
    int32_t usedItems;
    int32_t size;

    void Remove(BlockPage* block) {
        BlockPage* next = block->pLeft;
        if (next == block) {
            head = 0;
        } else {
            if (block == head)
                head = next;
            next->pRight = block->pRight;
            block->pRight->pLeft = next;
        }
        if (block == cursor)
            cursor = 0;
        uint32_t free = block->freeCount;
        freeItems -= free;
        usedItems -= block->capacity - free;
        size -= 0x2000;
        block->pLeft = 0;
        block->pRight = 0;
    }

    void Add(BlockPage* block) {
        uint32_t free = block->freeCount;
        freeItems += free;
        usedItems += block->capacity - free;
        size += 0x2000;
        if (head) {
            block->pLeft = head;
            block->pRight = head->pRight;
            head->pRight->pLeft = block;
            head->pRight = block;
        } else {
            block->pLeft = block;
            block->pRight = block;
            head = block;
        }
    }

    void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(BlockPage* block);
};

void* Pool::BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(BlockPage* apPage) {
    void** item = apPage->freeList;
    apPage->freeList = static_cast<void**>(*item);
    --apPage->freeCount;
    --freeItems;
    ++usedItems;
    if (apPage->freeCount == 0) {
        Remove(apPage);
        Add(apPage);
    } else {
        cursor = apPage;
    }
    return item;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AllocateFromPage

// @f4 0x141b1bc20  bscore/BSSmallBlockAllocator.cpp:329
namespace ns_BSSmallBlockAllocatorUtil_Pool_DeallocateToPage {
struct BlockPage {
    BlockPage* next;      // 0x00
    BlockPage* prev;      // 0x08
    void* freeList;                 // 0x10
    uint16_t capacity;              // 0x18
    uint16_t freeCount;             // 0x1a
};

struct Pool {
    BlockPage* head;      // 0x00
    BlockPage* tail;      // 0x08
    int32_t freeTotal;              // 0x10
    int32_t usedTotal;              // 0x14
    int32_t bytes;                  // 0x18

    bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(BlockPage* block, void** item);
};

bool Pool::BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(BlockPage* apPage, void** apPtr)
{
    *apPtr = apPage->freeList;
    ++apPage->freeCount;
    apPage->freeList = apPtr;
    --usedTotal;
    ++freeTotal;
    bool result = false;
    if (apPage->freeCount != 1 || apPage == head)
        result = apPage->freeCount == apPage->capacity;
    else {
    BlockPage* prev = apPage->prev;
    BlockPage* null = 0;
    if (prev == apPage) {
        head = null;
    } else {
        prev->next = apPage->next;
        apPage->next->prev = prev;
    }
    if (apPage == tail)
        tail = null;
    int32_t n = apPage->freeCount;
    freeTotal -= n;
    usedTotal += n - apPage->capacity;
    bytes -= 0x2000;
    apPage->prev = null;
    apPage->next = null;
    n = apPage->freeCount;
    freeTotal += n;
    usedTotal += apPage->capacity - n;
    bytes += 0x2000;
    if (head) {
        apPage->prev = head;
        apPage->next = head->next;
        head->next->prev = apPage;
        head->next = apPage;
    } else {
        apPage->prev = apPage;
        apPage->next = apPage;
    }
    head = apPage;
    if (tail == null)
        tail = apPage;
    }
    return result;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_DeallocateToPage

// @f4 0x141b1bd00  bscore/BSSmallBlockAllocator.cpp:239
namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPage {
struct BlockPage
{
    BlockPage* next;
    BlockPage* prev;
    void* block;
    uint16_t count;
    uint16_t used;
    uint16_t blockSize;
    uint16_t magic;
};

struct Pool
{
    BlockPage* tail;
    BlockPage* head;
    uint32_t count;
    uint32_t freeCount;
    uint32_t totalSize;
    uint32_t blockSize;
    void AddPage(BlockPage* chunk, uint8_t* memory);
};

void Pool::AddPage(BlockPage* apPage, uint8_t* apBuffer)
{
    uint32_t blockSize = this->blockSize;
    void* previous = 0;

    (&apPage->magic)[0] = 0xdeaf;
    (&apPage->blockSize)[0] = (uint16_t)blockSize;
    apPage->next = 0;
    apPage->prev = 0;

    uint32_t remaining = 0x2000;
    uint16_t count = 0;
    uint8_t* block = apBuffer;
    while (remaining >= blockSize)
    {
        *(void**)block = previous;
        remaining -= blockSize;
        previous = block;
        block += blockSize;
        ++count;
    }

    apPage->count = count;
    apPage->used = count;
    apPage->block = previous;

    this->count += count;
    freeCount += apPage->count - count;
    totalSize += 0x2000;

    if (tail != 0)
    {
        apPage->prev = tail;
        apPage->next = tail->next;
        tail->next->prev = apPage;
        tail->next = apPage;
    }
    else
    {
        apPage->prev = apPage;
        apPage->next = apPage;
    }

    tail = apPage;
    if (head == 0)
        head = apPage;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPage

// @f4 0x141b1be00  bscore/BSSmallBlockAllocator.cpp:1142
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_ctor {
namespace BSSmallBlockAllocatorUtil {
class UserPoolBase;
}

class BSSmallBlockAllocator;


void BSSmallBlockAllocator_RegisterUserPool(BSSmallBlockAllocator* owner, BSSmallBlockAllocatorUtil::UserPoolBase* pool, unsigned int reserve);

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
    struct Pool {
        unsigned __int64 Word0;
        unsigned __int64 Word1;
        unsigned __int64 Word2;
        union {
            unsigned __int64 Word3;
            struct {
                unsigned int Reserved24;
                unsigned int BlockStride;
            };
        };
    };

    UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);

    virtual ~UserPoolBase() {}

    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

}

// src: PC_PDB_2019 0x141b1be00
BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve)
    : MyPool(), pOwner(apOwner), InitialReserve(aInitialReserve)
{
    MyPool.BlockStride = ((unsigned int)aElemSize + 7u) & ~7u;
    if (apOwner) {
        BSSmallBlockAllocator_RegisterUserPool(apOwner, this, aInitialReserve);
    }
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_ctor

// @f4 0x141b1be60  bscore/BSSmallBlockAllocator.cpp:1150
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_dtor {
// The destructor of BSSmallBlockAllocatorUtil::UserPoolBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSSmallBlockAllocatorUtil {
// src: RTTI
class UserPoolBase {
public:
    virtual ~UserPoolBase();
};
}

BSSmallBlockAllocatorUtil::UserPoolBase::~UserPoolBase()
{
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_dtor

// @f4 0x141b1be80  bscore/BSSmallBlockAllocator.cpp:1155
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate {
void* BSSmallBlockAllocator_AllocateFromPool(void* owner, void* part, bool flag);

// src: reasoned layout: a part at +8 and its owner at +0x28
struct UserPoolBase {
    void* unk00;     // 00
    char part[0x20]; // 08
    void* owner;     // 28
    void* BaseAllocate();
};

// src: reasoned; BSSmallBlockAllocator_AllocateFromPool on the owner with the +8 part and true. Name unknown.
void* UserPoolBase::BaseAllocate()
{
    return BSSmallBlockAllocator_AllocateFromPool(owner, part, true);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate

// @f4 0x141b1bea0  bscore/BSSmallBlockAllocator.cpp:1165
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate {
void* BSSmallBlockAllocator_DeallocateToUserPool(void* owner, void* object, void* value);

// src: reasoned layout: the owner at +0x28
struct UserPoolBase {
    char unk00[0x28];
    void* owner;     // 28
    void* BaseDeallocate(void* value);
};

// src: reasoned; BSSmallBlockAllocator_DeallocateToUserPool on the owner with this object and the value. Name unknown.
void* UserPoolBase::BaseDeallocate(void* apPtr)
{
    return BSSmallBlockAllocator_DeallocateToUserPool(owner, this, apPtr);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate

// @f4 0x141b1c1a0  bscore/BSSmallBlockAllocator.cpp:657
namespace ns_BSSmallBlockAllocator_GetMemoryStats {
// src: reasoned layout. The memory-usage record an allocator fills for the memory manager's statistics.
struct MemoryStats {
    const char* name;      // 00
    uint64_t usedBytes;    // 08
    uint64_t committed;    // 10
    uint64_t reserved;     // 18
    uint32_t overhead;     // 20
    uint32_t unk24;
    uint64_t freeBytes;    // 28
};

// src: reasoned layout. One size class of the small-block allocator (blocks of (index + 1) * 8 bytes).
struct SmallBlockPool {
    uint32_t freeBlocks;   // 00
    uint32_t usedBlocks;   // 04
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: RTTI (.?AVBSSmallBlockAllocator@@); fields from this function
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();

    void* unk08;
    void* unk10;
    SmallBlockPool pools[64];   // 18
    void* Lock_CriticalSection_OwningThread;
    void* Lock_CriticalSection_LockSemaphore;
    void* Lock_CriticalSection_SpinCount;
    uint32_t reservedSize;      // 1230
    uint32_t unk1234;
    uint32_t committedEnd;      // 1238
    uint32_t unk123C;
    void* pBlockPageCommitMin;
    uint32_t committedStart;    // 1248
};

// src: RTTI (slot 2 of BSSmallBlockAllocator's vtable) and a reasoned name. Reports the allocator's memory use: the
// committed and reserved sizes, the bookkeeping overhead and the bytes held in free and used blocks of every size class.
void GetMemoryStats(BSSmallBlockAllocator* allocator, MemoryStats* apStats)
{
    memset(apStats, 0, sizeof(*apStats));
    uint32_t committed = allocator->committedEnd - allocator->committedStart;
    apStats->name = "Small Object Allocator";
    apStats->reserved = allocator->reservedSize;
    apStats->committed = committed;
    apStats->overhead = (committed >> 13) * 32 + 0x1268;
    uint32_t blockSize = 8;
    for (uint32_t i = 0; i < 64; ++i) {
        apStats->freeBytes += allocator->pools[i].freeBlocks * blockSize;
        apStats->usedBytes += allocator->pools[i].usedBlocks * blockSize;
        blockSize += 8;
    }
}
}   // namespace ns_BSSmallBlockAllocator_GetMemoryStats

// @f4 0x141b1c240  bscore/BSSmallBlockAllocator.cpp:1083
// src: PC_PDB_2019 0x141b1c240
class BSSmallBlockAllocator {
public:
    unsigned __int64 Size(const void* apBlock) const;
    char pad00[0x1238];
    const char* pAllocBase;
};
unsigned __int64 BSSmallBlockAllocator::Size(const void* apBlock) const
{
    const char* base = pAllocBase;
    unsigned __int64 diff = (unsigned __int64)apBlock - (unsigned __int64)base;
    const char* region = (const char*)((diff & 0xffffffffffe00000ull) + (unsigned __int64)base);
    unsigned __int64 delta = (unsigned __int64)apBlock - (unsigned __int64)region;
    unsigned __int64 offset = ((unsigned __int64)(((__int64)delta) >> 13)) << 5;
    return *(const unsigned short*)(region + offset + 0x1FE01C);
}

// @f4 0x141b1c280  bscore/BSSmallBlockAllocator.cpp:613
namespace ns_BSSmallBlockAllocator_GetPoolStats {
// Allocation figures one memory pool reports.
class MemoryPoolStats
{
public:
    const char* pDesc;                 // 0x00
    unsigned int iOverhead;            // 0x08
    unsigned int iBlockSize;           // 0x0C
    unsigned int iReservedMem;         // 0x10
    unsigned int iReservedPages;       // 0x14
    unsigned int iCommittedMem;        // 0x18
    unsigned int iCommittedPages;      // 0x1C
    unsigned int iHighCommittedPages;  // 0x20
    unsigned int iFreeBlocks;          // 0x24
    unsigned int iUsedBlocks;          // 0x28
};

// Holds a critical section for its lifetime.
class BSCriticalSectionLocker
{
public:
    explicit BSCriticalSectionLocker(CRITICAL_SECTION* apSection) : pSection(apSection)
    {
        EnterCriticalSection(pSection);
    }
    ~BSCriticalSectionLocker()
    {
        if (pSection)
            LeaveCriticalSection(pSection);
    }

    CRITICAL_SECTION* pSection;
};

class BSSmallBlockAllocator : public IMemoryStore
{
public:
    enum
    {
        kPoolCount = 64,
        kPageShift = 13
    };

    struct Pool
    {
        unsigned char unk00[0x10];
        unsigned int uiFreeBlocks;  // 0x10
        unsigned int uiUsedBlocks;  // 0x14
        unsigned int uiMemory;      // 0x18
        unsigned int unk1C;         // 0x1C
        CRITICAL_SECTION Lock;      // 0x20
    };

    bool GetPoolStats(MemoryPoolStats* apStats, unsigned int auiPoolIndex) const;

    Pool PoolA[kPoolCount];  // 0x08
};

// The pool description string (cdescRoot in the original source; not in the shared map).
extern const char cdescRoot[];

// src: PC_PDB_2019 0x141b1c280
bool BSSmallBlockAllocator::GetPoolStats(MemoryPoolStats* apStats, unsigned int auiPoolIndex) const
{
    if (auiPoolIndex < kPoolCount)
    {
        const Pool& rPool = PoolA[auiPoolIndex];
        BSCriticalSectionLocker locker(const_cast<CRITICAL_SECTION*>(&rPool.Lock));
    memset(apStats, 0, sizeof(MemoryPoolStats));
    apStats->pDesc = cdescRoot;
    apStats->iOverhead = (rPool.uiMemory >> kPageShift) * 32 + sizeof(Pool);
    apStats->iBlockSize = auiPoolIndex * 8;
    apStats->iReservedMem = rPool.uiMemory;
    apStats->iReservedPages = rPool.uiMemory >> 16;
    apStats->iCommittedMem = rPool.uiMemory;
    apStats->iCommittedPages = rPool.uiMemory >> 16;
    apStats->iFreeBlocks = rPool.uiFreeBlocks;
    apStats->iUsedBlocks = rPool.uiUsedBlocks;
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_GetPoolStats

// @f4 0x141b1c370  bscore/BSSmallBlockAllocator.cpp:691
// Returns the fixed value 0x40; what the value means is not known yet.
int BSSmallBlockAllocator_QTotalPools()
{
    return 0x40;
}

// @f4 0x141b1c380  bscore/BSSmallBlockAllocator.cpp:686
namespace ns_BSSmallBlockAllocator_QBlockInStore {
struct BSSmallBlockAllocator
{
    uint8_t unk00[0x1238];
    uint64_t pAllocBase;
    uint8_t unk1230[8];
    uint64_t pBlockPageCommit;
};

extern "C" bool BSSmallBlockAllocator_QBlockInStore(const BSSmallBlockAllocator* self, uint64_t apBlock)
{
    if (apBlock >= self->pAllocBase && apBlock < self->pBlockPageCommit)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_QBlockInStore

// @f4 0x141b1c3f0  bscore/BSSmallBlockAllocator.cpp:1034
namespace ns_BSSmallBlockAllocator_AllocateAlignImpl {
class BSSmallBlockAllocator;
void BSSmallBlockAllocator_BaseAllocate(void*, void*, void*, unsigned char);

void BSSmallBlockAllocator_AllocateAlignImpl(BSSmallBlockAllocator* apArg1, void* auiSize, void* auiAlignment)
{
    BSSmallBlockAllocator_BaseAllocate(apArg1, auiSize, auiAlignment, 1);
}
}   // namespace ns_BSSmallBlockAllocator_AllocateAlignImpl

// @f4 0x141b1c400  bscore/BSSmallBlockAllocator.cpp:1041
void BSSmallBlockAllocator_BaseAllocate(void*, void*, void*, int);

void BSSmallBlockAllocator_TryAllocateImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BSSmallBlockAllocator_BaseAllocate(apArg1, apArg2, apArg3, 0);
}

// @f4 0x141b1c410  bscore/BSSmallBlockAllocator.cpp:1047
namespace ns_BSSmallBlockAllocator_DeallocateAlignImpl {
// Win32 critical section (declared by hand: the build has no Windows SDK headers).
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// src: PC_PDB_2019 0x141b1c410
// BSSmallBlockAllocator::DeallocateAlignImpl(arpFreeBlock) (BSCore/BSSmallBlockAllocator.cpp): returns a block to the
// pool of its block page. When that empties the page, the page leaves the pool and goes back to the allocator.

// src: PC_PDB_2019 (BSCriticalSection, reduced)
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    CRITICAL_SECTION kCriticalSection;   // 00
};

namespace BSSmallBlockAllocatorUtil
{
    // src: PC_PDB_2019 (BSSmallBlockAllocatorUtil::BlockPage, reduced; field names reasoned)
    struct BlockPage
    {
        BlockPage* pPrev;                 // 00
        BlockPage* pNext;                 // 08
        void* pFreeList;                  // 10
        unsigned short usFreeBlocks;      // 18
        unsigned short usTotalBlocks;     // 1a
        unsigned short usBlockSize;       // 1c
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocatorUtil::Pool, field names reasoned)
    struct Pool
    {
        bool DeallocateToPage(BlockPage* apPage, void* apBlock);

        BlockPage* pPageList;             // 00
        BlockPage* pCurrentPage;          // 08
        unsigned int uiTotalBlocks;       // 10
        unsigned int uiUsedBlocks;        // 14
        int iCommittedBytes;              // 18
    };
}

// src: PC_PDB_2019 (BSSmallBlockAllocator)
class BSSmallBlockAllocator : public IMemoryStore
{
public:
    enum
    {
        kMegaBlockPageSize = 0x200000,
        kBlockPageShift = 13,
        kBlockPageSize = 1 << kBlockPageShift
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocator::MegaBlockPage, reduced: the block page table at its end)
    struct MegaBlockPage
    {
        char acBlocks[0xff00 << 5];
        BSSmallBlockAllocatorUtil::BlockPage BlockPageA[256];
    };

    // src: PC_PDB_2019 (BSSmallBlockAllocator::Pool)
    struct Pool : public BSSmallBlockAllocatorUtil::Pool
    {
        BSCriticalSection Lock;           // 20
    };

private:
    virtual void DeallocateAlignImpl(void*& arpFreeBlock) throw();

    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage* apPage, MegaBlockPage* apMegaBlockPage, bool abAllowDecommit);
    void PopUnusedBlockPages();

    Pool PoolA[64];                       // 0008
    BSCriticalSection Lock;               // 1208
    unsigned int AddressSpaceSize;        // 1230
    char* pAllocBase;                     // 1238
    char* pBlockPageCommitMin;            // 1240
    char* pBlockPageCommit;               // 1248
    MegaBlockPage* pMegaBlockPageList;    // 1250
    MegaBlockPage* pMegaBlockCurrAlloc;   // 1258
    unsigned int TotalFreeBlockPages;     // 1260
    bool bAllowDecommits;                 // 1264
};

void BSSmallBlockAllocator::DeallocateAlignImpl(void*& arpFreeBlock) throw()
{
    char* pBlock = static_cast<char*>(arpFreeBlock);
    MegaBlockPage* pMegaBlockPage = reinterpret_cast<MegaBlockPage*>(
        pAllocBase + ((pBlock - pAllocBase) & ~static_cast<__int64>(kMegaBlockPageSize - 1)));
    BSSmallBlockAllocatorUtil::BlockPage* pPage =
        &pMegaBlockPage->BlockPageA[(pBlock - reinterpret_cast<char*>(pMegaBlockPage)) >> kBlockPageShift];
    Pool& rPool = PoolA[(pPage->usBlockSize >> 3) - 1];

    bool bPageEmpty;
    {
        BSAutoLock<BSCriticalSection> kLocker(rPool.Lock);
        bPageEmpty = rPool.DeallocateToPage(pPage, pBlock);
        if (bPageEmpty)
        {
            BSSmallBlockAllocatorUtil::BlockPage* pNext = pPage->pNext;
            if (pNext == pPage)
            {
                rPool.pPageList = 0;
            }
            else
            {
                if (pPage == rPool.pPageList)
                    rPool.pPageList = pNext;
                pNext->pPrev = pPage->pPrev;
                pPage->pPrev->pNext = pNext;
            }
            if (pPage == rPool.pCurrentPage)
                rPool.pCurrentPage = 0;
            unsigned int uiBlocks = pPage->usTotalBlocks;
            rPool.uiTotalBlocks -= uiBlocks;
            rPool.uiUsedBlocks += uiBlocks - pPage->usFreeBlocks;
            rPool.iCommittedBytes -= kBlockPageSize;
            pPage->pNext = 0;
            pPage->pPrev = 0;
        }
    }

    if (bPageEmpty)
    {
        BSAutoLock<BSCriticalSection> kLocker(Lock);
        FreeBlockPage(pPage, pMegaBlockPage, bAllowDecommits);
        PopUnusedBlockPages();
    }
    arpFreeBlock = 0;
}
}   // namespace ns_BSSmallBlockAllocator_DeallocateAlignImpl

// @f4 0x141b1c570  bscore/BSSmallBlockAllocator.cpp:1077
namespace ns_BSSmallBlockAllocator_ContainsBlockImpl {
struct BSSmallBlockAllocator
{
    uint8_t unk00[0x1238];
    uint64_t pAllocBase;
    uint8_t unk1230[8];
    uint64_t pBlockPageCommit;
};

extern "C" bool BSSmallBlockAllocator_ContainsBlockImpl(const BSSmallBlockAllocator* self, uint64_t apBlock)
{
    if (apBlock >= self->pAllocBase && apBlock < self->pBlockPageCommit)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocator_ContainsBlockImpl

// @f4 0x141b1c590  bscore/BSSmallBlockAllocator.cpp:1016
namespace ns_BSSmallBlockAllocator_BaseAllocate {
struct BSSmallBlockAllocatorUtil {
	struct Pool {
		void* pFreeList;
		void* pPageList;
		void* pCurrentPage;
		unsigned int uiBlockSize;
		CRITICAL_SECTION Lock;
	};
};

struct BSAutoCriticalSection {
	CRITICAL_SECTION* pLock;
	explicit BSAutoCriticalSection(CRITICAL_SECTION* akLock) : pLock(akLock) { EnterCriticalSection(pLock); }
	~BSAutoCriticalSection()
	{
		if (pLock)
			LeaveCriticalSection(pLock);
	}
};

class BSSmallBlockAllocator {
private:
	void* BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages);
	void* AllocateFromPool(BSSmallBlockAllocatorUtil::Pool& akPool, bool abAddPages) throw();

	void* pMemoryStoreVtable;
	BSSmallBlockAllocatorUtil::Pool PoolA[64];
};

// src: PC_PDB_2019 0x141b1c590
void* BSSmallBlockAllocator::BaseAllocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAddPages)
{
	const unsigned __int64 kMinBlock = 8;
	unsigned __int64 requested = auiAlignment;
	unsigned __int64 alignment = requested > kMinBlock ? requested : kMinBlock;
	unsigned __int64 size = (auiSize - 1 + alignment) & -(__int64)alignment;
	size = size <= kMinBlock ? kMinBlock : size;
	void* result = 0;
	if (size <= 0x200) {
		BSSmallBlockAllocatorUtil::Pool& pool = PoolA[(size >> 3) - 1];
		BSAutoCriticalSection guard(&pool.Lock);
		result = AllocateFromPool(pool, abAddPages);
	}
	return result;
}
}   // namespace ns_BSSmallBlockAllocator_BaseAllocate

// @f4 0x141b1c710  bscore/BSSmallBlockAllocator.cpp:1090
namespace ns_BSSmallBlockAllocator_RegisterUserPool {
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

extern void BSSmallBlockAllocatorUtil_Pool_AddPage(void* pool, void* page, void* freeBlock);  // BSSmallBlockAllocatorUtil::Pool::AddPage
extern void* BSSmallBlockAllocator_AllocBlockPage(void* self, char** ppBuffer, bool commit);  // BSSmallBlockAllocator::AllocBlockPage

// BSSmallBlockAllocatorUtil::Pool  (src: PDB 1.10.155)
struct Pool {
    unsigned char m_pad0[0x10];
    uint32_t TotalFreeBlocks;  // src: PDB 1.10.155
};

// BSSmallBlockAllocatorUtil::UserPoolBase  (src: PDB 1.10.155)
struct UserPoolBase {
    unsigned char m_pad0[8];
    Pool MyPool;  // src: PDB 1.10.155
};

class _RTL_CRITICAL_SECTION_DEBUG;
struct BSCriticalSection {
    _RTL_CRITICAL_SECTION_DEBUG* CriticalSection;
};

// Holds the critical section pointer across the allocation loop.
struct CriticalSectionGuard {
    BSCriticalSection* section;
    explicit CriticalSectionGuard(BSCriticalSection* p) : section(p) { EnterCriticalSection(&p->CriticalSection); }
};

// BSSmallBlockAllocator  (src: PDB 1.10.155)
struct BSSmallBlockAllocator {
    unsigned char m_pad0[0x1208];
    BSCriticalSection Lock;  // src: PDB 1.10.155

    // Ensures the pool can hold aInitialReserve free blocks.  src: PDB 1.10.155
    void RegisterUserPool(UserPoolBase* apPool, uint32_t aInitialReserve);
};

void BSSmallBlockAllocator::RegisterUserPool(UserPoolBase* apPool, uint32_t aInitialReserve)
{
    CriticalSectionGuard guard(&Lock);

    char* pbuffer = nullptr;
    while (apPool->MyPool.TotalFreeBlocks < aInitialReserve)
    {
        void* page = BSSmallBlockAllocator_AllocBlockPage(this, &pbuffer, true);
        if (page == nullptr)
            break;
        BSSmallBlockAllocatorUtil_Pool_AddPage(&apPool->MyPool, page, pbuffer);
    }

    if (guard.section != nullptr)
        LeaveCriticalSection(&guard.section->CriticalSection);
}
}   // namespace ns_BSSmallBlockAllocator_RegisterUserPool

// @f4 0x141b1c7b0  bscore/BSSmallBlockAllocator.cpp:1111
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_BSSmallBlockAllocator_DeallocateToUserPool {
#define WIN32_LEAN_AND_MEAN

// src: PC_PDB_2019 0x141b1c7b0

struct BSCriticalSection {
    void Lock() throw() {
        EnterCriticalSection(&cs);
    }
    void Unlock() throw() {
        LeaveCriticalSection(&cs);
    }

    CRITICAL_SECTION cs;
};


class BSSmallBlockAllocator;

namespace BSSmallBlockAllocatorUtil {

struct BlockPage {
    BlockPage* pNext;
    BlockPage* pPrev;
    uint64_t pad10;
    uint16_t usAllocated;
    uint16_t usTotal;
    uint32_t pad1c;
};

struct Pool {
    bool DeallocateToPage(BlockPage* apPage, void* apBlock) throw();

    BlockPage* pHead;
    BlockPage* pCurr;
    uint32_t uiAllocated;
    uint32_t uiFree;
    uint32_t uiTotalBytes;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase() throw();

    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

}

class BSSmallBlockAllocator : public IMemoryStore {
public:
    struct MegaBlockPage {
        uint8_t PageData[255 * 8192];
        BSSmallBlockAllocatorUtil::BlockPage BlockPages[256];
    };

    uint8_t PoolA[4608];
    BSCriticalSection Lock;
    unsigned int AddressSpaceSize;
    char* pAllocBase;
    char* pBlockPageCommitMin;
    char* pBlockPageCommit;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pMegaBlockCurrAlloc;
    unsigned int TotalFreeBlockPages;
    bool bAllowDecommits;

private:
    void DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase& arPool, void* apBlock);
    void FreeBlockPage(BSSmallBlockAllocatorUtil::BlockPage* apPage, MegaBlockPage* apMegaPage, bool abAllowDecommit) throw();
    void PopUnusedBlockPages() throw();
};

void BSSmallBlockAllocator::DeallocateToUserPool(BSSmallBlockAllocatorUtil::UserPoolBase& arPool, void* apBlock) {
    ptrdiff_t offset = static_cast<char*>(apBlock) - pAllocBase;
    MegaBlockPage* pMegaPage = reinterpret_cast<MegaBlockPage*>(pAllocBase + (offset & ~0x1FFFFFULL));
    ptrdiff_t pageIdx = (static_cast<char*>(apBlock) - reinterpret_cast<char*>(pMegaPage)) >> 13;
    BSSmallBlockAllocatorUtil::BlockPage* pPage = &pMegaPage->BlockPages[pageIdx];

    if (arPool.MyPool.DeallocateToPage(pPage, apBlock)) {
        BSSmallBlockAllocatorUtil::Pool* pPool = &arPool.MyPool;
        uint32_t total = pPool->uiFree + pPool->uiAllocated;
        if (total > pPage->usTotal && (total - pPage->usTotal) >= arPool.InitialReserve) {
            BSSmallBlockAllocatorUtil::BlockPage* pPrev = pPage->pPrev;
            if (pPrev == pPage) {
                arPool.MyPool.pHead = 0;
            } else {
                if (pPage == arPool.MyPool.pHead) {
                    arPool.MyPool.pHead = pPrev;
                }
                pPrev->pNext = pPage->pNext;
                pPage->pNext->pPrev = pPrev;
            }
            if (pPage == arPool.MyPool.pCurr) {
                arPool.MyPool.pCurr = 0;
            }

            uint16_t pageTotal = pPage->usTotal;
            arPool.MyPool.uiAllocated -= pageTotal;
            uint16_t pageAllocated = pPage->usAllocated;
            arPool.MyPool.uiTotalBytes -= 0x2000;
            arPool.MyPool.uiFree += pageTotal - pageAllocated;
            pPage->pPrev = 0;
            pPage->pNext = 0;

            BSAutoLock<BSCriticalSection> lock(Lock);
            FreeBlockPage(pPage, pMegaPage, arPool.BatchModeEnableCount <= 0);
            PopUnusedBlockPages();
        }
    }
}
}   // namespace ns_BSSmallBlockAllocator_DeallocateToUserPool
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x141b1c8e0  bscore/BSSmallBlockAllocator.cpp:425
namespace ns_BSSmallBlockAllocator_Pool_ctor {
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);

struct Pool {
    void* pPageList;            // 00
    void* pCurrAlloc;            // 08
    void* c;            // 10
    void* d;            // 18
    char section[0x28]; // 20
};

// src: Windows import (InitializeCriticalSection); clears the four pointers and creates the lock; returns the object. Name unknown.
Pool* BSSmallBlockAllocator_Pool_ctor(Pool* object)
{
    object->pPageList = 0;
    object->pCurrAlloc = 0;
    object->c = 0;
    object->d = 0;
    InitializeCriticalSection(object->section);
    return object;
}
}   // namespace ns_BSSmallBlockAllocator_Pool_ctor

// @f4 0x141b1c940  bscore/BSSmallBlockAllocator.cpp:759
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);

const unsigned long kDecommit = 0x4000;

struct HeapChunk
{
    unsigned char storage[0x1fffe0];
    HeapChunk* previous;
    HeapChunk* next;
    uint64_t freePageMap;
    uint16_t freePages;
};

struct ChunkHeap
{
    unsigned char heapState[0x1240];
    HeapChunk* firstChunk;
    HeapChunk* committedEnd;
    HeapChunk* freeList;
    HeapChunk* cachedChunk;
    uint32_t freePages;
    bool allowDecommit;

    void BSSmallBlockAllocator_PopUnusedBlockPages();
};

void ChunkHeap::BSSmallBlockAllocator_PopUnusedBlockPages()
{
    const uint16_t pagesPerChunk = 255;
    HeapChunk* end = committedEnd;
    if (end > firstChunk)
    {
        HeapChunk* chunk = end - 1;
        do
        {
            if (chunk->freePages != pagesPerChunk)
                break;
            HeapChunk* next = chunk->next;
            if (chunk == cachedChunk)
                cachedChunk = 0;
            if (next == chunk)
            {
                freeList = 0;
            }
            else
            {
                if (chunk == freeList)
                    freeList = next;
                next->previous = chunk->previous;
                chunk->previous->next = next;
            }
            freePages -= pagesPerChunk;
            end = chunk--;
        } while (end > firstChunk);

        if (allowDecommit)
        {
            size_t bytes = reinterpret_cast<unsigned char*>(committedEnd)
                         - reinterpret_cast<unsigned char*>(end);
            if (bytes >= sizeof(HeapChunk))
            {
                VirtualFree(end, bytes, kDecommit);
                committedEnd = end;
            }
        }
    }
}

// @f4 0x141b1ca30  bscore/BSSmallBlockAllocator.cpp:815
namespace ns_BSSmallBlockAllocator_AllocBlockPage {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned __int64, unsigned long, unsigned long);

struct BlockPage {
    char reserved[8];
    BlockPage* pRight;
    char state[14];
    unsigned short signature;
};
struct MegaBlockPage {
    char blocks[255][8192];
    BlockPage entries[255];
    MegaBlockPage* pLeft;
    MegaBlockPage* pRight;
    BlockPage* pFreeBlockPages;
    unsigned short FreeBlockPages;
    unsigned short NextBlockPageAlloc;
    unsigned char bDecommitted;
};
struct BSSmallBlockAllocator {
    char data[0x1230];
    unsigned int AddressSpaceSize;
    char* pAllocBase;
    void* pBlockPageCommitMin;
    MegaBlockPage* pBlockPageCommit;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pMegaBlockCurrAlloc;
    unsigned int TotalFreeBlockPages;
    BlockPage* AllocBlockPage(void** block, bool grow);
};

BlockPage*BSSmallBlockAllocator::AllocBlockPage(void** arpOutBuffer, bool abAddPages) {
    BlockPage* entry = 0;
    MegaBlockPage* page = 0;
    if (TotalFreeBlockPages) {
        page = pMegaBlockCurrAlloc;
        if (!page) {
            MegaBlockPage* first = pMegaBlockPageList;
            page = first;
            for (MegaBlockPage* p = first->pRight; p != first && p->FreeBlockPages; p = p->pRight) {
                if (p->FreeBlockPages < page->FreeBlockPages || (p->FreeBlockPages == page->FreeBlockPages && p < page))
                    page = p;
            }
        }
    } else if (abAddPages) {
        MegaBlockPage* end = pBlockPageCommit + 1;
        if (reinterpret_cast<char*>(end) <= pAllocBase + AddressSpaceSize &&
            VirtualAlloc(pBlockPageCommit, sizeof(MegaBlockPage), 0x1000, 4)) {
            page = pBlockPageCommit;
            pBlockPageCommit = end;
            if (pMegaBlockPageList) {
                page->pRight = pMegaBlockPageList;
                page->pLeft = pMegaBlockPageList->pLeft;
                pMegaBlockPageList->pLeft->pRight = page;
                pMegaBlockPageList->pLeft = page;
            } else {
                page->pLeft = page;
                page->pRight = page;
            }
            pMegaBlockPageList = page;
            page->pFreeBlockPages = 0;
            page->FreeBlockPages = 255;
            page->NextBlockPageAlloc = 0;
            page->bDecommitted = 0;
            TotalFreeBlockPages += 255;
        }
    }
    if (page) {
        entry = page->pFreeBlockPages;
        if (entry) {
            page->pFreeBlockPages = entry->pRight;
            *arpOutBuffer = page->blocks[entry - page->entries];
        } else {
            entry = &page->entries[page->NextBlockPageAlloc];
            *arpOutBuffer = page->blocks[page->NextBlockPageAlloc];
            ++page->NextBlockPageAlloc;
            entry->signature = 0xfeed;
        }
        if (--page->FreeBlockPages) {
            pMegaBlockCurrAlloc = page;
        } else if (pMegaBlockPageList) {
            MegaBlockPage* next = page->pRight;
            if (next == page) {
                pMegaBlockCurrAlloc = 0;
            } else {
                if (page == pMegaBlockCurrAlloc)
                    pMegaBlockCurrAlloc = 0;
                if (page == pMegaBlockPageList)
                    pMegaBlockPageList = next;
                next->pLeft = page->pLeft;
                page->pLeft->pRight = next;
                page->pRight = pMegaBlockPageList;
                page->pLeft = pMegaBlockPageList->pLeft;
                pMegaBlockPageList->pLeft->pRight = page;
                pMegaBlockPageList->pLeft = page;
            }
        } else {
            page->pRight = page;
            page->pLeft = page;
            pMegaBlockPageList = page;
        }
        --TotalFreeBlockPages;
    }
    return entry;
}
}   // namespace ns_BSSmallBlockAllocator_AllocBlockPage

// @f4 0x141b1cd20  bscore/BSSmallBlockAllocator.cpp:700
namespace ns_BSSmallBlockAllocator_FreeBlockPage_MegaBlockPage {
uint64_t BSSmallBlockAllocator_FreeBlockPage_MegaBlockPage(uint64_t self, uint64_t apPage, uint64_t apOwner)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apOwner + 0x1ffff0);
    *reinterpret_cast<uint64_t*>(apPage + 0x8) = value1;
    *reinterpret_cast<uint16_t*>(apOwner + 0x1ffff8) = (*reinterpret_cast<const uint16_t*>(apOwner + 0x1ffff8) + 1);
    *reinterpret_cast<uint64_t*>(apOwner + 0x1ffff0) = apPage;
    *reinterpret_cast<uint16_t*>(apPage + 0x1e) = static_cast<uint16_t>(0xfeed);
    const uint16_t value6 = *reinterpret_cast<const uint16_t*>(apOwner + 0x1ffff8);
    if (!(value6 != 1)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apOwner + 0x1fffe8);
        if (!(value7 == apOwner)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x1250);
            if (!(apOwner == value8)) {
                const uint64_t value9 = *reinterpret_cast<const uint64_t*>(apOwner + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value7 + 0x1fffe0) = value9;
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(apOwner + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value11 + 0x1fffe8) = value7;
                const uint64_t value13 = *reinterpret_cast<const uint64_t*>(self + 0x1250);
                *reinterpret_cast<uint64_t*>(apOwner + 0x1fffe8) = value13;
                const uint64_t value15 = *reinterpret_cast<const uint64_t*>(self + 0x1250);
                const uint64_t value16 = *reinterpret_cast<const uint64_t*>(value15 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(apOwner + 0x1fffe0) = value16;
                const uint64_t value18 = *reinterpret_cast<const uint64_t*>(self + 0x1250);
                const uint64_t value19 = *reinterpret_cast<const uint64_t*>(value18 + 0x1fffe0);
                *reinterpret_cast<uint64_t*>(value19 + 0x1fffe8) = apOwner;
                const uint64_t value21 = *reinterpret_cast<const uint64_t*>(self + 0x1250);
                *reinterpret_cast<uint64_t*>(value21 + 0x1fffe0) = apOwner;
                *reinterpret_cast<uint64_t*>(self + 0x1250) = apOwner;
                *reinterpret_cast<uint32_t*>(self + 0x1260) = (*reinterpret_cast<const uint32_t*>(self + 0x1260) + 1);
                const uint64_t value25 = *reinterpret_cast<const uint64_t*>(self + 0x1258);
                if (!(value25 != 0)) {
                    *reinterpret_cast<uint64_t*>(self + 0x1258) = apOwner;
                    return value21;
                }
                return value21;
            }
            *reinterpret_cast<uint32_t*>(self + 0x1260) = (*reinterpret_cast<const uint32_t*>(self + 0x1260) + 1);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x1258);
            if (!(value10 != 0)) {
                *reinterpret_cast<uint64_t*>(self + 0x1258) = apOwner;
                return static_cast<uint64_t>(0xfeed);
            }
            return static_cast<uint64_t>(0xfeed);
        }
        *reinterpret_cast<uint32_t*>(self + 0x1260) = (*reinterpret_cast<const uint32_t*>(self + 0x1260) + 1);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x1258);
        if (!(value9 != 0)) {
            *reinterpret_cast<uint64_t*>(self + 0x1258) = apOwner;
            return static_cast<uint64_t>(0xfeed);
        }
        return static_cast<uint64_t>(0xfeed);
    }
    *reinterpret_cast<uint32_t*>(self + 0x1260) = (*reinterpret_cast<const uint32_t*>(self + 0x1260) + 1);
    return static_cast<uint64_t>(0xfeed);
}
}   // namespace ns_BSSmallBlockAllocator_FreeBlockPage_MegaBlockPage

// @f4 0x141b1ce00  bscore/BSSmallBlockAllocator.cpp:753
namespace ns_BSSmallBlockAllocator_FreeBlockPage {
struct BSSmallBlockAllocator;

struct BSSmallBlockAllocator
{
	char pad00[0x1238];
	unsigned __int64 pAllocBase;
    void FreeBlockPage(unsigned __int64 auiArg1, bool auiArg2);
};

void BSSmallBlockAllocator_FreeBlockPage_MegaBlockPage(BSSmallBlockAllocator*, unsigned __int64, unsigned __int64, unsigned int);

void BSSmallBlockAllocator::FreeBlockPage(unsigned __int64 apPage, bool abDecommit)
{
	BSSmallBlockAllocator_FreeBlockPage_MegaBlockPage(this, apPage, ((apPage - pAllocBase) & 0xffffffffffe00000) + pAllocBase, (unsigned char)abDecommit);
}
}   // namespace ns_BSSmallBlockAllocator_FreeBlockPage

// @f4 0x141b1ce30  bscore/BSSmallBlockAllocator.cpp:461
void* BSSmallBlockAllocator_lambda_52ba5854_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x141b1ce40  bscore/BSSmallBlockAllocator.cpp:455
// src: PC_PDB_2019 0x141b1ce40 (declaration types; members are read and written at byte offsets)

void BSSmallBlockAllocator_lambda_52ba5854_operator_call(uint8_t* self, uint8_t* apPage)
{
    *(uint64_t*)(apPage + 0x1ffff0) = (uint64_t)0;
    *(uint16_t*)(apPage + 0x1ffff8) = (uint16_t)0xff; *(uint16_t*)((uint8_t*)(apPage + 0x1ffff8) + 2) = (uint16_t)0x0;
    *(uint8_t*)(apPage + 0x1ffffc) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x1260) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x1260) + 0xff);
}

// @f4 0x141b1ce70
namespace ns_BSSmallBlockAllocator_Pool_dtor {
struct Pool;

struct Pool
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void BSSmallBlockAllocator_Pool_dtor(Pool* apArg1)
{
    DeleteCriticalSection(&apArg1->m20);
}
}   // namespace ns_BSSmallBlockAllocator_Pool_dtor

// @f4 0x141b1ce80
namespace ns_BSSmallBlockAllocator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSSmallBlockAllocator;

void BSSmallBlockAllocator_dtor(BSSmallBlockAllocator* object);  // BSSmallBlockAllocator's destructor

// src: RTTI (slot 0 of BSSmallBlockAllocator's vtable, .?AVBSSmallBlockAllocator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSmallBlockAllocator* object, unsigned int flags)
{
    BSSmallBlockAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSmallBlockAllocator_scalar_deleting_dtor

// @f4 0x141b1cee0
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVUserPoolBase@BSSmallBlockAllocatorUtil@@)
namespace BSSmallBlockAllocatorUtil {
    class UserPoolBase {
    public:
        virtual ~UserPoolBase() {}
    };
}

// src: RTTI (slot 0 of BSSmallBlockAllocatorUtil::UserPoolBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSmallBlockAllocatorUtil::UserPoolBase* object, unsigned int flags)
{
    object->BSSmallBlockAllocatorUtil::UserPoolBase::~UserPoolBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_scalar_deleting_dtor

// @f4 0x141b1c120  bscore/BSSmallBlockAllocator.cpp:495
namespace ns_BSSmallBlockAllocator_dtor {
extern "C" void* BSSmallBlockAllocator_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" void IMemoryStore_dtor(void* self);

struct BSSmallBlockAllocator {
    void* vtable;
    uint8_t unk08[0x1200];
    uint8_t critSection[0x20];
    uint8_t unk1228[0x10];
    void* pAllocBase;
};

extern "C" void BSSmallBlockAllocator_dtor(BSSmallBlockAllocator* self)
{
    self->vtable = &BSSmallBlockAllocator_vftable;
    void* block = self->pAllocBase;
    if (block != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    }
    reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(&self->critSection);
    int32_t i = 0x3f;
    uint8_t* p = &self->unk1228[0];
    do {
        p -= 0x48;
        reinterpret_cast<void(__stdcall*)(void*)>(imp_DeleteCriticalSection)(p);
        --i;
    } while (i >= 0);
    IMemoryStore_dtor(self);
}
}   // namespace ns_BSSmallBlockAllocator_dtor
