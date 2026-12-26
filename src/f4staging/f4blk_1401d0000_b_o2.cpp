// src/f4staging/f4blk_1401d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401db4d0
namespace f4m_1401db4d0 {
struct _1401db4d0_Node;
extern "C" bool FUN_1401d7fc0(_1401db4d0_Node** root, _1401db4d0_Node** fixNode, _1401db4d0_Node** fixParent);
extern "C" bool FUN_1401d8100(_1401db4d0_Node** root, _1401db4d0_Node** fixNode, _1401db4d0_Node** fixParent);

struct _1401db4d0_Node {
    uint8_t pad_0[0x10];
    _1401db4d0_Node* left;
    _1401db4d0_Node* right;
    _1401db4d0_Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_1401db4d0(_1401db4d0_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _1401db4d0_Node** rootPtr = z->root;
    _1401db4d0_Node* leftNode = z->left;
    _1401db4d0_Node* y = z;
    _1401db4d0_Node* fixNode;
    _1401db4d0_Node* fixParent;
    _1401db4d0_Node* fn;
    _1401db4d0_Node* fp;
    _1401db4d0_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_1401db4d0_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_1401db4d0_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _1401db4d0_Node* zParent = (_1401db4d0_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_1401d7fc0(rootPtr, &fixNode, &fixParent)
                : FUN_1401d8100(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_1401db4d0

// @f4 0x1401db670
namespace f4m_1401db670 {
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

void FUN_1401db670(List* list, bool removeNow)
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
}   // namespace f4m_1401db670

// @f4 0x1401db6f0
namespace f4m_1401db6f0 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1401d8db0(void* q);
extern "C" uint8_t DAT_1436cb704;

struct _1401db6f0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_1401db6f0 {
    uint64_t f00;
    _1401db6f0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _1401db6f0_Page {
    _1401db6f0_Entry* items[128];
    _1401db6f0_Page* next;
};

struct _1401db6f0_Iter {
    _1401db6f0_Entry** cur;
    _1401db6f0_Page* page;

    _1401db6f0_Iter(_1401db6f0_Entry** c, _1401db6f0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _1401db6f0_Iter& o) const { return cur != o.cur; }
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

struct _1401db6f0_Alloc {
    uint64_t unk00;
    _1401db6f0_Alloc() { FUN_141b13830(this); }
};

struct _1401db6f0_ChunkQueue {
    _1401db6f0_Alloc alloc;
    _1401db6f0_Page* head;
    _1401db6f0_Page** tailNext;
    _1401db6f0_Page* tail;
    _1401db6f0_Page* freeList;
    _1401db6f0_Entry** tailEnd;
    _1401db6f0_Entry** headPtr;
    uint32_t count;

    _1401db6f0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_1401db6f0_ChunkQueue() {
        FUN_1401d8db0(this);
    }

    _1401db6f0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _1401db6f0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_1401db6f0_Page*)FUN_141b138a0(this, sizeof(_1401db6f0_Page));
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
                headPtr = (_1401db6f0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _1401db6f0_Entry** EndPtr() const {
        _1401db6f0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _1401db6f0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _1401db6f0_Iter(EndPtr(), NULL)
            : _1401db6f0_Iter(head ? headPtr : NULL, head);
    }

    _1401db6f0_Iter End() const {
        return _1401db6f0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_1401db6f0::RehashClearTombstones() {
    if (count != 0) {
        _1401db6f0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _1401db6f0_Entry* const* slot = &buckets[i];
            _1401db6f0_Entry* e = *slot;
            if (e && e != (_1401db6f0_Entry*)&DAT_1436cb704) {
                _1401db6f0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _1401db6f0_Iter it = queue.Begin();
        _1401db6f0_Iter end = queue.End();
        while (it != end) {
            _1401db6f0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _1401db6f0_Entry** b = buckets;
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
}   // namespace f4m_1401db6f0

// @f4 0x1401db970
namespace f4m_1401db970 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t FUN_1401db9c0(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t FUN_1401db970(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = FUN_1401db9c0(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1401db970

// @f4 0x1401db9c0
namespace f4m_1401db9c0 {
// Finds (or makes) the node for a key in the table at +0x80, then hands it to FUN_1401dbbe0.
struct Node_1401db9c0;

struct Finder_1401db9c0
{
	void FUN_141b71700();
	void* p;
};

struct FinderRef_1401db9c0
{
	Finder_1401db9c0* finder;
};

bool FUN_141b72000(void* p, void* key);
void FUN_141b715e0(void* p);
void FUN_1401da9d0();

struct NodeSlot_1401db9c0
{
	Node_1401db9c0* node;
	void FUN_1401d9120(int arg);
};

struct Table_1401db9c0
{
	Node_1401db9c0* FUN_1401d76f0(void* key, void (*fn)());
	Node_1401db9c0* FUN_1401d9580(void* key);
	Node_1401db9c0* FUN_1401d7a80(void* key, FinderRef_1401db9c0* ref);
};

struct Owner_1401db9c0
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
	void* unk78;
	Table_1401db9c0 table;

	int FUN_1401dbbe0(void* a2, Node_1401db9c0* node, NodeSlot_1401db9c0* slot, int a6, void* a7);
	int FUN_1401db9c0(void* a2, void* key, NodeSlot_1401db9c0* slot, bool create, int a6, void* a7);
};

int Owner_1401db9c0::FUN_1401db9c0(void* a2, void* key, NodeSlot_1401db9c0* slot, bool create, int a6, void* a7)
{
	Node_1401db9c0* node;
	if (create)
	{
		node = table.FUN_1401d76f0(key, FUN_1401da9d0);
	}
	else
	{
		node = table.FUN_1401d9580(key);
		if (!node)
		{
			Finder_1401db9c0 finder;
			finder.FUN_141b71700();
			if (FUN_141b72000(finder.p, key))
			{
				FinderRef_1401db9c0 ref;
				ref.finder = &finder;
				node = table.FUN_1401d7a80(key, &ref);
			}
			FUN_141b715e0(finder.p);
		}
	}
	if (!node)
		return 1;
	if (slot->node == node)
		slot->FUN_1401d9120(0);
	return FUN_1401dbbe0(a2, node, slot, a6, a7);
}
}   // namespace f4m_1401db9c0

// @f4 0x1401dbac0
namespace f4m_1401dbac0 {
void FUN_1401db9c0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void FUN_1401dbac0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1401db9c0(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_1401dbac0

// @f4 0x1401dbaf0
namespace f4m_1401dbaf0 {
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

Entry* FUN_1401da920(void* pool);
void FUN_1401d97f0(Table* table, Entry* entry);
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

bool FUN_1401dbaf0(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = FUN_1401da920(&registry->pool);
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
    FUN_1401d97f0(&registry->table, entry);
    return true;
}
}   // namespace f4m_1401dbaf0

// @f4 0x1401dbbe0
namespace f4m_1401dbbe0 {
uint32_t FUN_141b6d750(void* first, void* third, uint32_t* status, uint32_t flags);
void FUN_1401d9120(void* fourth, void* third);
uint32_t FUN_1401db230(void* first, void* second, void* third, uint32_t flags, void* extra);

// Evaluates the request; when the status reports 1 it forwards everything to the full handler, otherwise returns the first result.
uint32_t FUN_1401dbbe0(void* first, void* second, void* third, void* fourth, uint32_t flags, void* extra)
{
    uint32_t status = 0;
    uint32_t result = FUN_141b6d750(first, third, &status, flags);
    FUN_1401d9120(fourth, third);
    if (status == 1) {
        return FUN_1401db230(first, second, third, flags, extra);
    }
    return result;
}
}   // namespace f4m_1401dbbe0

// @f4 0x1401dbc70
namespace f4m_1401dbc70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace LipSynchStreaming {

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
extern StreamRequest DAT_1436cb6c0;
extern StreamRequest* FUN_1401dc240(StreamRequest*, const StreamRequestKey&);
extern void FUN_1401db4d0(StreamRequest*);
extern void FUN_1401da510(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1401da920(IncomingQueue*);
extern void FUN_1401db3e0(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436cb6c0);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1401da510(&root, item, &result);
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

// src: RTTI and modding community. The LipSynchAnimDB entry database forwards its load-priority
// merge to this streamer.
void FUN_1401dbc70(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1401dc240(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1401db4d0(item);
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
        while (StreamRequest* entry = FUN_1401da920(&queue->incoming)) {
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
    FUN_1401db3e0(queue, &discard.head);
}

} // namespace LipSynchStreaming
}   // namespace f4m_1401dbc70
