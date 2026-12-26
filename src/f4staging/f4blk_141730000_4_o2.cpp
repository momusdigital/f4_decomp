// src/f4staging/f4blk_141730000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141734020
namespace f4m_141734020 {
struct PoolBlock_141734020 {
    uint8_t unk0000[0x90];
};

struct PoolChunk_141734020 {
    uint8_t unk0000[0x1200];
    PoolChunk_141734020* next;
};

struct Pool_141734020 {
    uint8_t unk00[0x10];
    PoolChunk_141734020** tailSlot;
    PoolChunk_141734020* currentChunk;
    PoolChunk_141734020* freeChunk;
    PoolChunk_141734020* nextBlock;
    PoolChunk_141734020* lastChunk;
    uint32_t unk38;
};

void* FUN_141b138a0(Pool_141734020* pool, uint32_t size);

PoolBlock_141734020* FUN_141734020(Pool_141734020* pool)
{
    PoolChunk_141734020* chunk = pool->currentChunk;
    if (chunk != 0 && pool->nextBlock != (PoolChunk_141734020*)((uint8_t*)chunk + 0x1200))
    {
    }
    else
    {
        PoolChunk_141734020* freeChunk = pool->freeChunk;
        if (freeChunk != 0)
        {
            pool->freeChunk = freeChunk->next;
            chunk = freeChunk;
        }
        else
        {
            chunk = (PoolChunk_141734020*)FUN_141b138a0(pool, 0x1208);
        }

        if (chunk != 0)
        {
            PoolChunk_141734020** link = &chunk->next;
            *link = 0;
            *pool->tailSlot = chunk;
            pool->tailSlot = link;
        }

        pool->currentChunk = chunk;
        pool->nextBlock = chunk;
        if (pool->lastChunk == 0)
            pool->lastChunk = chunk;
    }

    PoolBlock_141734020* block = (PoolBlock_141734020*)pool->nextBlock;
    ++pool->unk38;
    pool->nextBlock = (PoolChunk_141734020*)((uint8_t*)block + 0x90);
    return block;
}
}   // namespace f4m_141734020

// @f4 0x1417340b0
namespace f4m_1417340b0 {
// src: PC_PDB_2019 0x1417340b0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_1417340b0(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_1417340b0

// @f4 0x141734140
namespace f4m_141734140 {
// src: PC_PDB_2019 0x141734140

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_141734140(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xb00;
    const uint32_t elem = 0x58;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734140

// @f4 0x1417341d0
namespace f4m_1417341d0 {
namespace BShkbUtils
{
    struct SavedManualSelectorGeneratorData
    {
        char data[0x10];
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const throw();

    void* pHeap;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417341d0
template <class T, class Allocator, int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417341d0

// @f4 0x141734260
namespace f4m_141734260 {
// src: PC_PDB_2019 0x141734260

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_141734260(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x400;
    const uint32_t elem = 0x20;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734260

// @f4 0x1417342f0
namespace f4m_1417342f0 {
// src: PC_PDB_2019 0x1417342f0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_1417342f0(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x500;
    const uint32_t elem = 0x28;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_1417342f0

// @f4 0x141734380
namespace f4m_141734380 {
// src: PC_PDB_2019 0x141734380

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_141734380(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xe00;
    const uint32_t elem = 0x70;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141734380

// @f4 0x141734410
namespace f4m_141734410 {
struct ArenaItem {
    BSFixedString first;
    bool second;
};

struct ArenaPage {
    ArenaItem items[32];
    ArenaPage* next;
};

struct BSTObjectArenaScrapAlloc {
    uint8_t allocData[0x10];
};

extern void* FUN_141b138a0(const BSTObjectArenaScrapAlloc* alloc, uint32_t size);

struct ObjectArena : BSTObjectArenaScrapAlloc {
    ArenaPage** tailNext;
    ArenaPage* currentPage;
    ArenaPage* freePages;
    ArenaItem* nextItem;
    ArenaPage* headPage;
    uint32_t count;

    void* FUN_141734410();
};

void* ObjectArena::FUN_141734410()
{
    if (!currentPage || nextItem == currentPage->items + 32) {
        ArenaPage* page = freePages;
        if (page) {
            freePages = page->next;
        } else {
            page = static_cast<ArenaPage*>(FUN_141b138a0(this, sizeof(ArenaPage)));
        }
        if (page) {
            page->next = 0;
            *tailNext = page;
            tailNext = &page->next;
        }
        currentPage = page;
        nextItem = page->items;
        if (!headPage) {
            headPage = page;
        }
    }
    ArenaItem* result = nextItem;
    ++count;
    nextItem = result + 1;
    return result;
}
}   // namespace f4m_141734410

// @f4 0x1417344a0
namespace f4m_1417344a0 {
namespace BShkbUtils
{
    struct SavedActiveTransitionInfo
    {
        char data[0x48];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417344a0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417344a0

// @f4 0x141734530
namespace f4m_141734530 {
namespace BShkbUtils
{
    struct SavedIntervalTransitionInfo
    {
        char data[0x18];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int auiSize) const;
    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141734530
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141734530

// @f4 0x1417345c0
namespace f4m_1417345c0 {
class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int aSize) const;

    void* pHeap;
};

namespace BShkbUtils
{
struct SavedLayerData
{
    char data[16];
};
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417345c0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_1417345c0

// @f4 0x1417346a0
namespace f4m_1417346a0 {
class hkMemoryAllocator;
class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        int16_t m_fromStateIndex;   // 0
        int16_t m_transitionIndex;  // 2
        int16_t m_stateMachineId;   // 4
    };

    struct ActiveTransitionInfo {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect* m_transitionEffect;                            // 00
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;      // 08
        TransitionInfoReference m_transitionInfoReference;                  // 10
        TransitionInfoReference m_transitionInfoReferenceForTE;             // 16
        int m_fromStateId;                                                  // 1C
        int m_toStateId;                                                    // 20
        bool m_isReturnToPreviousState;                                     // 24
    };
};

template <class T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x1417346a0
template <>
hkbStateMachine::ActiveTransitionInfo& hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    new (m_data + m_size) hkbStateMachine::ActiveTransitionInfo();
    return m_data[m_size++];
}
}   // namespace f4m_1417346a0

// @f4 0x141734780
namespace f4m_141734780 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl, Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x141734780 (hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear), 0x14189a230
// (ActiveTransitionInfo's destructor)
// src: PDB 1.10.155 (the size of ActiveTransitionInfo)
class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        uint8_t unknown000[0x28];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
}   // namespace f4m_141734780

// @f4 0x1417347e0
namespace f4m_1417347e0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

struct hkBool
{
    char m_bool;
};

class hkbStateMachine
{
public:
    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect*      m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference   m_transitionInfoReference;
        TransitionInfoReference   m_transitionInfoReferenceForTE;
        int                       m_fromStateId;
        int                       m_toStateId;
        hkBool                    m_isReturnToPreviousState;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417347e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbStateMachine::ActiveTransitionInfo& hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1417347e0

// @f4 0x1417348c0
namespace f4m_1417348c0 {
extern uint64_t FUN_14189bb90(void);

uint64_t FUN_1417348c0(int64_t argument1)
{
  int value1;

  value1 = (int)FUN_14189bb90();
  return *(uint64_t *)(*(int64_t *)(argument1 + 0xd0) + (int64_t)value1 * 8);
}
}   // namespace f4m_1417348c0

// @f4 0x141734920
namespace f4m_141734920 {
// src: PC_PDB_2019 0x141734920

class hkbContext;

class hkbStateMachine
{
public:
    struct ProspectiveTransitionInfo;

    void publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, int something);

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, bool a, bool b);
};

void hkbStateMachine::publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info,
                                            int something)
{
    beginTransition(context, info, false, false);
}
}   // namespace f4m_141734920

// @f4 0x141734970
namespace f4m_141734970 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    Object2* __restrict m_animationControl;
    uint8_t pad_d8[0x68];
    unsigned int m_localTime;
    uint8_t pad144[0xc];
    uint8_t m_atEnd;
    uint8_t m_ignoreStartTime;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

extern "C" void FUN_1418ad2b0(void*, float, void*, void*, void*, void*, void*);

void FUN_141734970(Object* apArg1)
{
    uint8_t btemp;
    int32_t iloops;
    float ftemp;
    if (0 != apArg1->m_animationControl)
    {
        apArg1->m_animationControl->m10 = apArg1->m_localTime;
        apArg1->m_atEnd = 0;
        apArg1->m_ignoreStartTime = 1;
        ftemp = 0.0f;
        iloops = 0;
        btemp = 0;
        FUN_1418ad2b0(apArg1, 0.0f, &ftemp, &ftemp, &ftemp, &iloops, &btemp);
        apArg1->m_atEnd = btemp;
    }
}
}   // namespace f4m_141734970

// @f4 0x141734a60
namespace f4m_141734a60 {
void FUN_1414ff350(void*, const char*, int, int, __int64, int, __int64, int, __int64, int, __int64, __int64, int, int);

void* FUN_141734a60(void* apArg1)
{
    FUN_1414ff350(apArg1, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return apArg1;
}
}   // namespace f4m_141734a60

// @f4 0x141734ac0
namespace f4m_141734ac0 {
extern unsigned char DAT_145b068b0[];

void* FUN_141734ac0()
{
    return DAT_145b068b0;
}
}   // namespace f4m_141734ac0

// @f4 0x141734ad0
namespace f4m_141734ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142dc2a08[];

Object* FUN_141734ad0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dc2a08;
    return apArg1;
}
}   // namespace f4m_141734ad0

// @f4 0x141734af0
namespace f4m_141734af0 {
// A predicate with no reason to refuse.
// src: PC_PDB_2019 0x141734af0
extern "C" bool FUN_141734af0()
{
    return false;
}
}   // namespace f4m_141734af0

// @f4 0x141734b00
namespace f4m_141734b00 {
// src: PC_PDB_2019 (hkbRagdollInterface), 16 bytes
class hkbRagdollInterface {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual hkbRagdollInterface* clone() const;
};

// A serialized interface has no live ragdoll to copy.
// src: PC_PDB_2019 0x141734b00
hkbRagdollInterface* hkbnpSerializedRagdollInterface::clone() const
{
    return NULL;
}
}   // namespace f4m_141734b00

// @f4 0x141734b10
namespace f4m_141734b10 {
// src: PC_PDB_2019 0x141734b10
extern "C" void FUN_141734b10()
{
}
}   // namespace f4m_141734b10

// @f4 0x141734b20
namespace f4m_141734b20 {
int FUN_141734b20()
{
    return 0;
}
}   // namespace f4m_141734b20

// @f4 0x141734b30
namespace f4m_141734b30 {
// Returns a null result for this interface slot.
int FUN_141734b30()
{
    return 0;
}
}   // namespace f4m_141734b30

// @f4 0x141734b40
namespace f4m_141734b40 {
// src: PC_PDB_2019 0x141734b40
class hkbBaseObject {
public:
    virtual void FUN_141734b40();
};

void hkbBaseObject::FUN_141734b40() {}
}   // namespace f4m_141734b40

// @f4 0x141734c70
namespace f4m_141734c70 {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void setPoseWorldSpace(hkQsTransformf const* pose);
};

// src: PC_PDB_2019 0x141734c70
void hkbnpSerializedRagdollInterface::setPoseWorldSpace(hkQsTransformf const* pose)
{
}
}   // namespace f4m_141734c70

// @f4 0x141734c80
namespace f4m_141734c80 {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void getPoseWorldSpace(hkQsTransformf* pose) const;
};

// src: PC_PDB_2019 0x141734c80
void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf* pose) const
{
}
}   // namespace f4m_141734c80

// @f4 0x141734c90
namespace f4m_141734c90 {
class hkbnpSerializedRagdollInterface
{
public:
    virtual void removeFromWorld() const;
};

// src: PC_PDB_2019 0x141734c90
void hkbnpSerializedRagdollInterface::removeFromWorld() const
{
}
}   // namespace f4m_141734c90

// @f4 0x141734ca0
namespace f4m_141734ca0 {
class hkbPhysicsInterface;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void addToWorld(hkbPhysicsInterface* physics) const;
};

// src: PC_PDB_2019 0x141734ca0
void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface* physics) const
{
}
}   // namespace f4m_141734ca0

// @f4 0x141734cb0
namespace f4m_141734cb0 {
class hkBaseObject
{
public:
    virtual void __vtable_slot_15__();
};

// src: PC_PDB_2019 0x141734cb0
void hkBaseObject::__vtable_slot_15__()
{
}
}   // namespace f4m_141734cb0

// @f4 0x141734cc0
namespace f4m_141734cc0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface {
public:
    // src: PC_PDB_2019 0x141734cc0
    virtual void setRigidBodyDisabled(hkReferencedObject* object, bool disabled);
    void* pRagdollData;
};

void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject*, bool)
{
}
}   // namespace f4m_141734cc0

// @f4 0x141734cd0
namespace f4m_141734cd0 {
// src: PC_PDB_2019 0x141734cd0
extern "C" bool FUN_141734cd0()
{
    return false;
}
}   // namespace f4m_141734cd0

// @f4 0x141734ce0
namespace f4m_141734ce0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141734ce0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141734ce0

// @f4 0x141734cf0
namespace f4m_141734cf0 {
// src: PC_PDB_2019 0x141734cf0
extern "C" void FUN_141734cf0()
{
}
}   // namespace f4m_141734cf0

// @f4 0x141734d00
namespace f4m_141734d00 {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual bool isAnyRigidBodyDisabled() const;
};

// A serialized interface has no live rigid bodies.
// src: PC_PDB_2019 0x141734d00
bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const
{
    return false;
}
}   // namespace f4m_141734d00

// @f4 0x141734d10
namespace f4m_141734d10 {
// A predicate that has no reason to answer true.
// src: PC_PDB_2019 0x141734d10
extern "C" bool FUN_141734d10()
{
    return false;
}
}   // namespace f4m_141734d10

// @f4 0x141734d20
namespace f4m_141734d20 {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual int getDisabledRigidBodySize() const;
};

// A serialized interface has no live rigid bodies, so none are disabled.
// src: PC_PDB_2019 0x141734d20
int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const
{
    return 0;
}
}   // namespace f4m_141734d20

// @f4 0x141734d30
namespace f4m_141734d30 {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* FUN_1414ff350(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734d30
// src: STRING hkbnpRagdollSkeletonRemapDataClass (class reflection constructor)
void* FUN_141734d30(void* self)
{
    FUN_1414ff350(self, "hkbnpRagdollSkeletonRemapDataClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace f4m_141734d30

// @f4 0x141734ee0
namespace f4m_141734ee0 {
extern unsigned char DAT_145b06860[];

void* FUN_141734ee0()
{
    return DAT_145b06860;
}
}   // namespace f4m_141734ee0

// @f4 0x141734ef0
namespace f4m_141734ef0 {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* FUN_1414ff350(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734ef0
// src: STRING hkbnpRagdollScaledSkeletonClass (class reflection constructor)
void* FUN_141734ef0(void* self)
{
    FUN_1414ff350(self, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace f4m_141734ef0

// @f4 0x141734f50
namespace f4m_141734f50 {
// src: PC_PDB_2019 0x141734f50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkbnpRagdollScaledSkeleton : public hkReferencedObject
{
public:
    hkbnpRagdollScaledSkeleton(float);

    float fScale;   // 10
};

hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton(float afScale)
    : fScale(afScale)
{
}
}   // namespace f4m_141734f50

// @f4 0x141734f70
namespace f4m_141734f70 {
extern unsigned char DAT_145b06810[];

void* FUN_141734f70()
{
    return DAT_145b06810;
}
}   // namespace f4m_141734f70

// @f4 0x141734f80
namespace f4m_141734f80 {
extern uint8_t DAT_145b068b0;

struct QueryObject_141734f80
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

QueryObject_141734f80* FUN_141734f80(QueryObject_141734f80* object)
{
    if (object != 0)
    {
        if (object->unk10() == &DAT_145b068b0)
            return 0;
    }
    return object;
}
}   // namespace f4m_141734f80

// @f4 0x141734fd0
namespace f4m_141734fd0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void FUN_141b107a0(unsigned int* aResult, unsigned int aData, unsigned int aSeed);

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
extern "C" char FUN_1417351e0(void* aTable, void* aEntries, unsigned int aHash,
                              const short* aOldBone, const short* aNewBone,
                              const void* aFunctor);

// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
extern "C" void FUN_141735ba0(void* aTable);

struct ScatterTable  // src: PDB 1.10.155
{
    char reserved[0x20];
    void* pEntries;
};

struct RagdollSkeletonRemapData  // src: PDB 1.10.155
{
    char reserved[0x18];
    ScatterTable table;
};

struct NoOpPreviousValueFunctor  // src: PDB 1.10.155
{
};

// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()  // src: PC_PDB_2019 0x141734fd0
int FUN_141734fd0(RagdollSkeletonRemapData** aOwner, unsigned short aNewBoneIdx, short a3)
{
    ScatterTable* table = (ScatterTable*)((char*)*aOwner + 0x18);
    unsigned int crc;
    FUN_141b107a0(&crc, aNewBoneIdx, 0);
    unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!FUN_1417351e0(table, table->pEntries, hash,
                          (const short*)&aNewBoneIdx, (const short*)&a3, &functor))
        FUN_141735ba0(table);
    return 1;
}
}   // namespace f4m_141734fd0
