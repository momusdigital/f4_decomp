// src/f4staging/f4blk_140800000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408060a0
namespace f4m_1408060a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1400301a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1408060a0(void* object, uint32_t flags)
{
    FUN_1400301a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408060a0

// @f4 0x140806100
namespace f4m_140806100 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject140806100 {
    char unk000[0x8];
    char part008[8];  // 8
    char part010[8];  // 10
};

void FUN_141b41e60(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x10, the member at +0x8,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140806100(DeletedObject140806100* object, unsigned int flags)
{
    FUN_141b41e60(object->part010);
    FUN_141b41e60(object->part008);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140806100

// @f4 0x140806200
namespace f4m_140806200 {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140806200(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace f4m_140806200

// @f4 0x140806240
namespace f4m_140806240 {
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

// A small array keeping up to 0x20 bytes inline (count after the inline space).
struct SmallArray20 : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140806240(SmallArray20* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140806240

// @f4 0x140806280
namespace f4m_140806280 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_140806280 : public ChunkedQueue200 {
public:
    QueuePosition FUN_140806280();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader_140806280::FUN_140806280()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace f4m_140806280

// @f4 0x1408062f0
namespace f4m_1408062f0 {
struct Page
{
    unsigned char data[0x600];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x600 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1408062f0() const;

    unsigned char unknown000[0x8];
    void* owner;
    unsigned char unknown010[0x8];
    Page* page;
    unsigned char unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1408062f0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1408062f0

// @f4 0x140806360
namespace f4m_140806360 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140806360 {
    uint8_t raw[0x8];
    ~_Elem_140806360() { FUN_141b41e60(this); }
};

struct _SmallArr_140806360 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x20];
    };
    uint32_t size;

    _Elem_140806360* Data() {
        return local ? (_Elem_140806360*)inlineBuf : (_Elem_140806360*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140806360* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140806360();
            ++p;
        }
    }

    void ClearElements_140806360(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140806360::ClearElements_140806360(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140806360* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140806360

// @f4 0x1408063e0
namespace f4m_1408063e0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Str_1408063e0 {
    void* ptr;

    ~Str_1408063e0() {
        FUN_141b41e60(this);
    }
};

struct Item_1408063e0 {
    uint64_t unk00;
    Str_1408063e0 s08;
    Str_1408063e0 s10;
    uint64_t unk18[3];
};

struct Page_1408063e0 {
    Item_1408063e0 items[32];
    Page_1408063e0* next;
};

struct ChunkQueue_1408063e0 {
    uint64_t unk00;
    Page_1408063e0* head;
    Page_1408063e0** tailNext;
    Page_1408063e0* tail;
    Page_1408063e0* freeList;
    Item_1408063e0* headPtr;
    Item_1408063e0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1408063e0* cur, Page_1408063e0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1408063e0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1408063e0();
        Page_1408063e0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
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
            Page_1408063e0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1408063e0

// @f4 0x140806540
namespace f4m_140806540 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41e60(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x30-byte entry of the stack: two names at +0x10 and +0x8.
struct NamedStackEntry30 {
    char unk00[0x8];
    PooledStringHandle name08;  // 08
    PooledStringHandle name10;  // 10
    char unk18[0x18];
};

// src: reasoned name. A stack of entries kept in 0x600-byte blocks: the block at +0x8, the top at +0x30 and
// the count at +0x38.
struct NamedEntryStack30 {
    char unk00[0x8];
    char* block;  // 08
    char unk10[0x20];
    NamedStackEntry30* top;  // 30
    uint32_t count;  // 38
};

void FUN_140807390(NamedEntryStack30* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void FUN_140806540(NamedEntryStack30* stack, bool flag)
{
    NamedStackEntry30* entry = stack->top;
    FUN_141b41e60(&entry->name10);
    FUN_141b41e60(&entry->name08);
    stack->top = reinterpret_cast<NamedStackEntry30*>(reinterpret_cast<char*>(stack->top) + 0x30);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x600) {
        FUN_140807390(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140806540

// @f4 0x1408065a0
namespace f4m_1408065a0 {
extern void FUN_140804670(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1408065a0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_140804670(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1408065a0

// @f4 0x140806670
namespace f4m_140806670 {
void FUN_141b138c0(void);

void FUN_140806670(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140806670

// @f4 0x140806710
namespace f4m_140806710 {
// Destroys the fixed string at `item`.
void FUN_141b41e60(BSFixedString* item);

// An array of fixed strings whose block lives either on the heap or,
// for small arrays, in storage embedded right after the size. The top bit of
// `capacity` is set while the block is the embedded one.
class BSFixedStringArray {
public:
    void DestroyRange(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

// FUN_140806710  // src: reasoned name
// Destroys `count` elements starting at element `first`.
void BSFixedStringArray::DestroyRange(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            FUN_141b41e60(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140806710

// @f4 0x1408069c0
namespace f4m_1408069c0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14160e050(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58630;   // the static object
extern LazyResult* DAT_1458d0770;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_1408069c0()
{
    if (!DAT_1458d0770) {
        DAT_1458d0770 = FUN_14160e050(&DAT_145a58630);
    }
}
}   // namespace f4m_1408069c0

// @f4 0x1408069f0
namespace f4m_1408069f0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_140030140(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58700;   // the static object
extern LazyResult* DAT_1458ced70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_1408069f0()
{
    if (!DAT_1458ced70) {
        DAT_1458ced70 = FUN_140030140(&DAT_145a58700);
    }
}
}   // namespace f4m_1408069f0

// @f4 0x140806a20
namespace f4m_140806a20 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14080ae50(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58760;   // the static object
extern LazyResult* DAT_145a58618;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806a20()
{
    if (!DAT_145a58618) {
        DAT_145a58618 = FUN_14080ae50(&DAT_145a58760);
    }
}
}   // namespace f4m_140806a20

// @f4 0x140806a50
namespace f4m_140806a50 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_140810500(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58770;   // the static object
extern LazyResult* DAT_1459d7608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806a50()
{
    if (!DAT_1459d7608) {
        DAT_1459d7608 = FUN_140810500(&DAT_145a58770);
    }
}
}   // namespace f4m_140806a50

// @f4 0x140806a80
namespace f4m_140806a80 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14081c4f0(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a587c0;   // the static object
extern LazyResult* DAT_145a58620;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806a80()
{
    if (!DAT_145a58620) {
        DAT_145a58620 = FUN_14081c4f0(&DAT_145a587c0);
    }
}
}   // namespace f4m_140806a80

// @f4 0x140806ab0
namespace f4m_140806ab0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_141710380(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586f0;   // the static object
extern LazyResult* DAT_145a58610;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806ab0()
{
    if (!DAT_145a58610) {
        DAT_145a58610 = FUN_141710380(&DAT_145a586f0);
    }
}
}   // namespace f4m_140806ab0

// @f4 0x140806ae0
namespace f4m_140806ae0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_1416fd500(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586e0;   // the static object
extern LazyResult* DAT_145a58608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806ae0()
{
    if (!DAT_145a58608) {
        DAT_145a58608 = FUN_1416fd500(&DAT_145a586e0);
    }
}
}   // namespace f4m_140806ae0

// @f4 0x140806b10
namespace f4m_140806b10 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14160e050(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58630;   // the static object
extern LazyResult* DAT_1458d0770;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806b10()
{
    if (!DAT_1458d0770) {
        DAT_1458d0770 = FUN_14160e050(&DAT_145a58630);
    }
}
}   // namespace f4m_140806b10

// @f4 0x140806b40
namespace f4m_140806b40 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_140030140(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58700;   // the static object
extern LazyResult* DAT_1458ced70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806b40()
{
    if (!DAT_1458ced70) {
        DAT_1458ced70 = FUN_140030140(&DAT_145a58700);
    }
}
}   // namespace f4m_140806b40

// @f4 0x140806b70
namespace f4m_140806b70 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14080ae50(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58760;   // the static object
extern LazyResult* DAT_145a58618;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806b70()
{
    if (!DAT_145a58618) {
        DAT_145a58618 = FUN_14080ae50(&DAT_145a58760);
    }
}
}   // namespace f4m_140806b70

// @f4 0x140806ba0
namespace f4m_140806ba0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_140810500(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a58770;   // the static object
extern LazyResult* DAT_1459d7608;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806ba0()
{
    if (!DAT_1459d7608) {
        DAT_1459d7608 = FUN_140810500(&DAT_145a58770);
    }
}
}   // namespace f4m_140806ba0

// @f4 0x140806bd0
namespace f4m_140806bd0 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_14081c4f0(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a587c0;   // the static object
extern LazyResult* DAT_145a58620;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806bd0()
{
    if (!DAT_145a58620) {
        DAT_145a58620 = FUN_14081c4f0(&DAT_145a587c0);
    }
}
}   // namespace f4m_140806bd0

// @f4 0x140806c00
namespace f4m_140806c00 {
struct LazyStatic;
struct LazyResult;

LazyResult* FUN_141710380(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic DAT_145a586f0;   // the static object
extern LazyResult* DAT_145a58610;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void FUN_140806c00()
{
    if (!DAT_145a58610) {
        DAT_145a58610 = FUN_141710380(&DAT_145a586f0);
    }
}
}   // namespace f4m_140806c00

// @f4 0x140806c30
namespace f4m_140806c30 {
struct BSiStateTaggingListenerSingleton;

extern BSiStateTaggingListenerSingleton* DAT_145a58608;
extern BSiStateTaggingListenerSingleton DAT_145a586e0;

BSiStateTaggingListenerSingleton* FUN_1416fd500(BSiStateTaggingListenerSingleton* storage);

void FUN_140806c30()
{
    if (!DAT_145a58608)
    {
        DAT_145a58608 = FUN_1416fd500(&DAT_145a586e0);
    }
}
}   // namespace f4m_140806c30

// @f4 0x140806c60
namespace f4m_140806c60 {
extern unsigned char DAT_145a58760[];
extern void* DAT_145a58618;
extern void* DAT_145b06798;

void* FUN_14080ae50(const void* source);

void FUN_140806c60()
{
    void* instance = DAT_145a58618;
    if (instance == 0)
    {
        instance = FUN_14080ae50(&DAT_145a58760);
        DAT_145a58618 = instance;
    }
    DAT_145b06798 = instance;
}
}   // namespace f4m_140806c60

// @f4 0x140806c90
namespace f4m_140806c90 {
extern void* DAT_145a58620;
extern void* DAT_145a587c0;
extern void* DAT_145b067a0;

void* FUN_14081c4f0(void* aManager);

void FUN_140806c90()
{
    if (DAT_145a58620 == 0)
    {
        DAT_145a58620 = FUN_14081c4f0(&DAT_145a587c0);
    }
    DAT_145b067a0 = DAT_145a58620;
}
}   // namespace f4m_140806c90

// @f4 0x140806cc0
namespace f4m_140806cc0 {
extern void* DAT_145a58610;
extern void* DAT_145a586f0;
extern void* DAT_145b06790;

void* FUN_141710380(void* aManager);

void FUN_140806cc0()
{
    if (DAT_145a58610 == 0)
    {
        DAT_145a58610 = FUN_141710380(&DAT_145a586f0);
    }
    DAT_145b06790 = DAT_145a58610;
}
}   // namespace f4m_140806cc0

// @f4 0x140806cf0
namespace f4m_140806cf0 {
extern void* DAT_145a58608;
extern void* DAT_145a586e0;
extern void* DAT_145b06788;

void* FUN_1416fd500(void* aManager);

void FUN_140806cf0()
{
    if (DAT_145a58608 == 0)
    {
        DAT_145a58608 = FUN_1416fd500(&DAT_145a586e0);
    }
    DAT_145b06788 = DAT_145a58608;
}
}   // namespace f4m_140806cf0

// @f4 0x140806d20
namespace f4m_140806d20 {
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

// A small array keeping up to 0x10 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts10 {
    BSTSmallArrayHeapAllocator<0x10> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x8
// bytes through the small-array allocator's functor.
void FUN_140806d20(SmallArrayParts10* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10>>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140806d20

// @f4 0x140806d80
namespace f4m_140806d80 {
// AnimationClipDataSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationClipDataSingleton {
public:
    virtual ~AnimationClipDataSingleton();
};

extern AnimationClipDataSingleton* g_1458d0770;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationClipDataSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSingleton::KillSDM()
{
    if (g_1458d0770) {
        g_1458d0770->~AnimationClipDataSingleton();
        g_1458d0770 = nullptr;
    }
}
}   // namespace f4m_140806d80

// @f4 0x140806db0
namespace f4m_140806db0 {
extern void* DAT_1458ced70;
void FUN_1400301a0(void*);

void FUN_140806db0()
{
    if (DAT_1458ced70 != 0)
    {
        FUN_1400301a0(DAT_1458ced70);
        DAT_1458ced70 = 0;
    }
}
}   // namespace f4m_140806db0

// @f4 0x140806de0
namespace f4m_140806de0 {
// BGSGamebryoSequenceGeneratorHolderSingleton: the singleton object (destroyed through its virtual destructor).
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();
};

extern BGSGamebryoSequenceGeneratorHolderSingleton* g_145a58618;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>
struct BGSGamebryoSequenceGeneratorHolderSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSingleton::KillSDM()
{
    if (g_145a58618) {
        g_145a58618->~BGSGamebryoSequenceGeneratorHolderSingleton();
        g_145a58618 = nullptr;
    }
}
}   // namespace f4m_140806de0

// @f4 0x140806e10
namespace f4m_140806e10 {
// BGSSynchronizedAnimationManager: the singleton object (destroyed through its virtual destructor).
class BGSSynchronizedAnimationManager {
public:
    virtual ~BGSSynchronizedAnimationManager();
};

extern BGSSynchronizedAnimationManager* g_1459d7608;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>
struct BGSSynchronizedAnimationManagerSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSingleton::KillSDM()
{
    if (g_1459d7608) {
        g_1459d7608->~BGSSynchronizedAnimationManager();
        g_1459d7608 = nullptr;
    }
}
}   // namespace f4m_140806e10

// @f4 0x140806e40
namespace f4m_140806e40 {
// BSLimbIKModifierUtility: the singleton object (destroyed through its virtual destructor).
class BSLimbIKModifierUtility {
public:
    virtual ~BSLimbIKModifierUtility();
};

extern BSLimbIKModifierUtility* g_145a58620;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>
struct BSLimbIKModifierUtilitySingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySingleton::KillSDM()
{
    if (g_145a58620) {
        g_145a58620->~BSLimbIKModifierUtility();
        g_145a58620 = nullptr;
    }
}
}   // namespace f4m_140806e40

// @f4 0x140806e70
namespace f4m_140806e70 {
// BSiStateTaggingListenerSingleton: the singleton object (destroyed through its virtual destructor).
class BSiStateTaggingListenerSingleton {
public:
    virtual ~BSiStateTaggingListenerSingleton();
};

extern BSiStateTaggingListenerSingleton* g_145a58608;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSiStateTaggingListenerSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSingleton::KillSDM()
{
    if (g_145a58608) {
        g_145a58608->~BSiStateTaggingListenerSingleton();
        g_145a58608 = nullptr;
    }
}
}   // namespace f4m_140806e70

// @f4 0x140806ea0
namespace f4m_140806ea0 {
// AnimationClipDataSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationClipDataSingleton {
public:
    virtual ~AnimationClipDataSingleton();
};

extern AnimationClipDataSingleton* g_1458d0770;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>
struct AnimationClipDataSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSDMBase::KillSDM()
{
    if (g_1458d0770) {
        g_1458d0770->~AnimationClipDataSingleton();
        g_1458d0770 = nullptr;
    }
}
}   // namespace f4m_140806ea0

// @f4 0x140806ed0
namespace f4m_140806ed0 {
extern void* DAT_1458ced70;
void FUN_1400301a0(void*);

void FUN_140806ed0()
{
    if (DAT_1458ced70 != 0)
    {
        FUN_1400301a0(DAT_1458ced70);
        DAT_1458ced70 = 0;
    }
}
}   // namespace f4m_140806ed0

// @f4 0x140806f00
namespace f4m_140806f00 {
// BGSGamebryoSequenceGeneratorHolderSingleton: the singleton object (destroyed through its virtual destructor).
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    virtual ~BGSGamebryoSequenceGeneratorHolderSingleton();
};

extern BGSGamebryoSequenceGeneratorHolderSingleton* g_145a58618;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>
struct BGSGamebryoSequenceGeneratorHolderSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSDMBase::KillSDM()
{
    if (g_145a58618) {
        g_145a58618->~BGSGamebryoSequenceGeneratorHolderSingleton();
        g_145a58618 = nullptr;
    }
}
}   // namespace f4m_140806f00

// @f4 0x140806f30
namespace f4m_140806f30 {
// BGSSynchronizedAnimationManager: the singleton object (destroyed through its virtual destructor).
class BGSSynchronizedAnimationManager {
public:
    virtual ~BGSSynchronizedAnimationManager();
};

extern BGSSynchronizedAnimationManager* g_1459d7608;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>
struct BGSSynchronizedAnimationManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSDMBase::KillSDM()
{
    if (g_1459d7608) {
        g_1459d7608->~BGSSynchronizedAnimationManager();
        g_1459d7608 = nullptr;
    }
}
}   // namespace f4m_140806f30

// @f4 0x140806f60
namespace f4m_140806f60 {
// BSLimbIKModifierUtility: the singleton object (destroyed through its virtual destructor).
class BSLimbIKModifierUtility {
public:
    virtual ~BSLimbIKModifierUtility();
};

extern BSLimbIKModifierUtility* g_145a58620;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>
struct BSLimbIKModifierUtilitySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySDMBase::KillSDM()
{
    if (g_145a58620) {
        g_145a58620->~BSLimbIKModifierUtility();
        g_145a58620 = nullptr;
    }
}
}   // namespace f4m_140806f60

// @f4 0x140806f90
namespace f4m_140806f90 {
// BSiStateTaggingListenerSingleton: the singleton object (destroyed through its virtual destructor).
class BSiStateTaggingListenerSingleton {
public:
    virtual ~BSiStateTaggingListenerSingleton();
};

extern BSiStateTaggingListenerSingleton* g_145a58608;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>
struct BSiStateTaggingListenerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSDMBase::KillSDM()
{
    if (g_145a58608) {
        g_145a58608->~BSiStateTaggingListenerSingleton();
        g_145a58608 = nullptr;
    }
}
}   // namespace f4m_140806f90

// @f4 0x140806fc0
namespace f4m_140806fc0 {
struct Service
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern Service* DAT_145a58618;
extern void* DAT_145b06798;

void FUN_140806fc0()
{
    Service* object = DAT_145a58618;
    DAT_145b06798 = NULL;
    if (object != NULL)
    {
        object->unknown000(false);
        DAT_145a58618 = NULL;
    }
}
}   // namespace f4m_140806fc0
