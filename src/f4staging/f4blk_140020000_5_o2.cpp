// src/f4staging/f4blk_140020000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140025020
namespace f4m_140025020 {
// Always false (a trivial override).
bool FUN_140025020()
{
    return false;
}
}   // namespace f4m_140025020

// @f4 0x140025030
namespace f4m_140025030 {
class PinnedArrayAllocator;
void FUN_141b11070(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140025030();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140025030()
{
    FUN_141b11070(allocator);
}
}   // namespace f4m_140025030

// @f4 0x140025040
namespace f4m_140025040 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140025040(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140025040

// @f4 0x1400251f0
namespace f4m_1400251f0 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140025ec0(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1400251f0();
};

void BSTScatterTable::FUN_1400251f0() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140025ec0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1400251f0

// @f4 0x140025300
namespace f4m_140025300 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140026010(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140025300();
};

void BSTScatterTable::FUN_140025300() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140026010(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140025300

// @f4 0x1400254e0
namespace f4m_1400254e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140025760(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1400254e0(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140025760(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140025760(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1400254e0

// @f4 0x140025610
namespace f4m_140025610 {
void FUN_141b10d10(void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t moveCount, uint32_t elemSize);

struct ArrayAlloc {  // src: reasoned
    uint32_t* data;
    uint32_t capacity;
};

struct BSTArrayBase {  // src: RTTI
    uint32_t size;

    void ResizeZeroIfAllocated(const uint32_t* buf) {
        if (buf) {
            size = 0;
        }
    }
};

struct Uint32Array {  // src: reasoned
    ArrayAlloc alloc;
    BSTArrayBase base;

    void Clear() {
        base.ResizeZeroIfAllocated(alloc.data);
    }

    void FUN_140025610(uint32_t index, uint32_t count);  // src: reasoned
};

void Uint32Array::FUN_140025610(uint32_t index, uint32_t count) {
    if (count == base.size) {
        Clear();
    } else {
        FUN_141b10d10(&base, alloc.data, index, index + count, base.size - index - count, sizeof(uint32_t));
        base.size -= count;
    }
}
}   // namespace f4m_140025610

// @f4 0x140025670
namespace f4m_140025670 {
// Removes a 32-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool FUN_14001ca10(Entry* table, uint32_t hash, const uint32_t& key, bool& flag);

    bool Remove(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return FUN_14001ca10(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool FUN_140025670(const uint32_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::FUN_140025670(const uint32_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_140025670

// @f4 0x1400256d0
namespace f4m_1400256d0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14001ca10(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_1400256d0(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_1400256d0(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14001ca10(table, hash, key, removed);
}
}   // namespace f4m_1400256d0

// @f4 0x1400256f0
namespace f4m_1400256f0 {
extern "C" void FUN_1400254e0(void*, void*, void*, void*);
void FUN_1400256f0(void* self, void* arg)
{
    FUN_1400254e0((char*)self + 0x118, &arg, 0, 0);
}
}   // namespace f4m_1400256f0

// @f4 0x140025720
namespace f4m_140025720 {
struct Setting {
    const void* dispatch;
    union {
        bool boolean;
        int32_t integer;
        float real;
        const char* string;
    } value;
    const char* key;
};

struct SettingTreeNode;
struct SettingTreeState {
    uint32_t size;
    uint32_t allocated;
    SettingTreeNode* root;
    SettingTreeNode* available;
};

struct SettingKeyCompare {};
struct SettingTree {
    SettingKeyCompare compare;
    SettingTreeState state;
};

struct SettingCollectionMap {
    const void* dispatch;
    char settingFile[260];
    void* handle;
    SettingTree settings;
    void FUN_140025720(const Setting* setting);
};

BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
bool FUN_140025cc0(SettingTreeState* state, const BSFixedString* key);
void FUN_141b41e60(BSFixedString* string);

// RTTI: SettingCollectionMap<Setting>, slot 2 (Remove).
void SettingCollectionMap::FUN_140025720(const Setting* setting)
{
    if (setting && setting->key) {
        BSFixedString key;
        FUN_140025cc0(&settings.state, FUN_141b41d40(&key, setting->key));
        FUN_141b41e60(&key);
    }
}
}   // namespace f4m_140025720

// @f4 0x140025760
namespace f4m_140025760 {
// FUN_140025760: empties a singly linked list (BSSimpleList, name after CommonLibF4): each node after the head is
// unlinked and handed to the callback, or, without one, deleted (a node's destructor empties its own tail). The list
// is a private stand-in until include/ has it.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct SimpleList
{
    typedef void (*NodeCallback)(SimpleList* node, void* argument);

    ~SimpleList() { FUN_140025760(0, 0); }
    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    void FUN_140025760(NodeCallback callback, void* argument);

    void* item;
    SimpleList* next;
};

void SimpleList::FUN_140025760(NodeCallback callback, void* argument)
{
    while (next)
    {
        SimpleList* rest = next->next;
        next->next = 0;
        if (callback)
            callback(next, argument);
        else
            delete next;
        next = rest;
    }
    item = 0;
}
}   // namespace f4m_140025760

// @f4 0x140025830
namespace f4m_140025830 {
class Actor;

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// A handle to an object.  src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140025830
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >);
}   // namespace f4m_140025830

// @f4 0x1400258d0
namespace f4m_1400258d0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void FUN_1400258f0(uint8_t* field, void* value);

void* FUN_1400258d0(Object* object, void* value)
{
    FUN_1400258f0(&object->unknown008, value);
    return value;
}
}   // namespace f4m_1400258d0

// @f4 0x1400258f0
namespace f4m_1400258f0 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashIterator
{
    HashEntry* entry;
    HashEntry* limit;

    void Set(HashEntry* current, HashEntry* end)
    {
        entry = current;
        limit = end;
    }
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* FUN_1400258f0(HashTable* table, HashIterator* result, const HashIterator& position)
{
    HashEntry* entry = position.entry;
    if (entry)
    {
        HashEntry* removed = entry->next;
        if (removed)
        {
            if (removed == table->chainEnd)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                const size_t index = size_t(table->capacity - 1) & size_t(hash);
                HashEntry* head = table->entries + index;
                if (head != entry)
                {
                    HashEntry* predecessor = head;
                    while (predecessor->next != entry)
                        predecessor = predecessor->next;
                    predecessor->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->key = removed->key;
                entry->value = removed->value;
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = nullptr;
            ++table->freeCount;
        }

        HashEntry* limit = position.limit;
        bool occupied = false;
        while (!occupied && entry < limit)
        {
            if (entry->next)
                occupied = true;
            else
                ++entry;
        }
    }
    result->Set(entry, position.limit);
    return result;
}
}   // namespace f4m_1400258f0

// @f4 0x1400259f0
namespace f4m_1400259f0 {
// One entry of a setting tree node: 16 bytes (layout not used here).
struct SettingTreeEntry
{
	void* m_key;
	void* m_value;
};

// A node of the settings B-tree: up to four entries, five children, the entry count at +0x68.
struct SettingTreeNode
{
	SettingTreeEntry m_entries[4];
	SettingTreeNode* m_children[5];
	unsigned int m_count;
};

class SettingTree
{
public:
	void RestoreUnderflow(SettingTreeNode* a_node, SettingTreeNode* a_child, unsigned int& a_underflow, unsigned int a_index);

	void FUN_1400259f0(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index);
};

// Replaces entry a_index of a_target by the last entry of the rightmost leaf under a_node (the in-order predecessor),
// with the child pointer that follows it, and reports whether that leaf fell below two entries; on the way back up
// each level repairs an underflow through RestoreUnderflow.
void SettingTree::FUN_1400259f0(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index)
{
	unsigned int last = a_node->m_count - 1;
	SettingTreeNode* child = a_node->m_children[last + 1];
	if (child)
	{
		FUN_1400259f0(a_target, child, a_underflow, a_index);
		if (a_underflow)
			RestoreUnderflow(a_node, child, a_underflow, a_node->m_count);
		return;
	}

	a_node->m_children[last + 1] = a_target->m_children[a_index + 1];
	memcpy_s(&a_target->m_entries[a_index], sizeof(SettingTreeEntry), &a_node->m_entries[last], sizeof(SettingTreeEntry));
	memcpy_s(a_target->m_children + 1 + a_index, sizeof(SettingTreeNode*), a_node->m_children + 1 + last, sizeof(SettingTreeNode*));
	a_node->m_count = last;
	a_underflow = last < 2;
}
}   // namespace f4m_1400259f0

// @f4 0x140025af0
namespace f4m_140025af0 {
void FUN_140025af0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140025af0

// @f4 0x140025b50
namespace f4m_140025b50 {
class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;
typedef BSTArrayIterator<ActorHandle> ActorHandleIterator;

template<>
// src: PC_PDB_2019 0x140025b50
ActorHandleIterator ActorHandleArray::RemoveFast(ActorHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorHandle));
    --size;
    return ActorHandleIterator(*this, index);
}
}   // namespace f4m_140025b50

// @f4 0x140025be0
namespace f4m_140025be0 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140025be0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleActorBSUntypedPointerHandle215Array::FUN_140025be0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
    size -= count;
}
}   // namespace f4m_140025be0

// @f4 0x140025c40
namespace f4m_140025c40 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_140025c40(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140025c40

// @f4 0x140025cc0
namespace f4m_140025cc0 {
// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
// (the kit's Setting.h does not model SettingCollectionMap<T>::Entry yet, so placeholder names are used)
class BSFixedString;

struct SettingEntry_140025cc0
{
    void* key;
    void* value;
};

class BTreePolicy_140025cc0
{
public:
    struct Node
    {
        SettingEntry_140025cc0 entries[4];  // 0x00
        Node* children[5];                  // 0x40
        uint32_t count;                     // 0x68
    };
    struct NoOpFunctor {};

    bool FUN_140025cc0(const BSFixedString& arKey);

    uint32_t uiSize;    // 0x00
    Node* pRoot;        // 0x08
    Node* pFreeList;    // 0x10
};

bool FUN_14001e040(BTreePolicy_140025cc0* tree, BTreePolicy_140025cc0::Node* node, uint32_t& underflow,
                   const BSFixedString& key, BTreePolicy_140025cc0::NoOpFunctor& functor);

// src: PC_PDB_2019 0x140025cc0 (RemoveImpl)
bool BTreePolicy_140025cc0::FUN_140025cc0(const BSFixedString& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        uint32_t underflow = 0;
        bool removed = FUN_14001e040(this, root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeList;
            root->count = 0;
            pFreeList = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace f4m_140025cc0

// @f4 0x140025d50
namespace f4m_140025d50 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl FUN_141b107a0(uint32_t* crcOut, uint32_t key, uint32_t init);

// AlwaysMatchFunctor  // src: PDB 1.10.155
struct AlwaysMatchFunctor {
    char unused;
};

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl FUN_14001ca10(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool FUN_140025d50(ScatterTable* self, const uint32_t* aKey)
{
    uint32_t aiCRC;
    FUN_141b107a0(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return FUN_14001ca10(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace f4m_140025d50

// @f4 0x140025db0
namespace f4m_140025db0 {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void FUN_140d0a110(Arr* self, uint32_t n);
extern "C" void FUN_140d09eb0(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void FUN_140025db0(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            FUN_140d0a110(self, n);
        *(uint32_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        FUN_140d09eb0(self, arg2, type, 4, arg5);
    }
}
}   // namespace f4m_140025db0

// @f4 0x140025e20
namespace f4m_140025e20 {
extern "C" void FUN_141b41ed0(void* a, void* b);

void FUN_140025e20(void* self, void* a, void* b)
{
    FUN_141b41ed0(self, a);
    *(void**)((char*)self + 8) = b;
}
}   // namespace f4m_140025e20

// @f4 0x140025e50
namespace f4m_140025e50 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSProcedureRangeExecState_WaypointRecordArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_140025e50

// @f4 0x140025ec0
namespace f4m_140025ec0 {
class BSTScatterTable {
public:
    struct Entry {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool FUN_140025ec0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* FUN_140023580(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140025ec0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140023580(this, entries);
            uint32_t existingHash;
            FUN_141b107a0(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140025ec0
