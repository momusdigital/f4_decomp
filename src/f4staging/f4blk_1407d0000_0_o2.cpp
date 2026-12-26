// src/f4staging/f4blk_1407d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407d0200
namespace f4m_1407d0200 {
struct Token_1407d0200 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1407d0200 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_1407d0200* FUN_141b6f0e0(Token_1407d0200* output);
int FUN_1407d0290(void* inner, void* first, Token_1407d0200* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int FUN_1407d0200(Owner_1407d0200* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_1407d0200 token;
    int result = FUN_1407d0290(owner->inner, first, FUN_141b6f0e0(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_1407d0200

// @f4 0x1407d0290
namespace f4m_1407d0290 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1407cc070(void* table, void* key, void* callback);
void* FUN_1407cc400(void* table, void* key, void*** ref);
void FUN_1407cda10(void* slot, int value);
void* FUN_1407cdd40(void* table, void* key);
int FUN_1407d04f0(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_1407cf1a0();

// Finds or creates an entry for a key, then hands it on.
int FUN_1407d0290(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1407cc070(container->sub_80, key, &FUN_1407cf1a0);
    } else {
        item = FUN_1407cdd40(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_1407cc400(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_1407cda10(slot, 0);
    return FUN_1407d04f0(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1407d0290

// @f4 0x1407d0390
namespace f4m_1407d0390 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* FUN_141b6f0e0(Local* local);

void FUN_1407d0290(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void FUN_1407d0390(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    FUN_1407d0290(object, source, FUN_141b6f0e0(&local), context, flag, value, extra);
}
}   // namespace f4m_1407d0390

// @f4 0x1407d0400
namespace f4m_1407d0400 {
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

Entry* FUN_1407cf0f0(void* pool);
void FUN_1407cdfb0(Table* table, Entry* entry);
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

bool FUN_1407d0400(Registry* registry, Binding* binding, uint32_t kind, NameSource* name)
{
    Entry* entry = FUN_1407cf0f0(&registry->pool);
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
    FUN_1407cdfb0(&registry->table, entry);
    return true;
}
}   // namespace f4m_1407d0400

// @f4 0x1407d04f0
namespace f4m_1407d04f0 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_1407cda10(void* other, uint64_t key);
int FUN_1407cfa10(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_1407d04f0(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_1407cda10(other, key);
    if (status == 1) {
        return FUN_1407cfa10(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_1407d04f0

// @f4 0x1407d0580
namespace f4m_1407d0580 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TerrainVisibilityStreaming {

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
extern StreamRequest DAT_1436cb000;
extern StreamRequest* FUN_1407d0b50(StreamRequest*, const StreamRequestKey&);
extern void FUN_1407cfd60(StreamRequest*);
extern void FUN_1407cece0(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* FUN_1407cf0f0(IncomingQueue*);
extern void FUN_1407cfc70(Streamer*, StreamRequest**);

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
        return node ? StreamRequestKey(node) : StreamRequestKey(&DAT_1436cb000);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        FUN_1407cece0(&root, item, &result);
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

// src: RTTI and modding community. The BGSTerrainVisibilityDataDB entry database forwards its load-priority
// merge to this streamer.
void FUN_1407d0580(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = FUN_1407d0b50(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            FUN_1407cfd60(item);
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
        while (StreamRequest* entry = FUN_1407cf0f0(&queue->incoming)) {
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
    FUN_1407cfc70(queue, &discard.head);
}

} // namespace TerrainVisibilityStreaming
}   // namespace f4m_1407d0580

// @f4 0x1407d0970
namespace f4m_1407d0970 {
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

void** FUN_1407d0970(SlotQueue* queue)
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
}   // namespace f4m_1407d0970

// @f4 0x1407d0a00
namespace f4m_1407d0a00 {
// Ordered key of a tree node: compared by major, then by minor.
struct TreeKey
{
    uint64_t major;
    uint64_t minor;
};

struct TreeNode
{
    TreeKey key;
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    int64_t balance;
};

// Shared node used in place of a null node when reading keys.
extern TreeNode DAT_1436cb000;

struct Tree
{
    TreeNode* root;
    TreeNode* first;
    void FUN_1407cece0(TreeNode* node, TreeNode*& result);
};

struct TreeOwner
{
    void FUN_1407d0a00(TreeNode* node);
};

struct NodeRef
{
    TreeNode* node;
    NodeRef(TreeNode* n) : node(n) {}
};

inline const TreeKey& KeyOf(TreeNode* node)
{
    const NodeRef& ref = node ? NodeRef(node) : NodeRef(&DAT_1436cb000);
    return ref.node->key;
}

inline bool Less(const TreeKey& lhs, const TreeKey& rhs)
{
    return ((lhs.major == rhs.major) & (lhs.minor < rhs.minor)) | (lhs.major < rhs.major);
}

// Inserts a node into the owner's tree, keeping the cached smallest node up to date.
void TreeOwner::FUN_1407d0a00(TreeNode* node)
{
    TreeNode*& first = *reinterpret_cast<TreeNode**>(reinterpret_cast<char*>(this) + 0x2490);
    if (Less(KeyOf(node), KeyOf(first)))
        first = node;
    TreeNode* result;
    reinterpret_cast<Tree*>(reinterpret_cast<char*>(this) + 0x2488)->FUN_1407cece0(node, result);
}
}   // namespace f4m_1407d0a00

// @f4 0x1407d0a90
namespace f4m_1407d0a90 {
struct TreeNode_1407d0a90 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1407d0a90* next;
};

struct NodePtr_1407d0a90 {
    TreeNode_1407d0a90* p;
    NodePtr_1407d0a90(TreeNode_1407d0a90* x) : p(x) {}
    NodePtr_1407d0a90(const NodePtr_1407d0a90& o) : p(o.p) {}
};

extern TreeNode_1407d0a90 DAT_1436cb000;
extern "C" void FUN_1407cece0(void* tree, TreeNode_1407d0a90* node, TreeNode_1407d0a90** outInserted);

struct Owner_1407d0a90 {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode_1407d0a90* minNode;
};

static inline bool KeyLess_1407d0a90(const TreeNode_1407d0a90* a, const TreeNode_1407d0a90* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree_1407d0a90(Owner_1407d0a90* owner, TreeNode_1407d0a90** listHead) {
    TreeNode_1407d0a90* node = *listHead;
    while (node != 0) {
        TreeNode_1407d0a90* next = node->next;
        NodePtr_1407d0a90 curMin = owner->minNode ? NodePtr_1407d0a90(owner->minNode) : NodePtr_1407d0a90(&DAT_1436cb000);
        if (KeyLess_1407d0a90(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1407d0a90* inserted;
        FUN_1407cece0(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1407d0a90

// @f4 0x1407d0b50
namespace f4m_1407d0b50 {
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

extern TreeKey DAT_1436cb000;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* FUN_1407d0b50(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&DAT_1436cb000);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&DAT_1436cb000);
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
}   // namespace f4m_1407d0b50

// @f4 0x1407d0c80
namespace f4m_1407d0c80 {
struct HashKey_1407d0c80
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_1407d0c80** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_1407d0c80* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_1407d0c80** FUN_1407d0c80(HashTable* table, const HashKey_1407d0c80* key, HashKey_1407d0c80* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_1407d0c80** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_1407d0c80** slot = &table->entries[index];
        HashKey_1407d0c80* entry = *slot;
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
}   // namespace f4m_1407d0c80

// @f4 0x1407d0ee0
namespace f4m_1407d0ee0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1407d0ee0 {
    volatile long raw;
};

bool FUN_1407d0ee0(LockVal_1407d0ee0* lockVal, uint32_t* spinCount) {
    LockVal_1407d0ee0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1407d0ee0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1407d0ee0

// @f4 0x1407d0fa0
namespace f4m_1407d0fa0 {
struct Object;

struct Object
{
	char pad00[0x2490];
	unsigned __int64 u2490;
};

unsigned __int64 FUN_1407cc7c0(unsigned __int64);
void FUN_1407cfd60(unsigned __int64);

void FUN_1407d0fa0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u2490)
	{
	unsigned __int64 r0 = FUN_1407cc7c0(auiArg1);
	apThis->u2490 = r0;
	}
	FUN_1407cfd60(auiArg1);
}
}   // namespace f4m_1407d0fa0
