// src/f4staging/f4blk_140810000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSFixedString.h"

// @f4 0x140819010
namespace f4m_140819010 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSourceBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140819010

// @f4 0x140819040
namespace f4m_140819040 {
// An eight-byte interned string: only the text pointer is stored here. // src: PDB 1.10.155
struct FixedString
{
    const char* text;
};

// One synchronized-animation character record. // src: PDB 1.10.155
struct CharacterData
{
    char reserved0[0x100];           // +0x000
    FixedString name;                // +0x100
    char reserved1[8];               // +0x108
    BSTArrayHeapAllocator allocator; // +0x110
    BSTArrayBase base;               // +0x120
    char reserved2[4];               // +0x124
    FixedString sceneName;           // +0x128
    char reserved3[0x20];            // +0x130
};

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> // src: PDB 1.10.155
struct CharacterArray
{
    CharacterData* pBuffer;        // +0x00
    unsigned __int64 reserved;     // +0x08
    unsigned int iSize;            // +0x10
};

extern "C" {
void FUN_141b10fc0(void* base);          // BSTArrayBase::~BSTArrayBase
void FUN_141b111f0(void* allocator);     // BSTArrayHeapAllocator::Deallocate
void FUN_141b11250(void* allocator);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_141b11720(void* array);         // BSTAlignedHeapArrayAllocatorBase::Deallocate
void FUN_141b41e60(void* str);           // FixedString::~FixedString
}

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear // src: PDB 1.10.155
void FUN_140819040(CharacterArray* this_, bool abFreeMemory)
{
    CharacterData* element = this_->pBuffer;
    if (element != nullptr)
    {
        unsigned int count = this_->iSize;
        if (count != 0)
        {
            unsigned __int64 remaining = count;
            CharacterData* cursor = element;
        loop_top:
            FUN_141b41e60(&cursor->sceneName);
            if (cursor->allocator.data != nullptr)
            {
                FUN_141b111f0(&cursor->allocator);
                cursor->base.size = 0;
            }
            FUN_141b10fc0(&cursor->base);
            FUN_141b11250(&cursor->allocator);
            FUN_141b41e60(&cursor->name);
            ++cursor;
            if (--remaining)
                goto loop_top;
        }
        if (abFreeMemory)
            FUN_141b11720(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_140819040

// @f4 0x1408190f0
namespace f4m_1408190f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_1408190f0(SmallArray8* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1408190f0

// @f4 0x140819130
namespace f4m_140819130 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140819130(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140819130

// @f4 0x1408191f0
namespace f4m_1408191f0 {
// Pool block deallocator and the string destructor, by placeholder address.
extern "C" {
void FUN_141b14580(void* alloc, void* page);
void FUN_141b41e60(void* str);
}

struct FixedStr_1408191f0 {
    void* str;

    ~FixedStr_1408191f0() { FUN_141b41e60(this); }
};

struct Item_1408191f0 {
    uint8_t pad00[0x58];
    FixedStr_1408191f0 str;
};

// One queue page: a full run of items, chained at +0xC00.
struct Page_1408191f0 {
    Item_1408191f0 items[32];
    Page_1408191f0* next;
};

// Chunked FIFO queue over pool-allocated pages.
struct ChunkQueue_1408191f0 {
    void* alloc;
    Page_1408191f0* head;
    Page_1408191f0** tailNext;
    Page_1408191f0* tail;
    Page_1408191f0* freeList;
    Item_1408191f0* headPtr;
    Item_1408191f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1408191f0* cur, Page_1408191f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b14580(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destructs every queued item, then unlinks every remaining page and, when
// freePages is set, returns the whole free list to the pool.
// src: reasoned name
void ChunkQueue_1408191f0::Clear(bool freePages)
{
    while (count != 0) {
        curItem->str.~FixedStr_1408191f0();
        Page_1408191f0* cur = head;
        ++curItem;
        if (curItem >= cur->items + 32) {
            Page_1408191f0* next = cur->next;
            if (cur == tail) {
                headPtr = NULL;
                curItem = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                curItem = next->items;
            }
            if (freePages) {
                FUN_141b14580(alloc, cur);
            } else {
                cur->next = freeList;
                freeList = head;
            }
            head = next;
        }
        --count;
    }

    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }

    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;

    if (freePages) {
        while (freeList != NULL) {
            Page_1408191f0* next = freeList->next;
            FUN_141b14580(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1408191f0

// @f4 0x140819340
namespace f4m_140819340 {
// src: reasoned name. Empties a block-chunked queue of 0x60-byte entries (two BSFixedStrings each): destroys the
// queued entries front to back, pops every block, resets the bookkeeping and, when asked, also frees the spare
// blocks kept for reuse.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* data;
};

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct QueuedEntry
{
    BSFixedString name;          // 00
    char unk08[0x58 - 0x08];
    BSFixedString extra;         // 58
};

struct QueueBlock
{
    ~QueueBlock() {}

    QueuedEntry* End() { return (QueuedEntry*)(storage + sizeof(storage)); }

    char storage[32 * sizeof(QueuedEntry)];   // 000: raw room for 32 entries, constructed in place
    QueueBlock* next;                         // c00

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, true);
    }
};

struct BlockQueue
{
    void Clear(bool freeSpareBlocks);

    QueueBlock* frontBlock;      // 00
    BlockQueue* self;            // 08
    void* unk10;                 // 10
    QueueBlock* spareBlocks;     // 18
    void* unk20;                 // 20
    QueuedEntry* front;          // 28
    uint32_t count;              // 30
};

void FUN_14081b180(BlockQueue* queue, bool freeBlock);

void BlockQueue::Clear(bool freeSpareBlocks)
{
    while (count) {
        front->~QueuedEntry();
        ++front;
        if (front >= frontBlock->End())
            FUN_14081b180(this, freeSpareBlocks);
        --count;
    }
    while (frontBlock)
        FUN_14081b180(this, freeSpareBlocks);
    self = this;
    unk10 = 0;
    unk20 = 0;
    front = 0;
    if (freeSpareBlocks) {
        while (spareBlocks) {
            QueueBlock* block = spareBlocks;
            QueueBlock* next = spareBlocks->next;
            delete block;
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_140819340

// @f4 0x140819590
namespace f4m_140819590 {
// src: PC_PDB_2019
class ScrapHeap {
public:
    void Deallocate(void* block);
};

void FUN_141b41e60(BSFixedString* string);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: reasoned name for the array members destroyed with CharacterData.
struct CharacterAnimationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

// src: PC_PDB_2019
struct __declspec(align(16)) CharacterData {
    std::aligned_storage<0x100, 16>::type animationData;
    BSFixedString characterName;
    std::aligned_storage<8, 8>::type characterState;
    CharacterAnimationArray animations;
    BSFixedString eventName;
    std::aligned_storage<0x18, 8>::type playbackData;

    ~CharacterData()
    {
        FUN_141b41e60(&eventName);
        animations.Destroy();
        FUN_141b41e60(&characterName);
    }
};

// src: PC_PDB_2019
template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pHeap;

    void Deallocate(void* page) { pHeap->Deallocate(page); }
};

// src: PC_PDB_2019
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
    void Clear(bool abFreeMemory);

private:
    struct Page {
        T objects[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void RemoveHeadPage(bool abFreeMemory, Page* page, Page*& nextLink)
    {
        Page* next = nextLink;
        if (page == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(page);
        } else {
            nextLink = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
};

// src: PC_PDB_2019 0x140819590
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (Size) {
        reinterpret_cast<CharacterData*>(pCurrHeadPos)->~CharacterData();
        Page* page = pHead;
        Page*& nextLink = page->pNext;
        pCurrHeadPos += sizeof(CharacterData);
        if (pCurrHeadPos >= reinterpret_cast<char*>(&nextLink)) {
            RemoveHeadPage(abFreeMemory, page, nextLink);
        }
        --Size;
    }

    while (pHead) {
        Page* page = pHead;
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail) {
            Page* next = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = next;
        }
    }
}
}   // namespace f4m_140819590

// @f4 0x140819740
namespace f4m_140819740 {
// One page of the arena: 32 tuples of 96 bytes, then the link that chains pages together.  // src: CommonLibF4
struct SceneEventPage {
	char buffer[0xC00];        // 32 * sizeof(BSTTuple<SubgraphIdentifier, SceneEventData>)
	SceneEventPage* pNext;     // src: PDB 1.10.155
};

// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>,
//                BSTObjectArenaScrapAlignAlloc<16>, 32>  // src: PDB 1.10.155
struct SceneEventTupleArena {
	void ClearFront(bool abFreeMemory);  // src: PDB 1.10.155

	char pad_00[0x08];         // BSTObjectArenaScrapAlignAlloc<16>: scrap heap pointer  // src: CommonLibF4
	SceneEventPage* pHead;     // 08 // src: PDB 1.10.155
	char pad_10[0x20];         // next-link tail, page tail, free list, end-of-lifetime pointer
	char* pCurrHeadPos;        // 30 // src: PDB 1.10.155
	int Size;                  // 38 // src: PDB 1.10.155
};

// BSTObjectArena<...>::RemoveHeadPage  // src: PDB 1.10.155
void FUN_14081b100(SceneEventTupleArena* pArena, bool abFreeMemory);

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
void FUN_141b41e60(char* pString);

// Frees the front element of the arena: runs the tuple's BSFixedString destructor, steps over the
// 96-byte tuple and returns the page once its last element is consumed.
void SceneEventTupleArena::ClearFront(bool abFreeMemory)
{
	FUN_141b41e60(pCurrHeadPos + 88);
	SceneEventPage* pHead = this->pHead;
	this->pCurrHeadPos += 96;
	if (this->pCurrHeadPos >= (char*)&pHead->pNext)
		FUN_14081b100(this, abFreeMemory);
	--Size;
}
}   // namespace f4m_140819740

// @f4 0x140819790
namespace f4m_140819790 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41e60(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x60-byte entry of the stack: two names at +0x58 and +0x0.
struct NamedStackEntry60 {
    PooledStringHandle name00;  // 00
    char unk08[0x50];
    PooledStringHandle name58;  // 58
};

// src: reasoned name. A stack of entries kept in 0xc00-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack60 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry60* top;  // 28
    uint32_t count;  // 30
};

void FUN_14081b180(NamedEntryStack60* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void FUN_140819790(NamedEntryStack60* stack, bool flag)
{
    NamedStackEntry60* entry = stack->top;
    FUN_141b41e60(&entry->name58);
    FUN_141b41e60(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry60*>(reinterpret_cast<char*>(stack->top) + 0x60);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc00) {
        FUN_14081b180(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140819790

// @f4 0x1408197f0
namespace f4m_1408197f0 {
struct StringHandle;
void FUN_141b41e60(StringHandle** string); // releases a string handle

// One queued entry, 0x60 bytes.
struct QueueEntry
{
    StringHandle* first;  // 0x00
    uint64_t      unk08[10];
    StringHandle* second; // 0x58
};

// A block of 32 entries.
struct QueueBlock
{
    QueueEntry entries[32];
};

struct BlockQueue
{
    void FUN_1408197f0(bool release);

    uint64_t    unk00;
    QueueBlock* frontBlock; // 0x08
    uint64_t    unk10[4];
    QueueEntry* front;      // 0x30
    uint32_t    count;      // 0x38
};

void FUN_14081b230(BlockQueue* queue, bool release); // moves on to the next block

// Destroys the front entry and removes it from the queue.
void BlockQueue::FUN_1408197f0(bool release)
{
    QueueEntry* entry = front;
    FUN_141b41e60(&entry->second);
    FUN_141b41e60(&entry->first);
    ++front;
    if (front >= frontBlock->entries + 32)
        FUN_14081b230(this, release);
    --count;
}
}   // namespace f4m_1408197f0

// @f4 0x140819850
namespace f4m_140819850 {
extern "C" void FUN_140817a80(void* self);
extern "C" void FUN_14081b2b0(void* self, uint8_t flag);

struct FUN_140819850_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void FUN_140819850(FUN_140819850_Struct* self, uint8_t flag)
{
    FUN_140817a80((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x2a00;
    self->unk30 += 0x150;
    if (self->unk30 >= limit) {
        FUN_14081b2b0(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140819850

// @f4 0x140819900
namespace f4m_140819900 {
void FUN_141b41d70(void* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. A name and two values.
struct NamedPair {
    void* name;    // 00
    void* second;  // 08
    void* first;   // 10
};

// src: reasoned name (a constructor in place, written out). Builds the entry, if there is memory for it.
void FUN_140819900(NamedPair* entry, void* first, const char* name, void* second)
{
    if (entry) {
        FUN_141b41d70(&entry->name, name);
        entry->first = first;
        entry->second = second;
    }
}
}   // namespace f4m_140819900

// @f4 0x140819940
namespace f4m_140819940 {
// src: PC_PDB_2019 (class key; an empty aligned heap allocator)
template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

// src: PC_PDB_2019 (class key)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class key, 0x58 bytes; its members are not read here)
namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        uint64_t uiData[11];
    };
}

// src: PC_PDB_2019 (class key; a paged arena with a (current, page) iterator)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    // Moves a position that has run off the end of its page to the start of the next page.
    static const T* Normalize(const T* apCurrent, const Page* apPage)
    {
        if (apPage && apCurrent >= apPage->aItems + N) {
            apPage = apPage->pNext;   // Q14: the page argument is advanced in place
            if (apPage)
                apCurrent = apPage->aItems;
        }
        return apCurrent;
    }

    const_iterator end() const
    {
        return const_iterator(Normalize(reinterpret_cast<const T*>(pCurrAddPos), pCurr), 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;          // +00
    Page** ppTail;        // +08
    Page* pCurr;          // +10
    Page* pAvail;         // +18
    char* pCurrAddPos;    // +20
    char* pCurrHeadPos;   // +28
    unsigned int Size;    // +30
};

// src: PC_PDB_2019 (layout; the lookup map at +0x38 is not used here)
class SyncData
{
public:
    bool ContainsEvent(const BSFixedString& arEventName) const;

    BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataM;   // 00
    uint64_t EventToSceneDataLookup[6];     // 38
    unsigned int EventToSceneCRC;           // 68
};

// src: PC_PDB_2019 0x140819940
bool SyncData::ContainsEvent(const BSFixedString& arEventName) const
{
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> Arena;
    bool bFound = false;
    Arena::const_iterator kIter = EventToSceneDataM.begin();
    while (kIter != EventToSceneDataM.end() && !bFound)
    {
        bFound = (*kIter).first.pData == arEventName.pData;
        ++kIter;
    }
    return bFound;
}
}   // namespace f4m_140819940

// @f4 0x140819a10
namespace f4m_140819a10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, void*);

void FUN_140819a10(void*, void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
}
}   // namespace f4m_140819a10

// @f4 0x140819a60
namespace f4m_140819a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140819a60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819a60

// @f4 0x140819aa0
namespace f4m_140819aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140819aa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819aa0

// @f4 0x140819ae0
namespace f4m_140819ae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140819ae0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140819ae0

// @f4 0x140819c20
namespace f4m_140819c20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140819c20
{
    NiRefObject** data;  // 00
};

void FUN_140819c20(RefObjectPtrArray_140819c20* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140819c20

// @f4 0x140819d60
namespace f4m_140819d60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140819d60(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140819d60(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140819d60

// @f4 0x140819dc0
namespace f4m_140819dc0 {
// One bucket entry of the scatter table: an 8-byte key, its value and the chain link.
struct ScatterEntry {
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Hash table with chained buckets ending at a sentinel.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;

    ScatterEntry* FUN_140819dc0(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Finds the entry for the key in the bucket chain the hash selects.
ScatterEntry* ScatterTable::FUN_140819dc0(ScatterEntry* entries, uint32_t hash, const uint64_t& key)
{
    ScatterEntry* found = 0;
    if (entries) {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140819dc0

// @f4 0x140819e20
namespace f4m_140819e20 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140819e20(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140819e20(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140819e20

// @f4 0x140819e80
namespace f4m_140819e80 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the CRC32 of a four-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU32 {
    uint32_t key;            // 00
    uint32_t pad04;          // 04
    void* value;             // 08
    ScatterEntryU32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with four-byte keys and pointer values).
struct ScatterTableU32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool FUN_140819e80(ScatterTableU32* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    ScatterEntryU32* found = 0;
    if (table->entries) {
        ScatterEntryU32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_140819e80

// @f4 0x140819f10
namespace f4m_140819f10 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140819f10(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140819f10

// @f4 0x140819fb0
namespace f4m_140819fb0 {
extern "C" void FUN_141b10830(uint32_t* out, uint64_t key, uint32_t seed);
extern "C" void FUN_140817bd0(void* out, void* value);

// A node of the chained hash table.  src: reasoned name
struct Node
{
    uint64_t m_uKey;    // 0x00
    void* m_pValue;     // 0x08
    Node* m_pNext;      // 0x10
};

// The chained hash table.  src: reasoned name
struct Map
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uCount;    // 0x04
    uint8_t m_auGap08[8];
    Node* m_pEnd;         // 0x10
    uint8_t m_auGap18[8];
    Node* m_pBuckets;     // 0x20
};

// src: reasoned name — finds the key and copies its value to the output.
bool FUN_140819fb0(Map* self, uint64_t* keyPtr, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);

    Node* node = NULL;
    Node* bucket = self->m_pBuckets ? &self->m_pBuckets[hash & (self->m_uCount - 1)] : NULL;
    if (bucket && bucket->m_pNext)
    {
        uint64_t key = *keyPtr;
        do
        {
            if (bucket->m_uKey == key)
            {
                node = bucket;
                break;
            }
            bucket = bucket->m_pNext;
            if (!bucket)
                break;
        } while (bucket != self->m_pEnd);
    }

    bool found = node != NULL;
    if (found)
        FUN_140817bd0(out, node->m_pValue);
    return found;
}
}   // namespace f4m_140819fb0
