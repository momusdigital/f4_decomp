// src/f4staging/f4blk_1427b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1427ba270
namespace f4m_1427ba270 {
namespace BSResource {

struct Entry_1427ba270 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_1427ba270 {
    const char* pData;
};

struct CArgs_1427ba270 {
    uint64_t pad0;
    BSFixedString_1427ba270 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_1427ba270* FUN_141b41d40(BSResource::BSFixedString_1427ba270* dst, const char* src);
BSResource::BSFixedString_1427ba270* FUN_141b41d70(BSResource::BSFixedString_1427ba270* dst, const BSResource::BSFixedString_1427ba270* src);
void FUN_141b41e60(BSResource::BSFixedString_1427ba270* str);
bool FUN_1427bab30(void* streamer, BSResource::Entry_1427ba270* entry, uint32_t prio, const BSResource::CArgs_1427ba270* args);
bool FUN_1427b9d00(void* db, uint32_t prio, bool flag);
void FUN_1427b98d0(void* db, BSResource::Entry_1427ba270* entry, const BSResource::CArgs_1427ba270* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_1427ba270 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_1427ba270* apEntry, uint32_t auiPriority, const CArgs_1427ba270& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x1427ba270
uint32_t EntryDBBase_1427ba270::QueueToStreamer(const char* apPath, Entry_1427ba270* apEntry, uint32_t auiPriority, const CArgs_1427ba270& arArgs) {
    BSFixedString_1427ba270 tmp;
    BSFixedString_1427ba270* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_1427ba270 local;

    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_1427bab30(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_1427b9d00(this, minPrio, true)) {
            FUN_1427b98d0(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_1427ba270

// @f4 0x1427ba510
namespace f4m_1427ba510 {
struct TaggedRBNode_1427ba510 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1427ba510* left;
    TaggedRBNode_1427ba510* right;
    TaggedRBNode_1427ba510** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1427ba510* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1427ba510*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1427ba510* p) {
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

extern bool FUN_1427b7470(TaggedRBNode_1427ba510** rootPtr, TaggedRBNode_1427ba510*& x, TaggedRBNode_1427ba510*& xParent);
extern bool FUN_1427b75b0(TaggedRBNode_1427ba510** rootPtr, TaggedRBNode_1427ba510*& x, TaggedRBNode_1427ba510*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1427ba510(TaggedRBNode_1427ba510* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1427ba510** rootPtr = node->rootPtr;
    TaggedRBNode_1427ba510* x;
    TaggedRBNode_1427ba510* xParent;
    TaggedRBNode_1427ba510* y = node;
    TaggedRBNode_1427ba510* cx;
    TaggedRBNode_1427ba510* cp;

    TaggedRBNode_1427ba510* left = node->left;
    TaggedRBNode_1427ba510* right = 0;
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
        xParent = cp;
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
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1427ba510* nodeParent = node->GetParent();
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
                done = FUN_1427b7470(rootPtr, x, xParent);
            } else {
                done = FUN_1427b75b0(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1427ba510

// @f4 0x1427ba6b0
namespace f4m_1427ba6b0 {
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

void FUN_1427ba6b0(List* list, bool removeNow)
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
}   // namespace f4m_1427ba6b0

// @f4 0x1427ba730
namespace f4m_1427ba730 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1427b81b0(void* q);
extern "C" uint8_t DAT_1436cb108;

struct _1427ba730_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1427ba730 {
    uint64_t f00;
    _1427ba730_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1427ba730_Page {
    _1427ba730_Entry* items[128];
    _1427ba730_Page* next;
};

struct _1427ba730_Iter {
    _1427ba730_Entry** cur;
    _1427ba730_Page* page;

    _1427ba730_Iter(_1427ba730_Entry** c, _1427ba730_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1427ba730_Iter& o) const { return cur != o.cur; }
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

struct _1427ba730_Alloc {
    uint64_t unk00;
    _1427ba730_Alloc() { FUN_141b13830(this); }
};

struct _1427ba730_ChunkQueue {
    _1427ba730_Alloc alloc;
    _1427ba730_Page* head;
    _1427ba730_Page** tailNext;
    _1427ba730_Page* tail;
    _1427ba730_Page* freeList;
    _1427ba730_Entry** tailEnd;
    _1427ba730_Entry** headPtr;
    uint32_t count;

    _1427ba730_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1427ba730_ChunkQueue() {
        FUN_1427b81b0(this);
    }

    _1427ba730_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1427ba730_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1427ba730_Page*)FUN_141b138a0(this, sizeof(_1427ba730_Page));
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
                headPtr = (_1427ba730_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1427ba730_Entry** EndPtr() const {
        _1427ba730_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1427ba730_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1427ba730_Iter(EndPtr(), NULL)
            : _1427ba730_Iter(head ? headPtr : NULL, head);
    }

    _1427ba730_Iter End() const {
        return _1427ba730_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1427ba730::RehashClearTombstones() {
    if (count != 0) {
        _1427ba730_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1427ba730_Entry* const* slot = &buckets[i];
            _1427ba730_Entry* e = *slot;
            if (e && e != (_1427ba730_Entry*)&DAT_1436cb108) {
                _1427ba730_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1427ba730_Iter it = queue.Begin();
        _1427ba730_Iter end = queue.End();
        while (it != end) {
            _1427ba730_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1427ba730_Entry** b = buckets;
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
}   // namespace f4m_1427ba730

// @f4 0x1427ba9b0
namespace f4m_1427ba9b0 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t FUN_1427baa00(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t FUN_1427ba9b0(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = FUN_1427baa00(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1427ba9b0

// @f4 0x1427baa00
namespace f4m_1427baa00 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1427b6bc0(void* table, void* key, void* callback);
void* FUN_1427b6f50(void* table, void* key, void*** ref);
void FUN_1403d5f70(void* slot, int value);
void* FUN_1427b87e0(void* table, void* key);
int FUN_1427bac20(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1427b9b20();

// Finds or creates an entry for a key, then hands it on.
int FUN_1427baa00(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1427b6bc0(container->sub_80, key, &FUN_1427b9b20);
    } else {
        item = FUN_1427b87e0(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_1427b6f50(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_1403d5f70(slot, 0);
    return FUN_1427bac20(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1427baa00

// @f4 0x1427bab00
namespace f4m_1427bab00 {
void FUN_1427baa00(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void FUN_1427bab00(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1427baa00(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_1427bab00

// @f4 0x1427bab30
namespace f4m_1427bab30 {
// Provider with a virtual query in slot 3.
struct Provider {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t field_00;
    uint64_t field_08;
    Provider* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* FUN_1427b9a70(void* pool);
void FUN_1427b8a50(Table* table, Entry* entry);
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

bool FUN_1427bab30(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = FUN_1427b9a70(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        FUN_141b41d70(&element->name, &name->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = binding->provider != nullptr ? binding->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(kind) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = binding;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    FUN_1427b8a50(&registry->table, entry);
    return true;
}
}   // namespace f4m_1427bab30

// @f4 0x1427bac20
namespace f4m_1427bac20 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_1403d5f70(void* other, uint64_t key);
int FUN_1427ba270(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_1427bac20(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_1403d5f70(other, key);
    if (status == 1) {
        return FUN_1427ba270(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1427bac20

// @f4 0x1427bacb0
namespace f4m_1427bacb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace PrecomputedVisibilityStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest DAT_1436cb040;
extern StreamRequest* FUN_1427bb280(StreamRequest*, const StreamRequestKey&);
extern void FUN_1427ba510(StreamRequest*);
extern void FUN_1427b9660(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1427b9a70(IncomingQueue*);
extern void FUN_1427ba420(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436cb040);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1427b9660(&root, item, &result);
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

// src: RTTI and modding community. The BSPrecomputedVisibility::BSVisDB entry database forwards its load-priority
// merge to this streamer.
void FUN_1427bacb0(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1427bb280(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1427ba510(item);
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
        while (StreamRequest* entry = FUN_1427b9a70(&queue->incoming)) {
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
    FUN_1427ba420(queue, &discard.head);
}

} // namespace PrecomputedVisibilityStreaming
}   // namespace f4m_1427bacb0
