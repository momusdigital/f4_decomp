// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>
#include <locale.h>
#include "hkPlanarPrelude.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/Member38_Object.h"
#include "shared/NodeQueue.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/ValueBuffer.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"
#include "types/ScrapHeap.h"
#include "types/hkbEventPayload.h"
#include "enums/BSAnimGraphVisit.h"

// @f4 0x141643b90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ClipGeneratorSaveData {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_ClipGeneratorSaveData();
};

void HashTable::BSTScatterTableBase_Rehash_ClipGeneratorSaveData()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ClipGeneratorSaveData

// @f4 0x141643c60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedDirectAtModifierData {
// Grows a scrap-heap scatter table to twice its size and moves every used entry into the new block.


// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
namespace BShkbUtils {

// src: PC_PDB_2019
struct SavedDirectAtModifierData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

}


// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const BSFixedString& key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the scrap heap.  src: PC_PDB_2019
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* heap;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = static_cast<Entry*>(allocator.heap->Allocate(newCapacity * sizeof(Entry), 16));
    this->capacity = newCapacity;
    this->free = newCapacity;
    this->lastFree = newCapacity;
    allocator.entries = newEntries;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.heap->Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> SavedDirectAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<SavedDirectAtEntry>, 8> SavedDirectAtTraits;

// src: PC_PDB_2019 0x141643c60
template void BSTScatterTableBase<SavedDirectAtTraits>::Rehash();

}   // namespace ns_BSTScatterTableBase_Rehash_SavedDirectAtModifierData

// @f4 0x141643d40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedLayerGeneratorData {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_SavedLayerGeneratorData();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_SavedLayerGeneratorData()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedLayerGeneratorData

// @f4 0x141643e10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedLookAtModifierData {
struct Entry {
    uint64_t key;
    uint8_t pad_key[80];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedLookAtModifierData

// @f4 0x141643ee0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData();
};

void HashTable::BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData

// @f4 0x141643fb0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedPoseMatchingGenData {
struct Entry {
    uint64_t key;
    uint8_t pad_key[24];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedPoseMatchingGenData

// @f4 0x141644080  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedStateMachineData {
struct Entry {
    uint64_t key;
    uint8_t pad_key[32];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedStateMachineData

// @f4 0x141644150  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedSyncClipGenData {
struct ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t size, uint64_t alignment) throw();
void ScrapHeap_Deallocate(ScrapHeap* heap, void* ptr) throw();
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t data, uint32_t seed) throw();

struct Entry
{
    const char* key;            // 0x00
    char value[0x98];           // 0x08
    Entry* next;      // 0xa0
};

struct Table
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t freeIdx;           // 0x0c
    char pad10[8];
    ScrapHeap* heap;  // 0x18
    Entry* entries;   // 0x20
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15(Table* table, Entry* entries, uint32_t hash, Entry* entry) throw();

// src: PC_PDB_2019 0x141644150
void BSTScatterTableBase_Rehash_SavedSyncClipGenData(Table* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = (Entry*)ScrapHeap_Allocate(table->heap, (uint64_t)newCapacity * sizeof(Entry), 16);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->freeIdx = newCapacity;
    table->entries = newEntries;
    if (newEntries)
    {
        Entry* p = newEntries;
        for (uint32_t n = newCapacity; n != 0; n--, p++)
            p->next = 0;
    }
    if (oldEntries)
    {
        Entry* it = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0)
        {
            remaining--;
            if (it->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)it->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15(table, table->entries, hash, it);
            }
            it++;
        }
        ScrapHeap_Deallocate(table->heap, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedSyncClipGenData

// @f4 0x141644230  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SavedTweenerModifierData {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct TableEntry
{
	void*       key;          // 00
	uint8_t     value[0x68];  // 08
	TableEntry* next;         // 70 (nullptr = empty slot)
};

struct ScrapHeap
{
	void* ScrapHeap_Allocate(uint64_t a_size, uint32_t a_alignment);  // allocate
	void ScrapHeap_Deallocate(void* a_block);                           // free
};

// src: reasoned - doubles the scatter table (8 slots when empty) and re-inserts every entry.
struct GrowableTable
{
	void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16(TableEntry* a_entries, uint32_t a_hash, TableEntry* a_entry);  // insert during rehash
	void BSTScatterTableBase_Rehash_SavedTweenerModifierData();

	uint32_t        unk00;      // 00
	uint32_t        capacity;   // 04
	uint32_t        freeCount;  // 08
	uint32_t        goodSize;   // 0C
	uint64_t        unk10;      // 10
	ScrapHeap* allocator;  // 18
	TableEntry*     entries;    // 20
};

void GrowableTable::BSTScatterTableBase_Rehash_SavedTweenerModifierData()
{
	uint32_t oldCapacity = capacity;
	TableEntry* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	TableEntry* fresh = static_cast<TableEntry*>(allocator->ScrapHeap_Allocate(static_cast<uint64_t>(newCapacity) * sizeof(TableEntry), 0x10));
	capacity = newCapacity;
	freeCount = newCapacity;
	goodSize = newCapacity;
	entries = fresh;
	if (fresh) {
		TableEntry* entry = fresh;
		for (uint32_t n = newCapacity; n; --n, ++entry)
			entry->next = 0;
	}
	if (oldEntries) {
		TableEntry* entry = oldEntries;
		for (uint32_t n = oldCapacity; n; ++entry) {
			--n;
			if (entry->next) {
				uint32_t hash;
				BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
				BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16(entries, hash, entry);
			}
		}
		allocator->ScrapHeap_Deallocate(oldEntries);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_SavedTweenerModifierData

// @f4 0x141644300  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator

// @f4 0x1416443d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_PushediStateInfo {
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct BSTTuple_int_PushediStateInfo
{
    char data[24];
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>
{
public:
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
    void* Data() { return isLocal ? local : heap; }

    BSTArrayBase base;          // 0x20
};

// src: PC_PDB_2019 0x1416443d0
void BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> >::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (Data())
            base.size = 0;
        return;
    }
    uint32_t count = base.size - aiIndex - aiHowMany;
    base.MoveItems(Data(), aiIndex, aiIndex + aiHowMany, count, sizeof(BSTTuple_int_PushediStateInfo));
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_PushediStateInfo

// @f4 0x141644450  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSFixedString_BSScrapArrayAllocator {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct StringPair {
    BSFixedString first;
    BSFixedString second;
    ~StringPair() throw() {}
};

struct PairArray {
    BSScrapArrayAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x18

    // src: PC_PDB_2019 0x141644450
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
};

void PairArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        StringPair* item = (StringPair*)allocator.data;
        if (item)
        {
            uint32_t n = base.size;
            if (n != 0)
            {
                uint64_t i = n;
                do
                {
                    item->~StringPair();
                    ++item;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    }
    else
    {
        StringPair* item = (StringPair*)allocator.data + aiIndex;
        if (aiHowMany != 0)
        {
            uint64_t i = aiHowMany;
            do
            {
                item->~StringPair();
                ++item;
                --i;
            } while (i != 0);
        }
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(StringPair));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSFixedString_BSScrapArrayAllocator

// @f4 0x141644530  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_PushedSpeedContourInfo {
// A fixed string is one pointer, with an out-of-line destructor.  src: PC_PDB_2019
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BShkbAnimationGraph {

// A pushed speed contour entry: the fixed string lies at offset 0x08.  src: PC_PDB_2019
struct PushedSpeedContourInfo {
    uint64_t contourId;
    BSFixedString contourName;
    uint64_t speed;
};

}  // namespace BShkbAnimationGraph

// The small-array allocator keeps one element inline when the high bit of flags is set.  src: RTTI
template <unsigned int ITEM_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineStorage[ITEM_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644530
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,
              BSTSmallArrayHeapAllocator<24> >::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo T;
    uint32_t* pSize = &this->BSTArrayBase::size;
    const uint32_t count = *pSize;

    if (aiHowMany == count)
    {
        T* elements = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                    : reinterpret_cast<T*>(heapData);
        if (elements)
        {
            T* cursor = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                      : reinterpret_cast<T*>(heapData);
            for (uint32_t i = 0; i < count; ++i)
                cursor[i].contourName.~BSFixedString();
            *pSize = 0;
        }
    }
    else
    {
        T* elements = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                            : reinterpret_cast<T*>(heapData);
        T* first = elements + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i)
            first[i].contourName.~BSFixedString();

        const uint32_t remaining = *pSize - aiIndex - aiHowMany;
        T* moved = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                         : reinterpret_cast<T*>(heapData);
        reinterpret_cast<BSTArrayBase*>(pSize)->MoveItems(moved, aiIndex, aiIndex + aiHowMany,
                                                          remaining, sizeof(T));
        *pSize -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_PushedSpeedContourInfo

// @f4 0x141644640  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BShkbAnimationGraph {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_Remove_PushedSpeedContourInfo(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveAt_BShkbAnimationGraph(SmallArray* self, Element** result, Iterator* aWhere)
{
    Iterator item = *aWhere;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_Remove_PushedSpeedContourInfo(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace ns_BSTArray_RemoveAt_BShkbAnimationGraph

// @f4 0x1416446e0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_BSTArrayIterator {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_uint(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_BSTArrayIterator(SmallArray* self, Element** result, Iterator* aWhere)
{
    Iterator item = *aWhere;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_uint(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_BSTArrayIterator

// @f4 0x141644780  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_uint {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        unsigned char prefix[8];
        BSFixedString name;
        unsigned char suffix[8];
    };
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* buffer() { return (capacity & 0x80000000U) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644780
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::RemoveFast(
    unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo Element;
    const unsigned int remaining = size - aiIndex - aiHowMany;
    const unsigned int moved = remaining < aiHowMany ? remaining : aiHowMany;
    Element* item = static_cast<Element*>(buffer()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~Element();
            ++item;
        } while (--count);
    }
    const unsigned int source = size - moved;
    MoveItems(buffer(), aiIndex, source, moved, sizeof(Element));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BShkbAnimationGraph_PushedSpeedContourInfo_BSTSmallArrayHeapAllocator_24_uint

// @f4 0x141644850  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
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
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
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
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1416448d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_short {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_short(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_short

// @f4 0x141644950  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ClipGeneratorSaveData {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_ClipGeneratorSaveData(Object* object, bool abFreeMemory)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ClipGeneratorSaveData

// @f4 0x1416449d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedDirectAtModifierData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1200];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedDirectAtModifierData

// @f4 0x141644a50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedLayerGeneratorData {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_SavedLayerGeneratorData(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedLayerGeneratorData

// @f4 0x141644ad0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedLookAtModifierData {
// Released when the current link is dropped: src: shared symbol map (callee of the target).
void BSTObjectArenaScrapAlloc_Deallocate(void* obj);

// An element of the intrusive list.  Its link pointer sits at offset 0xb00; the
// preceding storage is a stand-in field until the real type joins the headers.
struct ListNode {
    uint64_t unk000[0x160];   // storage ahead of the link
    ListNode* link;           // +0xb00
};

// The list header embedded in the owning object.  Stand-in fields are named at
// their offsets until the real header is added to the shared headers.
struct ListHeader {
    void*       unk00;   // +0x00
    ListNode*   cur;     // +0x08
    ListNode**  unk10;   // +0x10, points back at &cur
    ListNode*   unk18;   // +0x18
    ListNode*   unk20;   // +0x20
    ListNode*   unk28;   // +0x28
    ListNode*   unk30;   // +0x30
};

// Advances the current link, releasing the previous owner when requested.
void BSTObjectArena_RemoveHeadPage_SavedLookAtModifierData(ListHeader* self, bool abFreeMemory)
{
    int flag = abFreeMemory;
    ListNode** slot = &self->cur;
    ListNode* node = *slot;
    ListNode* prev = node->link;
    if (node == self->unk18) {
        self->unk10 = slot;
        self->unk28 = nullptr;
        self->unk30 = nullptr;
        self->unk18 = nullptr;
    } else {
        self->unk30 = prev;
    }
    if ((unsigned char)flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        *slot = prev;
    } else {
        ListNode* saved = self->unk20;
        node->link = saved;
        ListNode* old = *slot;
        *slot = prev;
        self->unk20 = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedLookAtModifierData

// @f4 0x141644b50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData {
// Queue node; the link to the next node is at 0x300.
struct QueueNode
{
    uint8_t data[0x300];
    QueueNode* next;  // 0x300
};

// Intrusive queue with a free list of recycled nodes.
struct NodeQueue
{
    uint64_t unk00;
    QueueNode* head;       // 0x08
    QueueNode** tailLink;  // 0x10
    QueueNode* tail;       // 0x18
    QueueNode* freeList;   // 0x20
    QueueNode* unk28;      // 0x28
    QueueNode* cursor;     // 0x30

    void BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node, either releasing it or putting it on the free list.
void NodeQueue::BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData(bool abFreeMemory)
{
    QueueNode* node = head;
    QueueNode* next = node->next;
    if (node == tail)
    {
        tailLink = &head;
        unk28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData

// @f4 0x141644bd0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedPoseMatchingGenData {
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

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_SavedPoseMatchingGenData(List* list, bool abFreeMemory)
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
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedPoseMatchingGenData

// @f4 0x141644c50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedStateMachineData {
struct Node
{
    uint8_t unknown000[0x500];
    Node* unknown500;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_SavedStateMachineData(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->unknown008;
    Node* node = *headLink;
    Node* next = node->unknown500;
    if (node == object->unknown018)
    {
        object->unknown010 = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        *headLink = next;
        return;
    }
    node->unknown500 = object->unknown020;
    Node* previousHead = *headLink;
    *headLink = next;
    object->unknown020 = previousHead;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedStateMachineData

// @f4 0x141644cd0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedSyncClipGenData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1400];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedSyncClipGenData

// @f4 0x141644d50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedTweenerModifierData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0xe00];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedTweenerModifierData

// @f4 0x141644dd0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph

// @f4 0x141644e50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2

// @f4 0x141644ed0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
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
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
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
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x141644f50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo {
// A 0x900-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x900];
    PoolBlock* next;  // 0x900
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo(bool release);
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo(bool abFreeMemory)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo

// @f4 0x141644fd0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedIntervalTransitionInfo {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_SavedIntervalTransitionInfo(Object* object, bool abFreeMemory)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedIntervalTransitionInfo

// @f4 0x141645050  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_SavedLayerData {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_SavedLayerData(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_SavedLayerData

// @f4 0x1416450d0  bscore/BSTObjectArena.h:72
struct Chunk
{
    char items[0x200];
    Chunk* next;      // 0x200
};

void* BSTObjectArenaScrapAlloc_Allocate(void* self, size_t size);

class Queue
{
public:
    char* BSTObjectArena_Reserve_BSTTuple_BSFixedString();

    char pad00[0x10];
    Chunk** tailLink;     // 0x10
    Chunk* current;       // 0x18
    Chunk* freeList;      // 0x20
    char* writePtr;                 // 0x28
    Chunk* first;         // 0x30
    uint32_t count;                 // 0x38
};

char* Queue::BSTObjectArena_Reserve_BSTTuple_BSFixedString()
{
    if (!current || writePtr == (char*)current + 0x200)
    {
        Chunk* chunk = freeList;
        if (chunk)
            freeList = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
        if (chunk)
        {
            chunk->next = 0;
            *tailLink = chunk;
            tailLink = &chunk->next;
        }
        current = chunk;
        writePtr = (char*)chunk;
        if (!first)
            first = chunk;
    }
    char* item = writePtr;
    ++count;
    writePtr = item + 0x10;
    return item;
}

// @f4 0x1416453a0  bsanimation/BShkbAnimationGraph.cpp:3451
struct Localm3d8;

struct Localm3d8
{
	char pad00[0x3d0];
};

void BShkbAnimationGraph_ctor(void*, unsigned int, unsigned int);
void BShkbAnimationGraph_LoadImpl(void*, unsigned __int64);
void BShkbAnimationGraph_dtor(void*);

void BShkbAnimationGraphLoadScrapper_ScrapLoadDataImpl(void*, unsigned __int64 auiArg1)
{
	Localm3d8 kLocalm3d8;
	BShkbAnimationGraph_ctor(&kLocalm3d8, 0, 0);
	BShkbAnimationGraph_LoadImpl(&kLocalm3d8, auiArg1);
	BShkbAnimationGraph_dtor(&kLocalm3d8);
}

// @f4 0x1416453e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_SetAllocSize {
struct BShkNonTransformController;  // BShkNonTransformController
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkNonTransformControllerPtrArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(BShkNonTransformController*));
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141645420  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_DeferredMove {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbAnimationGraph_DeferredMoveArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 48  /* sizeof(BShkbAnimationGraph::DeferredMove) */);
}
}   // namespace ns_BSTArray_SetAllocSize_DeferredMove

// @f4 0x141645460  bscore/BSTArray.inl:451
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct LoadedBehavior;  // LoadedBehavior

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>
struct LoadedBehaviorArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void LoadedBehaviorArraySmall8::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(LoadedBehavior) */);
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x1416454a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_SavedLookAtModifierBoneData {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_SavedLookAtModifierBoneData

// @f4 0x1416455e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x141645780  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_short_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_short_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2

// @f4 0x1416458d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2

// @f4 0x141645a20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2

// @f4 0x141645b70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10

// @f4 0x141645d10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[136];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141645d10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11

// @f4 0x141645ed0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12

// @f4 0x141646020  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t key;
    uint8_t data[0x50];
    Entry* next;
};


class Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(Entry* entries, uint32_t hash, const Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool Table::InsertEntry(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    if (entries) {
        uint32_t mask = cap - 1;
        Entry* slot = entries + (auiHashValue & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_uint64(&bh, slot->key, 0);
        Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), apEntry, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13

// @f4 0x1416461c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14

// @f4 0x141646360  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_SavedPoseMatchingGenData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SavedPoseMatchingGenData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15

// @f4 0x1416464b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t key;
    uint8_t data[0x20];
    Entry* next;
};


class Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(Entry* entries, uint32_t hash, const Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool Table::InsertEntry(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    if (entries) {
        uint32_t mask = cap - 1;
        Entry* slot = entries + (auiHashValue & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_uint64(&bh, slot->key, 0);
        Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), apEntry, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16

// @f4 0x141646650  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_17 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[152];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141646650
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_17

// @f4 0x141646810  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_18 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[104];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141646810
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_18

// @f4 0x1416469b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2

// @f4 0x141646b00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);

void BSTScatterTableBase_SetAtImpl_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Object2* apArg1, Object* apArg2, void* aValue)
{
    int tmp;
    char tmp2;
    BSCRC32_GenerateCRC_2(&tmp, apArg2->m0, 0);
    int value = tmp;
    if ((BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(apArg1, apArg1->m20, tmp, apArg2, aValue, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(apArg1);
        } while ((BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(apArg1, apArg1->m20, value, apArg2, aValue, &tmp2)) == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x141646b90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2

// @f4 0x141646c20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2

// @f4 0x141646cb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_uint64(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(Container* self, void** aKey, void* aValue)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC_uint64(&hashed, *aKey, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt_BShkbAnimationGraph(self, self->field_d8, hash, aKey, aValue, &result);
    while (!found) {
        BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper(self);
        found = BSTScatterTableKernel_SetAt_BShkbAnimationGraph(self, self->field_d8, hash, aKey, aValue, &result);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2

// @f4 0x141646d40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ClipGeneratorSaveData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ClipGeneratorSaveData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_10

// @f4 0x141646dd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedDirectAtModifierData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedDirectAtModifierData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_11

// @f4 0x141646e60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedLayerGeneratorData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedLayerGeneratorData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_12

// @f4 0x141646ef0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedLookAtModifierData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedLookAtModifierData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_13

// @f4 0x141646f80  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_14

// @f4 0x141647010  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_15

// @f4 0x1416470a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedStateMachineData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedStateMachineData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_16

// @f4 0x141647130  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedSyncClipGenData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_17(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_SavedSyncClipGenData(map);
}

// @f4 0x1416471c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_18 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SavedTweenerModifierData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_18(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SavedTweenerModifierData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_18

// @f4 0x141647250  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_bool {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_bool(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_bool

// @f4 0x141647310  bscore/BSTArray.inl:380
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_LoadedBehavior(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc {
public:
    void* GetData() {
        return local ? localBuf : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 8u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 8u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[8];
    };
};


struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long m_memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = m_memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkReferencedObject* ptr;
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
    }
};

class BSTArraySetSize : public SmallAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141647310
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem* p = static_cast<Elem*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_LoadedBehavior(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_LoadedBehavior(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x141647460  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BShkbUtils {
// src: reasoned name. BSTArray<T, BSScrapArrayAllocator>::resize for a 0xfc-byte element type (the allocator layout
// {scrap heap, data, capacity} and its functor come from RTTI): grows the block when needed (first allocation or
// reallocation keeping the current items), default-constructs any added items and sets the new size.

class ScrapHeap;

struct Item0FC;

struct Item0FCScrapArray : BSScrapArrayAllocator
{
    bool resize(uint32_t newSize);
    void BSTArray_ConstructDefaultItems_SavedLookAtModifierBoneData(uint32_t index, uint32_t count);   // default-constructs items [index, index + count)

    uint32_t size;       // 18
};

bool Item0FCScrapArray::resize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data)
            size = 0;
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            ok = Allocate(aiNewSize, 0xfc);
        else
            ok = Reallocate(aiNewSize, size, 0, 0, 0xfc);
        if (ok)
            BSTArray_ConstructDefaultItems_SavedLookAtModifierBoneData(size, aiNewSize - size);
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_SavedLookAtModifierBoneData(size, aiNewSize - size);
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BShkbUtils

// @f4 0x141647640  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_ClipGeneratorSaveData {
struct ClipGeneratorSaveData
{
    uint8_t unknown000[8];
    uint32_t fClipLocalTime;
};

struct Object
{
    uint8_t unknown000[8];
    ClipGeneratorSaveData inner;
};

void BSFixedString_operator_assign(ClipGeneratorSaveData* inner);

void BSTScatterTableDefaultKVStorage_SetValue_ClipGeneratorSaveData(Object* object, const ClipGeneratorSaveData* aValue)
{
    ClipGeneratorSaveData* nested = &object->inner;
    BSFixedString_operator_assign(nested);
    nested->fClipLocalTime = aValue->fClipLocalTime;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_ClipGeneratorSaveData

// @f4 0x141647700  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedLookAtModifierData {
struct SettingsRecord;

struct SettingsRecordArray
{
    void* allocator;
    SettingsRecord* records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArray_CopyTo_BShkbUtils(const SettingsRecordArray* source, SettingsRecordArray* destination);

struct SavedLookAtModifierData
{
    uint8_t bPrevLookAtTarget;
    uint8_t bTargetOutsideLimitsPrev;
    uint8_t bUseCustomRefPose;
    uint32_t fRefPoseGain;
    uint8_t bSnapToTarget;
    SettingsRecordArray bonesA;
    SettingsRecordArray eyeBonesA;
};

struct SettingsObject
{
    virtual ~SettingsObject();
    SavedLookAtModifierData settings;
    void BSTScatterTableDefaultKVStorage_SetValue_SavedLookAtModifierData(const SavedLookAtModifierData& source);
};

void SettingsObject::BSTScatterTableDefaultKVStorage_SetValue_SavedLookAtModifierData(const SavedLookAtModifierData& aValue)
{
    settings.bPrevLookAtTarget = aValue.bPrevLookAtTarget;
    settings.bTargetOutsideLimitsPrev = aValue.bTargetOutsideLimitsPrev;
    settings.bUseCustomRefPose = aValue.bUseCustomRefPose;
    settings.fRefPoseGain = aValue.fRefPoseGain;
    settings.bSnapToTarget = aValue.bSnapToTarget;
    BSTArray_CopyTo_BShkbUtils(&aValue.bonesA, &settings.bonesA);
    return BSTArray_CopyTo_BShkbUtils(&aValue.eyeBonesA, &settings.eyeBonesA);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedLookAtModifierData

// @f4 0x141647760  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedManualSelectorGeneratorData {
// Copies the shared base part of the record.  src: reasoned name
extern "C" void BSFixedString_operator_assign(void* aDestination, const void* aSource);

// The record body: an 8-byte base followed by three 16-bit fields.
// src: reasoned name
struct SavedManualSelectorGeneratorData
{
    char m_base[0x08];           // +0x00
    unsigned short CurrentGeneratorIndex;  // +0x08
    unsigned short ActiveTransitionInfoArrayIndex;  // +0x0A
    unsigned short NumActiveTransitions;  // +0x0C
};

// The destination record: an 8-byte pad then the body.
// src: reasoned name
struct RecordDestination
{
    char pad0[0x08];
    SavedManualSelectorGeneratorData m_body;  // +0x08
};

// Copies the record body into the destination.
// src: reasoned name
void BSTScatterTableDefaultKVStorage_SetValue_SavedManualSelectorGeneratorData(RecordDestination* self, const SavedManualSelectorGeneratorData* aValue)
{
    SavedManualSelectorGeneratorData* body = &self->m_body;
    BSFixedString_operator_assign(body, aValue);
    body->CurrentGeneratorIndex = aValue->CurrentGeneratorIndex;
    body->ActiveTransitionInfoArrayIndex = aValue->ActiveTransitionInfoArrayIndex;
    body->NumActiveTransitions = aValue->NumActiveTransitions;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedManualSelectorGeneratorData

// @f4 0x1416477c0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedStateMachineData {
struct SavedStateMachineData
{
    uint8_t unknown000[8];
    uint64_t ActiveSubgraphIdentifier;
    uint32_t iActiveStateID;
    uint16_t usActiveTransitionInfoArrayIndex;
    uint16_t usNumActiveTransitions;
    uint16_t usIntervalTransitionInfoArrayIndex;
    uint16_t usNumIntervalTransitions;
};

struct Container
{
    uint8_t unknown000[8];
    SavedStateMachineData object;
};

void BSFixedString_operator_assign(SavedStateMachineData* object);

void BSTScatterTableDefaultKVStorage_SetValue_SavedStateMachineData(Container* container, const SavedStateMachineData* aValue)
{
    SavedStateMachineData* target = &container->object;
    BSFixedString_operator_assign(target);
    target->ActiveSubgraphIdentifier = aValue->ActiveSubgraphIdentifier;
    target->iActiveStateID = aValue->iActiveStateID;
    target->usActiveTransitionInfoArrayIndex = aValue->usActiveTransitionInfoArrayIndex;
    target->usNumActiveTransitions = aValue->usNumActiveTransitions;
    target->usIntervalTransitionInfoArrayIndex = aValue->usIntervalTransitionInfoArrayIndex;
    target->usNumIntervalTransitions = aValue->usNumIntervalTransitions;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_SavedStateMachineData

// @f4 0x141647990  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_ClipGeneratorSaveData {
struct ClipGeneratorSaveData
{
    uint8_t unknown000[8];
    uint32_t fClipLocalTime;
};

struct Object
{
    uint8_t unknown000[8];
    ClipGeneratorSaveData inner;
};

void BSFixedString_operator_assign(ClipGeneratorSaveData* inner);

void BSTScatterTableEntry_SetValue_ClipGeneratorSaveData(Object* object, const ClipGeneratorSaveData* aValue)
{
    ClipGeneratorSaveData* nested = &object->inner;
    BSFixedString_operator_assign(nested);
    nested->fClipLocalTime = aValue->fClipLocalTime;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_ClipGeneratorSaveData

// @f4 0x141647a50  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_SavedLookAtModifierData {
struct SavedLookAtModifierData;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct SavedLookAtModifierData
{
	unsigned char bPrevLookAtTarget;
	unsigned char bTargetOutsideLimitsPrev;
	unsigned char bUseCustomRefPose;
	char pad03[0x1];
	unsigned int fRefPoseGain;
	unsigned char bSnapToTarget;
	char pad09[0x7];
	Member10_Arg1 bonesA;
	Member30_Arg1 eyeBonesA;
};

struct Member18_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned char u10;
	char pad11[0x7];
	Member18_Object k18;
	Member38_Object k38;
};

void BSTArray_CopyTo_BShkbUtils(void*, void*);

void BSTScatterTableEntry_SetValue_SavedLookAtModifierData(Object* apThis, SavedLookAtModifierData* aValue)
{
	apThis->u8 = (unsigned char)aValue->bPrevLookAtTarget;
	apThis->u9 = (unsigned char)aValue->bTargetOutsideLimitsPrev;
	apThis->ua = (unsigned char)aValue->bUseCustomRefPose;
	apThis->uc = aValue->fRefPoseGain;
	apThis->u10 = (unsigned char)aValue->bSnapToTarget;
	BSTArray_CopyTo_BShkbUtils(&aValue->bonesA, &apThis->k18);
	BSTArray_CopyTo_BShkbUtils(&aValue->eyeBonesA, &apThis->k38);
}
}   // namespace ns_BSTScatterTableEntry_SetValue_SavedLookAtModifierData

// @f4 0x141647ab0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_SavedManualSelectorGeneratorData {

struct SavedManualSelectorGeneratorData {
    BSFixedString CurrentGeneratorName;      // 0x00
    uint16_t CurrentGeneratorIndex;                 // 0x08
    uint16_t ActiveTransitionInfoArrayIndex;                // 0x0a
    uint16_t NumActiveTransitions;                 // 0x0c
};

struct Owner {
    char pad00[8];
    SavedManualSelectorGeneratorData settings;    // 0x08
};

BSFixedString* BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src) throw();

void BSTScatterTableEntry_SetValue_SavedManualSelectorGeneratorData(Owner* self, const SavedManualSelectorGeneratorData* aValue)
{
    SavedManualSelectorGeneratorData* dst = &self->settings;
    BSFixedString_operator_assign(&dst->CurrentGeneratorName, &aValue->CurrentGeneratorName);
    dst->CurrentGeneratorIndex = aValue->CurrentGeneratorIndex;
    dst->ActiveTransitionInfoArrayIndex = aValue->ActiveTransitionInfoArrayIndex;
    dst->NumActiveTransitions = aValue->NumActiveTransitions;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_SavedManualSelectorGeneratorData

// @f4 0x141647b10  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_SavedStateMachineData {
struct SavedStateMachineData
{
    uint8_t unknown000[8];
    uint64_t ActiveSubgraphIdentifier;
    uint32_t iActiveStateID;
    uint16_t usActiveTransitionInfoArrayIndex;
    uint16_t usNumActiveTransitions;
    uint16_t usIntervalTransitionInfoArrayIndex;
    uint16_t usNumIntervalTransitions;
};

struct Container
{
    uint8_t unknown000[8];
    SavedStateMachineData object;
};

void BSFixedString_operator_assign(SavedStateMachineData* object);

void BSTScatterTableEntry_SetValue_SavedStateMachineData(Container* container, const SavedStateMachineData* aValue)
{
    SavedStateMachineData* target = &container->object;
    BSFixedString_operator_assign(target);
    target->ActiveSubgraphIdentifier = aValue->ActiveSubgraphIdentifier;
    target->iActiveStateID = aValue->iActiveStateID;
    target->usActiveTransitionInfoArrayIndex = aValue->usActiveTransitionInfoArrayIndex;
    target->usNumActiveTransitions = aValue->usNumActiveTransitions;
    target->usIntervalTransitionInfoArrayIndex = aValue->usIntervalTransitionInfoArrayIndex;
    target->usNumIntervalTransitions = aValue->usNumIntervalTransitions;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_SavedStateMachineData

// @f4 0x141647ce0  bsanimation/BShkbAnimationGraph.cpp:443
namespace ns_SynchronizedClipNameVisitor_Visit {
class hkbNode;
namespace BShkbUtils {
class GraphTraverser;
}
uint64_t SynchronizedClipNameVisitor_Visit(int64_t a1,uint8_t *a2);
namespace BShkbUtils {
class GraphTraverser {
public:
    hkbNode * Next();
};
}

bool BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint8_t *, uint8_t *, uint8_t *);
void BSTBTreePolicy_dtor_hkbNode(uint8_t *);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(uint8_t *);
uint8_t BShkbUtils_GraphTraverser_ctor(uint8_t *, int, uint8_t *);

uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint64_t SynchronizedClipNameVisitor_Visit(int64_t self,uint8_t *apNode)
{
    uint32_t v1;
    int64_t *v2;
    int64_t *v3;
    int64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    char *v7;
    int64_t v8;
    uint64_t v9;
    uint8_t home_8[8];
    uint8_t traverser[0x70];

    if ((((*(uint32_t *)(self + 0x10) & 1) == 0) || (*(int64_t *)(self + 8) == 0)) || (v8 = *(int64_t *)(*(int64_t *)(self + 8) + 0x80), v8 == 0)) {
        BShkbUtils_GraphTraverser_ctor(traverser,*(uint32_t *)(self + 0x10),apNode);
        v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(traverser))->Next()));
        while (v6 != (uint8_t *)0x0) {
            if ((v6[0x43] == (uint8_t)0x13) && ((char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe) != (char *)0x0)) {
                v5 = (uint8_t *) BSFixedString_ctor_char(home_8, (char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe));
                BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator((uint8_t *)(*(int64_t *)(self + 0x18) + 8),v5,v5);
                BSFixedString_dtor(home_8);
            }
            v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(traverser))->Next()));
        }
        BSTBTreePolicy_dtor_hkbNode(traverser + 0x40);
        BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor (traverser);
    }
    else {
        v2 = *(int64_t **)(v8 + 0xe0);
        v1 = *(uint32_t *)(v2 + 1);
        if (v1 != 0) {
            v9 = (uint64_t)v1;
            v8 = 0;
            do {
                v3 = *(int64_t **)(v8 + *v2);
                if (((v3 != (int64_t *)0x0) && (v4 = *v3, v4 != 0)) && ((*(char *)(v4 + 0x43) == '\x13' && (v7 = (char *)(*(uint64_t *)(v4 + 0x38) & 0xfffffffffffffffe), v7 != (char *)0x0)))) {
                    v5 = (uint8_t *)BSFixedString_ctor_char(home_8,v7);
                    BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator((uint8_t *)(*(int64_t *)(self + 0x18) + 8),v5,v5);
                    BSFixedString_dtor(home_8);
                }
                v8 = v8 + 8;
                v9 = v9 - 1;
            } while (v9 != 0);
        }
    }
    return BSAnimGraphVisit::Stop;
}
}   // namespace ns_SynchronizedClipNameVisitor_Visit

// @f4 0x141647e40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

template <class T>
struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

template struct hkArray<int>;
}   // namespace ns_hkArrayBase_float_clearAndDeallocate_BShkbAnimationGraph

// @f4 0x141647ea0  Havok/common/base/container/array/hkarray.inl:169
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_hkbAnimationBindingWithTriggers_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}

// @f4 0x141647f00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clearAndDeallocate {
// _clearAndDeallocate: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.



// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clearAndDeallocate

// @f4 0x141647fd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeleton_Partition_clearAndDeallocate {

namespace hkaSkeleton
{
	struct Partition
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};
}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaSkeleton::Partition>;
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_clearAndDeallocate

// @f4 0x141648060  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clearAndDeallocate {




// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hkbAssetBundle>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clearAndDeallocate

// @f4 0x141648130  Havok/common/base/container/array/hkarray.inl:169
// The allocator-like interface whose release slot frees a block.
struct BlockReleaseTarget {
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void release(void* data, uint32_t bytes) = 0;
};

// A block with a data pointer and a count whose high bit marks it released.
struct OwnedBlock {
    void* data;
    int field08;
    int count;
};

void hkArrayBase_hkQsTransformf_clearAndDeallocate(OwnedBlock* block, BlockReleaseTarget* target)
{
    block->field08 = 0;
    int count = block->count;
    if (count >= 0) {
        target->release(block->data, (count & 0x3fffffff) * 48);
    }
    block->data = nullptr;
    block->count = (int)0x80000000;
}

// @f4 0x141648180  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkStringPtr_clearAndDeallocate {
extern "C" void hkStringPtr_dtor(void* element);

// The allocator interface used to free the block.  src: reasoned name
struct AllocatorVtable
{
    void* m_auSlots00[4];                                     // 0x00..0x1f
    void (*m_vfunc20)(void* self, void* data, uint32_t bytes);  // 0x20
};

// src: reasoned name
struct hkMemoryAllocator
{
    AllocatorVtable* m_pVtable;  // 0x00
};

// One 8-byte element.  src: reasoned name
struct hkStringPtr
{
    uint64_t m_stringAndFlag;
};

// src: reasoned name — an array that owns its elements and block.
struct Container
{
    hkStringPtr* m_pData;      // 0x00
    int32_t m_iSize;       // 0x08
    uint32_t m_uCapacity;  // 0x0c
};

// src: reasoned name — destroys every element and frees the block.
void hkArrayBase_hkStringPtr_clearAndDeallocate(Container* self, hkMemoryAllocator* alloc)
{
    hkStringPtr* data = self->m_pData;
    for (int32_t i = self->m_iSize - 1; i >= 0; --i)
        hkStringPtr_dtor(&data[i]);

    uint32_t capacity = self->m_uCapacity;
    self->m_iSize = 0;
    if ((int32_t)capacity >= 0)
    {
        uint32_t bytes = (capacity & 0x3fffffff) * 8;
        alloc->m_pVtable->m_vfunc20(alloc, self->m_pData, bytes);
    }

    self->m_pData = NULL;
    self->m_uCapacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkStringPtr_clearAndDeallocate

// @f4 0x141648210  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaBone_clearAndDeallocate {


class hkaBone
{
public:
    hkStringPtr m_name;
    bool m_lockTranslation;
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141648210
template <>
void hkArrayBase<hkaBone>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkaBone* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkaBone();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkaBone));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkaBone_clearAndDeallocate

// @f4 0x1416482a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve {
// src: reasoned (a growth result: the new block, or empty)
struct Block
{
    Block() : data(0) {}
    uint32_t data;
};

Block hkArrayUtil_reserve(void* allocator, void* array, int32_t capacity, int32_t itemSize);

// src: reasoned (a small array with a 30-bit capacity at 0x0C)
struct Array
{
    Block hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve(void* allocator, int32_t wanted);

    void*    data;
    uint32_t size;
    uint32_t capacityAndFlags; // 0x0C
};

// Grows the 16-byte-element array to at least the wanted capacity (doubling where that is more); empty when it is big enough.
Block Array::hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve(void* alloc, int32_t n)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int32_t doubled = capacity * 2;
        if (n < doubled)
            n = doubled;
        return hkArrayUtil_reserve(alloc, this, n, 0x10);
    }
    return Block();
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_reserve

// @f4 0x1416482f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeleton_Partition_reserve {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_reserve

// @f4 0x141648340  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkStringPtr_reserve {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t hkArrayBase_hkStringPtr_reserve(uint64_t arg1, uint64_t arg2, uint64_t alloc, uint64_t n)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(n)))) {
        hkArrayUtil_reserve(arg2, alloc, arg1, (static_cast<int32_t>(static_cast<uint32_t>(n)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(n), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArrayBase_hkStringPtr_reserve

// @f4 0x141648390  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaBone_reserve {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_hkaBone_reserve

// @f4 0x1416486a0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_short {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_short();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_short() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_short

// @f4 0x141648710  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_SavedDirectAtModifierData {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_SavedDirectAtModifierData(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_SavedDirectAtModifierData(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_SavedDirectAtModifierData

// @f4 0x141648780  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_SavedLayerGeneratorData {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_SavedLayerGeneratorData();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_SavedLayerGeneratorData() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_SavedLayerGeneratorData

// @f4 0x1416487f0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_SavedManualSelectorGeneratorData {
struct Page {
    uint64_t items[0x60];
    Page* next;
};

struct Iter {
    uint64_t* cur;
    Page* page;
    Iter(uint64_t* c, Page* p) : cur(c), page(p) {}
};

struct ChunkQ {
    uint64_t alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x60 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
Iter ChunkQ::Begin() const {
    return (headPtr == tailEnd)
        ? Iter(EndPtr(), NULL)
        : Iter(head ? headPtr : NULL, head);
}
}   // namespace ns_BSTObjectArena_begin_SavedManualSelectorGeneratorData

// @f4 0x141648860  bscore/BSTObjectArena.h:555
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1416488d0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_SavedLayerData {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_SavedLayerData();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_SavedLayerData() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_SavedLayerData

// @f4 0x141648ae0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clear {




// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkaSkeleton::LocalFrameOnBone>::clear()
{
    hkaSkeleton::LocalFrameOnBone* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_clear

// @f4 0x141648b90  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaSkeleton_Partition_clear {
struct hkStringPtr {
    unsigned char m_storage[16];
    ~hkStringPtr();
};

struct hkArrayBasePartition {
    hkStringPtr* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayBase_hkaSkeleton_Partition_clear(hkArrayBasePartition* self) {
    hkStringPtr* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i) {
        data[i].~hkStringPtr();
    }
    self->m_size = 0;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_clear

// @f4 0x141648be0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clear {




// src: RTTI (class key)
class hkbAssetBundle : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hkbAssetBundle>>::clear()
{
    hkRefPtr<hkbAssetBundle>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hkbAssetBundle>();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkbAssetBundle_clear

// @f4 0x141648ca0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkStringPtr_clear {
void hkStringPtr_dtor(void* p) throw();

struct PtrArr {
    void** data;
    int count;
    void hkArrayBase_hkStringPtr_clear() throw();
};

void PtrArr::hkArrayBase_hkStringPtr_clear() throw()
{
    void** base = data;
    for (int i = count - 1; i >= 0; --i)
        hkStringPtr_dtor(&base[i]);
    count = 0;
}
}   // namespace ns_hkArrayBase_hkStringPtr_clear

// @f4 0x141648cf0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaBone_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141648cf0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    uint64_t unk08;
};


template void hkArrayBase<hkaBone>::clear();
}   // namespace ns_hkArrayBase_hkaBone_clear

// @f4 0x141648d60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_short_hkContainerHeapAllocator_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141648dc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_BShkbAnimationGraph {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_float_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_clearAndDeallocate_BShkbAnimationGraph

// @f4 0x141648e20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkbAnimationBindingWithTriggers();
};

void BufferStub::hkArray_clearAndDeallocate_hkbAnimationBindingWithTriggers()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator

// @f4 0x141648e80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_LocalFrameOnBone {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


struct LocalFrameOnBone
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    LocalFrameOnBone* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkaSkeleton(EntryArray* array)
{
    LocalFrameOnBone* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_LocalFrameOnBone

// @f4 0x141648fd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbAssetBundle {
// An object whose reference count lives in the low half of the word at +8.
struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct hkMemoryAllocator {
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray {
    hkReferencedObject** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_clearAndDeallocate_hkbAssetBundle(PointerArray* array)
{
    hkReferencedObject** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        hkReferencedObject*& slot = items[i];
        hkReferencedObject* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbAssetBundle

// @f4 0x1416490a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141649100  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, uint32_t numBytes);     // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
	void* m_stringAndFlag;
};

void hkStringPtr_dtor(hkStringPtr* element) throw();

struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

	hkStringPtr* m_data;      // 0x00
	int m_size;                     // 0x08
	int m_capacityAndFlags;         // 0x0c

	void hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate();
};

void hkArray::hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate()
{
	hkStringPtr* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		hkStringPtr_dtor(&data[i]);
	int flags = m_capacityAndFlags;
	m_size = 0;
	if (flags >= 0)
	{
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.Free(m_data, (flags & CAPACITY_MASK) * sizeof(hkStringPtr));
	}
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141649290  Havok/common/base/container/array/hkarray.inl:99
// Copies count floats from source to destination.
void hkArrayBase_float_copy(float* destination, const float* source, int count)
{
    for (int i = 0; i < count; ++i)
        destination[i] = source[i];
}

// @f4 0x141649330  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy {
class hkLocalFrame
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct LocalFrameOnBone
{
    hkLocalFrame* ptr;
    uint16_t value;

    LocalFrameOnBone& operator=(const LocalFrameOnBone& other) throw()
    {
        hkLocalFrame* p = other.ptr;
        if (p)
            p->AddRef();
        hkLocalFrame* old = ptr;
        if (old)
            old->Release();
        ptr = other.ptr;
        value = other.value;
        return *this;
    }
};

void hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy(LocalFrameOnBone* dst, LocalFrameOnBone* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy

// @f4 0x141649400  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkaSkeleton_Partition_copy {
// Copy the reference member.
void hkStringPtr_operator_assign(void** destination, void* const* source);

// A 16-byte element: a reference member, then two 16-bit values.
struct Partition {
    Partition& operator=(const Partition& other)
    {
        hkStringPtr_operator_assign(&m_name, &other.m_name);
        first = other.first;
        second = other.second;
        return *this;
    }

    void* m_name;  // 00
    uint16_t first;   // 08
    uint16_t second;  // 0A
    char pad0c[4];
};

// Copy `count` elements from `source` to `destination` (hkArrayUtil-style element copy).
void hkArrayBase_hkaSkeleton_Partition_copy(Partition* dst, const Partition* src, int32_t n)
{
    for (int32_t i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_copy

// @f4 0x1416494b0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkStringPtr_copy {
struct hkStringPtr
{
    char data[8];
};

void hkStringPtr_operator_assign(hkStringPtr* dst, const hkStringPtr* src);

void hkArrayBase_hkStringPtr_copy(hkStringPtr* dst, const hkStringPtr* src, int n)
{
    for (int i = 0; i < n; ++i)
        hkStringPtr_operator_assign(&dst[i], &src[i]);
}
}   // namespace ns_hkArrayBase_hkStringPtr_copy

// @f4 0x141649500  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkaBone_copy {
struct hkStringPtr
{
    char data[8];
};

void hkStringPtr_operator_assign(hkStringPtr* dst, const hkStringPtr* src);

struct hkaBone
{
    hkStringPtr m_name;      // 0x00
    uint8_t m_lockTranslation;                   // 0x08
    char pad09[7];

    hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other)
        {
            hkStringPtr_operator_assign(&m_name, &other.m_name);
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};

void hkArrayBase_hkaBone_copy(hkaBone* dst, const hkaBone* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}
}   // namespace ns_hkArrayBase_hkaBone_copy

// @f4 0x141649570  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_short_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141649570
template <>
hkArrayBase<short>& hkArrayBase<short>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<short>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<short>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<short>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_short_copyFromArray

// @f4 0x141649620  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_float_copyFromArray {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Allocate(int32_t* size);
    virtual void Free(void* data, uint32_t size);
};

struct IntArray {
    float* data;
    int32_t size;
    int32_t capacity;
};

IntArray* hkArrayBase_float_copyFromArray(IntArray* self, hkMemoryAllocator* alloc, const IntArray* a)
{
    int32_t capacity = self->capacity;
    if ((capacity & 0x3fffffff) < a->size) {
        if (capacity >= 0)
            alloc->Free(self->data, (capacity & 0x3fffffff) * 4);
        int32_t bytes = a->size * 4;
        self->data = (float*)alloc->Allocate(&bytes);
        self->capacity = bytes / 4;
    }
    int32_t n = a->size;
    self->size = n;
    float* from = a->data;
    float* dest = self->data;
    for (int32_t i = 0; i < n; ++i)
        dest[i] = from[i];
    return self;
}
}   // namespace ns_hkArrayBase_float_copyFromArray

// @f4 0x141649720  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copyFromArray {






namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkaSkeleton {
public:
    struct LocalFrameOnBone {
        hkRefPtr<hkReferencedObject> m_localFrame;
        int16_t m_boneIndex;
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other);
    };
};

// src: PC_PDB_2019 0x141649720
template <>
hkArrayBase<hkaSkeleton::LocalFrameOnBone>&
hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkaSkeleton::LocalFrameOnBone>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkaSkeleton::LocalFrameOnBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copyFromArray

// @f4 0x141649a10  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkQsTransformf_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};




template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkQsTransformf>& hkArrayBase<hkQsTransformf>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkQsTransformf>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkQsTransformf)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkQsTransformf));
        m_data = static_cast<hkQsTransformf*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkQsTransformf));
    }
    int n = a.m_size;
    m_size = n;
    hkQsTransformf* dst = m_data;
    const hkQsTransformf* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_copyFromArray

// @f4 0x14164a090  Havok/common/base/container/queue/hkqueue.inl:154
namespace ns_hkQueue_hkbEvent_enqueue {
// src: PC_PDB_2019 0x14164a090


struct hkbNode;


template <typename T>
class hkQueue {
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;

    void setCapacity(int capacity);
};

void hkQueue_hkbEvent_enqueue(hkQueue<hkbEvent>* queue, hkbEvent const& element)
{
    if (queue->m_elementsInUse >= queue->m_capacity) {
        if (queue->m_capacity == 0) {
            queue->setCapacity(8);
        } else {
            queue->setCapacity(queue->m_capacity * 2);
        }
    }
    if (queue->m_tail == queue->m_capacity) {
        queue->m_tail = 0;
    }
    queue->m_data[queue->m_tail] = element;
    ++queue->m_tail;
    ++queue->m_elementsInUse;
}
}   // namespace ns_hkQueue_hkbEvent_enqueue

// @f4 0x14164a260  bsanimation/BShkbAnimationGraph.cpp:279
void hkStringBuf_operator_assign_char(void*, const char*);

void hkBSFinishGraphPhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Graph Finish Physics Step");
}

// @f4 0x14164a270  Havok/behavior/behavior/generator/hkbGeneratorOutput.inl:340
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Tracks
{
    uint8_t unknown000[0x4];
    int32_t unknown004;
    uint8_t unknown008[0x2a];
    int16_t unknown032;
    uint8_t unknown034[0x8];
    uint8_t unknown03c;
};

struct hkbGeneratorOutput
{
    Tracks* m_tracks;
    bool m_deleteTracks;
};

int hkbGeneratorOutput_getNumBoneWeights(const hkbGeneratorOutput* object)
{
    Tracks* tracks = object->m_tracks;
    if (tracks->unknown004 > 2)
    {
        if ((tracks->unknown03c & 0x10) == 0)
            return tracks->unknown032 + 1;
    }
    return 0;
}

// @f4 0x14164a290  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.inl:10
namespace ns_hkbRagdollInterface_getNumBones {
struct hkbRagdollInterface;
struct Object2;

struct hkbRagdollInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual void getRigidBodyOfBone();
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual Object2* getSkeleton();
    int getNumBones();
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned short m30; // +0x30
};


int hkbRagdollInterface::getNumBones()
{
    return getSkeleton()->m30;
}
}   // namespace ns_hkbRagdollInterface_getNumBones

// @f4 0x14164a500  bsanimation/BShkbAnimationGraph.cpp:270
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et[];

void BShkbAnimationGraph_AfterWholePhysicsUpdate(void* first, void* buffer, void* second);

struct ProfileEvent
{
    const char* name;
    uint32_t time;
    uint32_t unk0c;
};

struct ProfileData
{
    uint64_t unk00;
    ProfileEvent* current;
    uint64_t unk10;
    ProfileEvent* end;
};

static inline void PushEvent(ProfileData* data, const char* name)
{
    ProfileEvent* event = data->current;
    if (event < data->end)
    {
        event->name = name;
        event->time = (uint32_t)__rdtsc();
        data->current = event + 1;
    }
}

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

void hkBSFinishGraphPhysicsUpdateTask_process(Context* context)
{
    uint8_t scratch[0x8000];
    uint8_t* aligned = (uint8_t*)(((uintptr_t)scratch + 15) & ~(uintptr_t)15);

    ProfileData* data = (ProfileData*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent(data, "TthkBSFinishGraphPhysicsStepTask");

    BShkbAnimationGraph_AfterWholePhysicsUpdate(context->unk10, aligned, context->unk18);

    data = (ProfileData*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent(data, str_Et);
}

// @f4 0x14164a5c0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:613
uint64_t hkbBehaviorGraph_updateActiveNodes(uint64_t, uint64_t, uint32_t);
uint64_t hkbBehaviorGraph_updateSyncOnActiveNodes(uint64_t, uint64_t);

void hkbBehaviorGraph_publicUpdateActiveNodes(uint64_t self, uint64_t arContext)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1ac);
    if (value1 == 0) {
        return;
    }
    hkbBehaviorGraph_updateActiveNodes(self, arContext, 0);
    hkbBehaviorGraph_updateSyncOnActiveNodes(self, arContext);
    return;
}

// @f4 0x14164a600  Havok/common/base/container/queue/hkqueue.inl:84
namespace ns_hkQueue_hkbEvent_releaseMemory {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void BlockFree(void* memory, int bytes);
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* heap;
};

struct hkbEvent { char b[24]; };

struct Array {
    hkbEvent* data;
    int size;
};

void hkQueue_hkbEvent_releaseMemory(Array* self) {
    int n = self->size;
    if (n != 0) {
        hkbEvent* data = self->data;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(data, n * 24);
    }
}
}   // namespace ns_hkQueue_hkbEvent_releaseMemory

// @f4 0x14164a650  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkaSkeleton
{
public:
    virtual ~hkaSkeleton();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount(hkaSkeleton** slot, hkaSkeleton* e)
{
    hkaSkeleton* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount

// @f4 0x14164a6c0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkaSkeletonMapper
{
public:
    virtual ~hkaSkeletonMapper();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaSkeletonMapper_setAndDontIncrementRefCount(hkaSkeletonMapper** slot, hkaSkeletonMapper* object)
{
    hkaSkeletonMapper* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a730  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbCharacterSetup
{
public:
    virtual ~hkbCharacterSetup();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount(hkbCharacterSetup** slot, hkbCharacterSetup* object)
{
    hkbCharacterSetup* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a7a0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkTask
{
public:
    virtual ~hkTask();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkTask_setAndDontIncrementRefCount(hkTask** slot, hkTask* object)
{
    hkTask* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a810  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbAnimationBindingSet
{
public:
    virtual ~hkbAnimationBindingSet();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbAnimationBindingSet_setAndDontIncrementRefCount(hkbAnimationBindingSet** slot, hkbAnimationBindingSet* object)
{
    hkbAnimationBindingSet* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a880  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbBehaviorGraph_setAndDontIncrementRefCount(hkbBehaviorGraph** slot, hkbBehaviorGraph* object)
{
    hkbBehaviorGraph* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a8f0  Havok/common/base/types/hkrefptr.inl:139
struct ReferencedResource
{
    virtual void Destroy();
    virtual void* GetClass() const;
    virtual void CalculateStatistics() const;
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct Counts
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct Bits
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    };

    ReferenceState state;

    void Release()
    {
        ReferenceState before;
        ReferenceState after;
        do
        {
            before.word = state.word;
            after.word = before.word;
            --after.bits.references;
        } while (_InterlockedCompareExchange(&state.word, after.word, before.word) != before.word);

        if (!after.counts.references)
            DeleteThis();
    }
};

struct ResourceReference
{
    ReferencedResource* resource;
};

void hkRefPtr_hkbEventPayload_setAndDontIncrementRefCount(ResourceReference* reference, ReferencedResource* replacement)
{
    ReferencedResource* previous = reference->resource;
    if (previous && previous != replacement && previous->state.counts.allocationSize)
        previous->Release();
    reference->resource = replacement;
}

// @f4 0x14164a960  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbSymbolIdMap_setAndDontIncrementRefCount(hkbSymbolIdMap** slot, hkbSymbolIdMap* object)
{
    hkbSymbolIdMap* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x14164a9d0  Havok/common/base/container/queue/hkqueue.inl:94
namespace ns_hkQueue_hkbEvent_setCapacity {
class hkbNode;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* ptr, int bytes);
};

struct ThreadContext {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

struct RingBuffer {
    hkbEvent* entries;
    int capacity;
    int start;
    int end;
    int count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

const int EntrySize = 24;

void hkString_memCpy(void* dest, void* src, int bytes);

static inline void* Allocate(int bytes)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return context->allocator->blockAlloc(bytes);
}

static inline void Deallocate(void* ptr, int bytes)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    context->allocator->blockFree(ptr, bytes);
}

void hkQueue_hkbEvent_setCapacity(RingBuffer* buffer, int n)
{
    int capacity = buffer->capacity;
    int newCapacity = n;
    if (capacity >= n)
        return;
    if (capacity * 2 >= n)
        newCapacity = capacity * 2;

    void* newData = Allocate(newCapacity * EntrySize);
    if (newData) {
        hkbEvent* oldData = buffer->entries;
        if (oldData) {
            int count = buffer->count;
            if (count) {
                int end = buffer->end;
                int start = buffer->start;
                if (end <= start) {
                    int first = buffer->capacity - start;
                    hkString_memCpy(newData, oldData + start, first * EntrySize);
                    hkString_memCpy((hkbEvent*)newData + first, buffer->entries, end * EntrySize);
                } else {
                    hkString_memCpy(newData, oldData + start, count * EntrySize);
                }
            }
            buffer->start = 0;
            buffer->end = buffer->count;
        }
    }

    int oldCapacity = buffer->capacity;
    if (oldCapacity)
        Deallocate(buffer->entries, oldCapacity * EntrySize);

    buffer->entries = (hkbEvent*)newData;
    buffer->capacity = newCapacity;
}
}   // namespace ns_hkQueue_hkbEvent_setCapacity

// @f4 0x14164aca0  Havok/behavior/behavior/character/hkbCharacter.inl:106

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x88.  src: reasoned
struct HavokReferenceOwner {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x88];
    LocalHkRefPtr object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}

// @f4 0x142ae00c0  bsanimation/BShkbAnimationGraph.cpp:598
namespace ns_init_BShkbAnimationGraph_GraphTypeName {
class BSFixedString;
extern BSFixedString BShkbAnimationGraph_GraphTypeName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BShkbAnimationGraph_GraphTypeName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "BShkbAnimationGraph" string literal.
void InitializeBShkbAnimationGraphFixedString()
{
    BSFixedString_ctor_char(&BShkbAnimationGraph_GraphTypeName, "BShkbAnimationGraph");
    atexit_atonexit(atexit_BShkbAnimationGraph_GraphTypeName);
}
}   // namespace ns_init_BShkbAnimationGraph_GraphTypeName

// @f4 0x142ae0100  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BShkbAnimationGraph[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbAnimationGraph()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BShkbAnimationGraph, 0);
}

// @f4 0x142ae0110  bsanimation/BShkbAnimationGraph.cpp:112
namespace ns_init_NoMoreVariablesNameSC {
class BSFixedString;

extern BSFixedString NoMoreVariablesNameSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_NoMoreVariablesNameSC();
extern int atexit_atonexit(void (*cleanup)());

void init_NoMoreVariablesNameSC()
{
    BSFixedString_ctor_char(&NoMoreVariablesNameSC, "$-NoMoreVariables-$");
    atexit_atonexit(atexit_NoMoreVariablesNameSC);
}
}   // namespace ns_init_NoMoreVariablesNameSC

// @f4 0x142ae0140  bsanimation/BShkbAnimationGraph.cpp:111
namespace ns_init_StateIDVariableNameSC {
class BSFixedString;
extern BSFixedString StateIDVariableNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_StateIDVariableNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "iState" string literal.
void InitializeIStateFixedString()
{
    BSFixedString_ctor_char(&StateIDVariableNameSC, "iState");
    atexit_atonexit(atexit_StateIDVariableNameSC);
}
}   // namespace ns_init_StateIDVariableNameSC

// @f4 0x142ae0170  bsanimation/BShkbAnimationGraph.cpp:93
namespace ns_init_bAlwaysSaveAllInfoS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAlwaysSaveAllInfoS;   // INISetting "bAlwaysSaveAllInfo:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAlwaysSaveAllInfoS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAlwaysSaveAllInfo:Animation": registers it with the INISettingCollection.
// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at bAlwaysSaveAllInfoS)
void InitINISetting_bAlwaysSaveAllInfo_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAlwaysSaveAllInfoS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAlwaysSaveAllInfoS);
}
}   // namespace ns_init_bAlwaysSaveAllInfoS

// @f4 0x142ae01d0  bsanimation/BShkbAnimationGraph.cpp:182
namespace ns_init_bDrawAnimPoseInVDB {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawAnimPoseInVDB;   // INISetting "bDrawAnimPoseInVDB:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawAnimPoseInVDB();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawAnimPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at bDrawAnimPoseInVDB)
void InitINISetting_bDrawAnimPoseInVDB_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawAnimPoseInVDB);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDrawAnimPoseInVDB);
}
}   // namespace ns_init_bDrawAnimPoseInVDB

// @f4 0x142ae0230  bsanimation/BShkbAnimationGraph.cpp:185
namespace ns_init_bDrawRagdollPoseInVDB {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDrawRagdollPoseInVDB;   // INISetting "bDrawRagdollPoseInVDB:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDrawRagdollPoseInVDB();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawRagdollPoseInVDB:Animation": registers it with the INISettingCollection.
// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at bDrawRagdollPoseInVDB)
void InitINISetting_bDrawRagdollPoseInVDB_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDrawRagdollPoseInVDB);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDrawRagdollPoseInVDB);
}
}   // namespace ns_init_bDrawRagdollPoseInVDB

// @f4 0x142ae0290  bsanimation/BShkbAnimationGraph.cpp:179
namespace ns_init_bDriveRagdollWithGraphS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDriveRagdollWithGraphS;   // INISetting "bDriveRagdollWithGraph:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDriveRagdollWithGraphS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDriveRagdollWithGraph:Animation": registers it with the INISettingCollection.
// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at bDriveRagdollWithGraphS)
void InitINISetting_bDriveRagdollWithGraph_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDriveRagdollWithGraphS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDriveRagdollWithGraphS);
}
}   // namespace ns_init_bDriveRagdollWithGraphS

// @f4 0x142ae02f0  bsanimation/BShkbAnimationGraph.cpp:173


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFootIKS;   // INISetting "bFootIK:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFootIKS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFootIK:Animation": registers it with the INISettingCollection.
// src: STRING "bFootIK:Animation" (the key of the setting at bFootIKS)
void InitINISetting_bFootIK_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFootIKS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFootIKS);
}

// @f4 0x142ae0350  bsanimation/BShkbAnimationGraph.cpp:176
namespace ns_init_bHandIKS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bHandIKS;   // INISetting "bHandIK:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bHandIKS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHandIK:Animation": registers it with the INISettingCollection.
// src: STRING "bHandIK:Animation" (the key of the setting at bHandIKS)
void InitINISetting_bHandIK_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bHandIKS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bHandIKS);
}
}   // namespace ns_init_bHandIKS

// @f4 0x142ae05e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph {
extern float fHk2BSScaleSC_BShkbAnimationGraph;
extern float fBS2HkScaleSC_BShkbAnimationGraph;

void init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph()
{
    fBS2HkScaleSC_BShkbAnimationGraph = 1.0f / fHk2BSScaleSC_BShkbAnimationGraph;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BShkbAnimationGraph

// @f4 0x142ae0670  bsanimation/BShkbAnimationGraph.cpp:3836
namespace ns_init_fminDynamicMotionLinVelSqrSC {
extern __m128 minDynamicMotionLinVelSC;
extern float fminDynamicMotionLinVelSqrSC;

// Stores the squared length of the xyz part of the vector at 0x145b02e60.
void init_fminDynamicMotionLinVelSqrSC()
{
    __m128 v = minDynamicMotionLinVelSC;
    v = _mm_mul_ps(v, v);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(v, v, 0x55), _mm_shuffle_ps(v, v, 0));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(v, v, 0xAA));
    _mm_store_ss(&fminDynamicMotionLinVelSqrSC, sum);
}
}   // namespace ns_init_fminDynamicMotionLinVelSqrSC

// @f4 0x142ae06a0  bsanimation/BShkbAnimationGraph.cpp:3835
namespace ns_init_minDynamicMotionLinVelSC {
extern __m128 xmm_000000003f0000000000000000000000;
extern __m128 minDynamicMotionLinVelSC;

// src: REASONED; Copies the static scalar value.
void init_minDynamicMotionLinVelSC() {
    minDynamicMotionLinVelSC = xmm_000000003f0000000000000000000000;
}
}   // namespace ns_init_minDynamicMotionLinVelSC

// @f4 0x142ae06b0  bsanimation/BShkbAnimationGraph.cpp:3458
namespace ns_init_registerBShkbAnimationGraphLoadScrapper {
extern unsigned char atexit_registerBShkbAnimationGraphLoadScrapper[];
extern unsigned char registerBShkbAnimationGraphLoadScrapper[];
extern unsigned char BShkbAnimationGraph_GraphTypeName[];
__int64 BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper();
unsigned char BSTScatterTableKernel_SetAt_BShkbAnimationGraph(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);
void atexit_atonexit(__int64);

void init_registerBShkbAnimationGraphLoadScrapper(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 bSAnimationGraphLoadScrapper;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char bShkbAnimationGraph;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char bShkbAnimationGraph2;
        char v_lh0;
        v1003 = (__int64)((__int64)registerBShkbAnimationGraphLoadScrapper);
        v_lh2 = (__int64)(v1003);
        bSAnimationGraphLoadScrapper = (__int64)BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper();
        v1017 = (__int64)((__int64)(*(__int64*)BShkbAnimationGraph_GraphTypeName));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(bSAnimationGraphLoadScrapper + (__int64)8);
        BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 216));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        bShkbAnimationGraph = (unsigned char)BSTScatterTableKernel_SetAt_BShkbAnimationGraph((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (bShkbAnimationGraph == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 216));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)BShkbAnimationGraph_GraphTypeName);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                bShkbAnimationGraph2 = (unsigned char)BSTScatterTableKernel_SetAt_BShkbAnimationGraph((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (bShkbAnimationGraph2 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)atexit_registerBShkbAnimationGraphLoadScrapper);
    return atexit_atonexit((__int64)(v1087));
}
}   // namespace ns_init_registerBShkbAnimationGraphLoadScrapper

// @f4 0x142ae0770  bsanimation/BShkbAnimationGraph.cpp:395
namespace ns_init_s_stepListener {
struct GlobalObject;
extern GlobalObject s_stepListener;
void GraphPhysicsStepListener_ctor(GlobalObject* object);
void atexit_s_stepListener();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_s_stepListener()
{
    GraphPhysicsStepListener_ctor(&s_stepListener);
    return atexit_atonexit(atexit_s_stepListener);
}
}   // namespace ns_init_s_stepListener

// @f4 0x142ae0790  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph {
extern float fBS2HkScaleSC_BShkbAnimationGraph;
extern float vBS2HkScaleSC_BShkbAnimationGraph;
extern float vBS2HkScaleSC_m128_f32_1_BShkbAnimationGraph;
extern float vBS2HkScaleSC_m128_f32_2_BShkbAnimationGraph;

void init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph()
{
	vBS2HkScaleSC_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
	vBS2HkScaleSC_m128_f32_1_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
	vBS2HkScaleSC_m128_f32_2_BShkbAnimationGraph = fBS2HkScaleSC_BShkbAnimationGraph;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BShkbAnimationGraph

// @f4 0x142bfc0f0
namespace ns_atexit_BShkbAnimationGraph_GraphTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BShkbAnimationGraph_GraphTypeName;
void BSFixedString_dtor(void *object);

void atexit_BShkbAnimationGraph_GraphTypeName() { BSFixedString_dtor(&BShkbAnimationGraph_GraphTypeName); }
}   // namespace ns_atexit_BShkbAnimationGraph_GraphTypeName

// @f4 0x142bfc110
namespace ns_atexit_NoMoreVariablesNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoMoreVariablesNameSC;
void BSFixedString_dtor(void *object);

void atexit_NoMoreVariablesNameSC() { BSFixedString_dtor(&NoMoreVariablesNameSC); }
}   // namespace ns_atexit_NoMoreVariablesNameSC

// @f4 0x142bfc120
namespace ns_atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateEnterPayloadNameSC;
void BSFixedString_dtor(void *object);

void atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC() { BSFixedString_dtor(&StateEnterPayloadNameSC); }
}   // namespace ns_atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC

// @f4 0x142bfc130
namespace ns_atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateExitPayloadNameSC;
void BSFixedString_dtor(void *object);

void atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC() { BSFixedString_dtor(&StateExitPayloadNameSC); }
}   // namespace ns_atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC

// @f4 0x142bfc140
namespace ns_atexit_StateIDVariableNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateIDVariableNameSC;
void BSFixedString_dtor(void *object);

void atexit_StateIDVariableNameSC() { BSFixedString_dtor(&StateIDVariableNameSC); }
}   // namespace ns_atexit_StateIDVariableNameSC

// @f4 0x142bfc150
namespace ns_atexit_bAlwaysSaveAllInfoS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bAlwaysSaveAllInfoS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at bAlwaysSaveAllInfoS)
void DestroyINISetting_bAlwaysSaveAllInfo_Animation()
{
	bAlwaysSaveAllInfoS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAlwaysSaveAllInfoS));
	Setting_dtor(&bAlwaysSaveAllInfoS);
}
}   // namespace ns_atexit_bAlwaysSaveAllInfoS

// @f4 0x142bfc190
namespace ns_atexit_bDrawAnimPoseInVDB {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawAnimPoseInVDB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at bDrawAnimPoseInVDB)
void DestroyINISetting_bDrawAnimPoseInVDB_Animation()
{
	bDrawAnimPoseInVDB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawAnimPoseInVDB));
	Setting_dtor(&bDrawAnimPoseInVDB);
}
}   // namespace ns_atexit_bDrawAnimPoseInVDB

// @f4 0x142bfc1d0
namespace ns_atexit_bDrawRagdollPoseInVDB {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDrawRagdollPoseInVDB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at bDrawRagdollPoseInVDB)
void DestroyINISetting_bDrawRagdollPoseInVDB_Animation()
{
	bDrawRagdollPoseInVDB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawRagdollPoseInVDB));
	Setting_dtor(&bDrawRagdollPoseInVDB);
}
}   // namespace ns_atexit_bDrawRagdollPoseInVDB

// @f4 0x142bfc210


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bDriveRagdollWithGraphS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at bDriveRagdollWithGraphS)
void DestroyINISetting_bDriveRagdollWithGraph_Animation()
{
	bDriveRagdollWithGraphS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDriveRagdollWithGraphS));
	Setting_dtor(&bDriveRagdollWithGraphS);
}

// @f4 0x142bfc250
namespace ns_atexit_bFootIKS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bFootIKS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFootIK:Animation" (the key of the setting at bFootIKS)
void DestroyINISetting_bFootIK_Animation()
{
	bFootIKS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bFootIKS));
	Setting_dtor(&bFootIKS);
}
}   // namespace ns_atexit_bFootIKS

// @f4 0x142bfc290
namespace ns_atexit_bHandIKS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bHandIKS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHandIK:Animation" (the key of the setting at bHandIKS)
void DestroyINISetting_bHandIK_Animation()
{
	bHandIKS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bHandIKS));
	Setting_dtor(&bHandIKS);
}
}   // namespace ns_atexit_bHandIKS

// @f4 0x142bfc2d0
namespace ns_atexit_fAnimInterpFarDistS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpFarDistS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpFarDist:Animation" (the key of the setting at fAnimInterpFarDistS)
void DestroyINISetting_fAnimInterpFarDist_Animation()
{
	fAnimInterpFarDistS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpFarDistS));
	Setting_dtor(&fAnimInterpFarDistS);
}
}   // namespace ns_atexit_fAnimInterpFarDistS

// @f4 0x142bfc310
namespace ns_atexit_fAnimInterpMaxTimeS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpMaxTimeS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpMaxTime:Animation" (the key of the setting at fAnimInterpMaxTimeS)
void DestroyINISetting_fAnimInterpMaxTime_Animation()
{
	fAnimInterpMaxTimeS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpMaxTimeS));
	Setting_dtor(&fAnimInterpMaxTimeS);
}
}   // namespace ns_atexit_fAnimInterpMaxTimeS

// @f4 0x142bfc350
namespace ns_atexit_fAnimInterpMinTimeS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpMinTimeS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpMinTime:Animation" (the key of the setting at fAnimInterpMinTimeS)
void DestroyINISetting_fAnimInterpMinTime_Animation()
{
	fAnimInterpMinTimeS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpMinTimeS));
	Setting_dtor(&fAnimInterpMinTimeS);
}
}   // namespace ns_atexit_fAnimInterpMinTimeS

// @f4 0x142bfc390
namespace ns_atexit_fAnimInterpNearDistS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpNearDistS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpNearDist:Animation" (the key of the setting at fAnimInterpNearDistS)
void DestroyINISetting_fAnimInterpNearDist_Animation()
{
	fAnimInterpNearDistS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpNearDistS));
	Setting_dtor(&fAnimInterpNearDistS);
}
}   // namespace ns_atexit_fAnimInterpNearDistS

// @f4 0x142bfc3d0
namespace ns_atexit_fAnimInterpSlopS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAnimInterpSlopS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAnimInterpSlop:Animation" (the key of the setting at fAnimInterpSlopS)
void DestroyINISetting_fAnimInterpSlop_Animation()
{
	fAnimInterpSlopS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAnimInterpSlopS));
	Setting_dtor(&fAnimInterpSlopS);
}
}   // namespace ns_atexit_fAnimInterpSlopS

// @f4 0x142bfc410
namespace ns_atexit_fBoneLODDistanceScaleS {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern INISetting fBoneLODDistanceScaleS;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(INISetting* setting);

void atexit_fBoneLODDistanceScaleS()
{
    fBoneLODDistanceScaleS.vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Unregister(&fBoneLODDistanceScaleS);
    Setting_dtor(&fBoneLODDistanceScaleS);
}
}   // namespace ns_atexit_fBoneLODDistanceScaleS

// @f4 0x142bfc450
namespace ns_atexit_registerBShkbAnimationGraphLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSAnimationGraphLoadScrapper_vftable;
extern void* registerBShkbAnimationGraphLoadScrapper;

void atexit_registerBShkbAnimationGraphLoadScrapper()
{
    registerBShkbAnimationGraphLoadScrapper = &BSAnimationGraphLoadScrapper_vftable;
}
}   // namespace ns_atexit_registerBShkbAnimationGraphLoadScrapper

// @f4 0x142bfc460
namespace ns_atexit_s_stepListener {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_stepListener;
void GraphPhysicsStepListener_dtor(void *object);

void atexit_s_stepListener() { GraphPhysicsStepListener_dtor(&s_stepListener); }
}   // namespace ns_atexit_s_stepListener
