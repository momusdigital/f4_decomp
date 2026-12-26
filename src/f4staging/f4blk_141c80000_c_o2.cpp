// src/f4staging/f4blk_141c80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c8c020
namespace f4m_141c8c020 {
void FUN_141c8c020(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141c8c020

// @f4 0x141c8c080
namespace f4m_141c8c080 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x2000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_141c8c080(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_141c8c080

// @f4 0x141c8c100
namespace f4m_141c8c100 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_141c8c100(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_141c8c100

// @f4 0x141c8c180
namespace f4m_141c8c180 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_141c87660(void* q);
extern "C" uint8_t DAT_1436cb110;

struct _141c8c180_Entry {
    uint32_t hash;
};

struct BSTScatterTable_141c8c180 {
    uint64_t f00;
    _141c8c180_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _141c8c180_Page {
    _141c8c180_Entry* items[128];
    _141c8c180_Page* next;
};

struct _141c8c180_Iter {
    _141c8c180_Entry** cur;
    _141c8c180_Page* page;

    _141c8c180_Iter(_141c8c180_Entry** c, _141c8c180_Page* p) : cur(c), page(p) {}
    bool operator!=(const _141c8c180_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _141c8c180_Alloc {
    uint64_t unk00;
    _141c8c180_Alloc() { FUN_141b13830(this); }
};

struct _141c8c180_ChunkQueue {
    _141c8c180_Alloc alloc;
    _141c8c180_Page* head;
    _141c8c180_Page** tailNext;
    _141c8c180_Page* tail;
    _141c8c180_Page* freeList;
    _141c8c180_Entry** tailEnd;
    _141c8c180_Entry** headPtr;
    uint32_t count;

    _141c8c180_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_141c8c180_ChunkQueue() {
        FUN_141c87660(this);
    }

    _141c8c180_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _141c8c180_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_141c8c180_Page*)FUN_141b138a0(this, sizeof(_141c8c180_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_141c8c180_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _141c8c180_Entry** EndPtr() const {
        _141c8c180_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _141c8c180_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _141c8c180_Iter(EndPtr(), NULL)
            : _141c8c180_Iter(head ? headPtr : NULL, head);
    }

    _141c8c180_Iter End() const {
        return _141c8c180_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_141c8c180::RehashClearTombstones() {
    if (count != 0) {
        _141c8c180_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _141c8c180_Entry* const* slot = &buckets[i];
            _141c8c180_Entry* e = *slot;
            if (e && e != (_141c8c180_Entry*)&DAT_1436cb110) {
                _141c8c180_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _141c8c180_Iter it = queue.Begin();
        _141c8c180_Iter end = queue.End();
        while (it != end) {
            _141c8c180_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _141c8c180_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_141c8c180

// @f4 0x141c8c510
namespace f4m_141c8c510 {
// src: reasoned name unknown; kept as the placeholder (EntryDB<BSStaticTriShapeDB::DBTraits>::RequestBypassStreamLookup).
// Acquires (or creates) the cache entry for an id; a new entry is queued to the streamer with the given stream.

struct ID141c8c510;
struct Stream141c8c510;
struct Args141c8c510;

struct Entry141c8c510
{
    uint8_t unk00[0xc];
    long refCount;
};

void FUN_141c8b150(const Entry141c8c510& entry);   // the acquire callback

struct EntryCache141c8c510
{
    Entry141c8c510* FUN_141c845a0(const ID141c8c510& id, void (*callback)(const Entry141c8c510&));   // Acquire
};

struct Handle141c8c510
{
    Handle141c8c510& FUN_141c87d90(Entry141c8c510* entry);   // RHandleType::operator=

    Entry141c8c510* pEntry;
};

uint32_t FUN_141b6e240(Entry141c8c510* entry, Stream141c8c510* const& stream);   // RequestUserCreateAction

struct EntryDBBase141c8c510
{
    uint32_t FUN_141c8bd40(const char* path, Entry141c8c510* entry, unsigned int priority, const Args141c8c510& args);

    uint8_t unk00[0x80];
    EntryCache141c8c510 cache;
};

struct EntryDB141c8c510
{
    uint32_t FUN_141c8c510(const ID141c8c510& arID, Handle141c8c510& arResult, unsigned int aPriority,
                           const Args141c8c510& aArgs, Stream141c8c510* const& aspUseStream);

    uint8_t unk00[0x100];
    EntryDBBase141c8c510 base;
};

uint32_t EntryDB141c8c510::FUN_141c8c510(const ID141c8c510& arID, Handle141c8c510& arResult, unsigned int aPriority,
                                         const Args141c8c510& aArgs, Stream141c8c510* const& aspUseStream)
{
    EntryDBBase141c8c510* db = &base;
    uint32_t result = 8;
    Entry141c8c510* entry = db->cache.FUN_141c845a0(arID, FUN_141c8b150);
    if (entry)
    {
        if (arResult.pEntry == entry)
            arResult.FUN_141c87d90(0);
        result = FUN_141b6e240(entry, aspUseStream);
        if (result == 1)
        {
            _InterlockedIncrement(&entry->refCount);
            result = db->FUN_141c8bd40(0, entry, aPriority, aArgs);
        }
    }
    arResult.FUN_141c87d90(entry);
    return result;
}
}   // namespace f4m_141c8c510

// @f4 0x141c8c5d0
namespace f4m_141c8c5d0 {
// FUN_141c8c5d0: finds the object for a key in the owner's table (FUN_141c845a0 with the matcher FUN_141c8b150) and
// hands it to the given holder (FUN_141c87d90); when the holder already holds that object it is cleared first. Returns
// FUN_141b6e170's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void FUN_141c8b150(void* item);   // the matcher
FoundObject* FUN_141c845a0(ObjectTable* table, void* key, Matcher matcher);
uint32_t FUN_141b6e170(FoundObject* object);

struct ObjectHolder
{
    void FUN_141c87d90(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t FUN_141c8c5d0(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::FUN_141c8c5d0(void* key, ObjectHolder& holder)
{
    uint32_t result = 8;
    FoundObject* found = FUN_141c845a0(&table, key, FUN_141c8b150);
    if (found)
    {
        if (holder.object == found)
            holder.FUN_141c87d90(0);
        result = FUN_141b6e170(found);
    }
    holder.FUN_141c87d90(found);
    return result;
}
}   // namespace f4m_141c8c5d0

// @f4 0x141c8c640
namespace f4m_141c8c640 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace StaticTriShapeStreaming {

enum { RequestCapacity = 16384, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest DAT_1436cb0c0;
extern StreamRequest* FUN_141c8cc10(StreamRequest*, const StreamRequestKey&);
extern void FUN_1400064a0(StreamRequest*);
extern void FUN_1400044c0(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_140004d30(IncomingQueue*);
extern void FUN_140006210(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][32];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436cb0c0);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1400044c0(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSStaticTriShapeDB entry database forwards its load-priority
// merge to this streamer.
void FUN_141c8c640(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_141c8cc10(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1400064a0(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = FUN_140004d30(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    FUN_140006210(queue, &discard.head);
}

} // namespace StaticTriShapeStreaming
}   // namespace f4m_141c8c640

// @f4 0x141c8ca30
namespace f4m_141c8ca30 {
struct PointerPage
{
    void* entries[1024];
    PointerPage* next;
};

struct PointerQueue
{
    void* allocator;
    PointerPage** tailLink;
    PointerPage* activePage;
    PointerPage* freePages;
    void** cursor;
    PointerPage* firstPage;
    uint32_t count;

    void** FUN_141c8ca30();
};

void* FUN_141b13790(PointerQueue* queue, size_t bytes);

void** PointerQueue::FUN_141c8ca30()
{
    if (!activePage || cursor == activePage->entries + 1024)
    {
        PointerPage* page = freePages;
        if (page)
            freePages = page->next;
        else
            page = static_cast<PointerPage*>(FUN_141b13790(this, sizeof(PointerPage)));

        if (page)
        {
            PointerPage** link = &page->next;
            *link = 0;
            *tailLink = page;
            tailLink = link;
        }
        activePage = page;
        cursor = reinterpret_cast<void**>(page);
        if (!firstPage)
            firstPage = page;
    }
    void** slot = cursor;
    ++count;
    cursor = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(slot) + sizeof(*slot));
    return slot;
}
}   // namespace f4m_141c8ca30

// @f4 0x141c8cac0
namespace f4m_141c8cac0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_141c8cac0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141c8cac0

// @f4 0x141c8cb50
namespace f4m_141c8cb50 {
struct TreeNode_141c8cb50 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141c8cb50* next;
};

struct NodePtr_141c8cb50 {
    TreeNode_141c8cb50* p;
    NodePtr_141c8cb50(TreeNode_141c8cb50* x) : p(x) {}
    NodePtr_141c8cb50(const NodePtr_141c8cb50& o) : p(o.p) {}
};

extern TreeNode_141c8cb50 DAT_1436cb0c0;
extern "C" void FUN_1400044c0(void* tree, TreeNode_141c8cb50* node, TreeNode_141c8cb50** outInserted);

struct Owner_141c8cb50 {
    uint8_t headerBlock[0x240488];
    void* treeRoot;
    TreeNode_141c8cb50* minNode;
};

static inline bool KeyLess_141c8cb50(const TreeNode_141c8cb50* a, const TreeNode_141c8cb50* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x240488)
void SpliceListToTree_141c8cb50(Owner_141c8cb50* owner, TreeNode_141c8cb50** listHead) {
    TreeNode_141c8cb50* node = *listHead;
    while (node != 0) {
        TreeNode_141c8cb50* next = node->next;
        NodePtr_141c8cb50 curMin = owner->minNode ? NodePtr_141c8cb50(owner->minNode) : NodePtr_141c8cb50(&DAT_1436cb0c0);
        if (KeyLess_141c8cb50(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141c8cb50* inserted;
        FUN_1400044c0(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141c8cb50

// @f4 0x141c8cc10
namespace f4m_141c8cc10 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey DAT_1436cb0c0;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_141c8cc10(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb0c0);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb0c0);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_141c8cc10

// @f4 0x141c8cd40
namespace f4m_141c8cd40 {
// src: PC_PDB_2019 0x141c8cd40

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t count = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t high = count;
    while (low < high) {
        uint32_t mid = (low + high) >> 1;
        if (!(arKey > apNode->EntryA[mid].GetKey())) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    aruiPos = high;
    return high < count && apNode->EntryA[high].GetKey() == arKey;
}
}
}   // namespace f4m_141c8cd40

// @f4 0x141c8ce40
namespace f4m_141c8ce40 {
struct HashKey_141c8ce40
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_141c8ce40** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_141c8ce40* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_141c8ce40** FUN_141c8ce40(HashTable* table, const HashKey_141c8ce40* key, HashKey_141c8ce40* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_141c8ce40** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_141c8ce40** slot = &table->entries[index];
        HashKey_141c8ce40* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_141c8ce40

// @f4 0x141c8cf00
namespace f4m_141c8cf00 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Src_141c8cf00 {
    uint64_t unk00;
    uint32_t unk08;
};

extern "C" void FUN_141c8cf00(void* self, const void* src, Src_141c8cf00* extra)
{
    memcpy_s(self, 0x14, src, 0x14);
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(extra));
    *reinterpret_cast<uint32_t*>(p + 0x20) = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(extra) + 8);
}
}   // namespace f4m_141c8cf00

// @f4 0x141c8cf60
namespace f4m_141c8cf60 {
// BSTBTreePolicy<BSSHA1::Value, BSStaticTriShapeDB::Builder::DataList,
// BSStaticTriShapeDB::Builder::BTEntry, BSTObjectArenaHeapAlloc, 1024, 0>::SetAtImpl  // src: PDB 1.10.155

struct BTreePolicyNode
{
    char pad0[0x320];
    BTreePolicyNode* pNodes[1];
    char pad1[0xA0];
    uint32_t uiUsedEntries;
    char pad2[0x34];
};

struct BTreePolicy
{
    char pad0[4];
    uint32_t uiAllocatedSize;
    BTreePolicyNode* pRoot;
    BTreePolicyNode* pAvailNodes;
};

struct NoOpFunctor
{
};

extern "C" void* FUN_141b13790(BTreePolicy* allocator, unsigned int size);
extern "C" bool FUN_141c85940(BTreePolicy* policy, BTreePolicyNode** root, const void* key, const void* value, NoOpFunctor* functor, bool allowReplace);

bool FUN_141c8cf60(BTreePolicy* policy, const void* arKey, const void* arValue)
{
    if (policy->pRoot == nullptr)
    {
        BTreePolicyNode* node = policy->pAvailNodes;
        if (node != nullptr)
        {
            policy->pAvailNodes = node->pNodes[0];
        }
        else
        {
            node = (BTreePolicyNode*)FUN_141b13790(policy, 0x400);
            policy->uiAllocatedSize += 20;
        }
        node->uiUsedEntries = 0;
        policy->pRoot = node;
        node->pNodes[0] = nullptr;
    }
    NoOpFunctor functor;
    return FUN_141c85940(policy, &policy->pRoot, arKey, arValue, &functor, false);
}
}   // namespace f4m_141c8cf60
