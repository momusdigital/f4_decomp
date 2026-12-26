// src/f4staging/f4blk_141640000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1416432a0
namespace f4m_1416432a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

unsigned int FUN_141b42170(void*);

unsigned char FUN_1416432a0(Object* apThis)
{
	if (apThis->u0)
	{
	unsigned int r0 = FUN_141b42170(&apThis->k8);
	unsigned __int64 v0 = r0;
	if ((unsigned int)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1416432a0

// @f4 0x141643850
namespace f4m_141643850 {
void FUN_141646cb0(uint64_t* next, uint64_t value, uint64_t* count);

bool FUN_141643850(uint64_t* object, uint64_t source, uint64_t count)
{
    FUN_141646cb0(object + 1, source, &count);
    return true;
}
}   // namespace f4m_141643850

// @f4 0x141643870
namespace f4m_141643870 {
class ScrapHeap;

struct ShortKeyScatterBucket {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket* next;
};

struct ShortKeyScrapScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket* buckets;
};

void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);
void FUN_141b14580(ScrapHeap* heap, void* storage);
void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);
void FUN_1416455e0(ShortKeyScrapScatterTable* table, ShortKeyScatterBucket* buckets,
                   uint32_t hash, const ShortKeyScatterBucket* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable(ShortKeyScrapScatterTable* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket* buckets = static_cast<ShortKeyScatterBucket*>(
        FUN_141b13f70(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1416455e0(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->heap, oldBuckets);
    }
}
}   // namespace f4m_141643870

// @f4 0x141643940
namespace f4m_141643940 {
// Element of the hashed array (0x18 bytes).
struct Node141643940 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141643940 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141643940* f20;     // +0x20 data

    void FUN_141643940();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_141645780(Cls141643940*, Node141643940*, int, Node141643940*);
extern void FUN_141b14580(void*, void*);

void Cls141643940::FUN_141643940()
{
    uint32_t count = f04;
    Node141643940* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141643940* data = (Node141643940*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node141643940), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141643940* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141643940* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_141645780(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141643940

// @f4 0x141643a10
namespace f4m_141643a10 {
// Element of the hashed array (0x18 bytes).
struct Node141643a10 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141643a10 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141643a10* f20;     // +0x20 data

    void FUN_141643a10();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_1416458d0(Cls141643a10*, Node141643a10*, int, Node141643a10*);
extern void FUN_141b14580(void*, void*);

void Cls141643a10::FUN_141643a10()
{
    uint32_t count = f04;
    Node141643a10* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141643a10* data = (Node141643a10*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node141643a10), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141643a10* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141643a10* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_1416458d0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141643a10

// @f4 0x141643ae0
namespace f4m_141643ae0 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed); // CRC-32 of an 8-byte key

// One 0x18-byte entry; next is NULL while the entry is unused.
struct Entry_141643ae0
{
    uint64_t         key;   // 0x00
    uint64_t         value; // 0x08
    Entry_141643ae0* next;  // 0x10
};

// A hash table whose entries live in a fixed buffer inside the table.
struct Table_141643ae0
{
    void FUN_141643ae0();
    void FUN_141645a20(Entry_141643ae0* entries, uint32_t hash, Entry_141643ae0* entry); // inserts an entry

    uint32_t         unk00;
    uint32_t         capacity;   // 0x04
    uint32_t         freeCount;  // 0x08
    uint32_t         unk0C;      // 0x0C
    uint64_t         unk10;
    Entry_141643ae0  buffer[8];  // 0x18
    Entry_141643ae0* entries;    // 0xD8
};

// Grows the table (or sets it up with eight entries) and inserts the old entries again.
void Table_141643ae0::FUN_141643ae0()
{
    uint32_t oldCapacity = capacity;
    Entry_141643ae0* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry_141643ae0* newEntries = buffer;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    unk0C = newCapacity;
    if (newEntries && newCapacity)
    {
        Entry_141643ae0* entry = newEntries;
        uint32_t count = newCapacity;
        do
        {
            entry->next = NULL;
            ++entry;
        } while (--count);
    }
    if (oldEntries && oldCapacity)
    {
        Entry_141643ae0* entry = oldEntries;
        uint32_t count = oldCapacity;
        do
        {
            --count;
            if (entry->next)
            {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_141645a20(entries, hash, entry);
            }
            ++entry;
        } while (count);
    }
}
}   // namespace f4m_141643ae0

// @f4 0x141643b90
namespace f4m_141643b90 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* FUN_141b13f70(void* allocator, unsigned long long size, unsigned int alignment);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b10830(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void FUN_141645b70(HashEntry* table, unsigned int hash, HashEntry* entry);
    void FUN_141643b90();
};

void HashTable::FUN_141643b90()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)FUN_141b13f70(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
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
                FUN_141b10830(&hash, entry->key, 0);
                FUN_141645b70(entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_141643b90

// @f4 0x141643c60
namespace f4m_141643c60 {
// Grows a scrap-heap scatter table to twice its size and moves every used entry into the new block.

// A per-thread bump allocator for short-lived blocks.  src: PC_PDB_2019
class ScrapHeap {
public:
    // src: PC_PDB_2019 0x141b13f70
    void* Allocate(size_t size, size_t alignment);
    // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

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
struct BSTScatterTableDefaultKVStorage {
};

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

}   // namespace f4m_141643c60

// @f4 0x141643d40
namespace f4m_141643d40 {
// Element of the hashed array (0x18 bytes).
struct Node141643d40 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141643d40 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141643d40* f20;     // +0x20 data

    void FUN_141643d40();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_141645ed0(Cls141643d40*, Node141643d40*, int, Node141643d40*);
extern void FUN_141b14580(void*, void*);

void Cls141643d40::FUN_141643d40()
{
    uint32_t count = f04;
    Node141643d40* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141643d40* data = (Node141643d40*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node141643d40), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141643d40* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141643d40* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_141645ed0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141643d40

// @f4 0x141643e10
namespace f4m_141643e10 {
struct Entry_141643e10 {
    uint64_t key;
    uint8_t pad_key[80];
    Entry_141643e10* next;
};

extern "C" Entry_141643e10* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void FUN_141646020(void* table, Entry_141643e10* entries, uint32_t hash, Entry_141643e10* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_141643e10 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141643e10* entries;
    void Rehash();
};

static inline Entry_141643e10* AllocEntries_141643e10(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_141643e10) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141643e10::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141643e10* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141643e10* newEntries = AllocEntries_141643e10(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141643e10* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141643e10* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                FUN_141646020(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_141643e10

// @f4 0x141643ee0
namespace f4m_141643ee0 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* FUN_141b13f70(void* allocator, unsigned long long size, unsigned int alignment);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b10830(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void FUN_1416461c0(HashEntry* table, unsigned int hash, HashEntry* entry);
    void FUN_141643ee0();
};

void HashTable::FUN_141643ee0()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)FUN_141b13f70(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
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
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1416461c0(entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_141643ee0

// @f4 0x141643fb0
namespace f4m_141643fb0 {
struct Entry_141643fb0 {
    uint64_t key;
    uint8_t pad_key[24];
    Entry_141643fb0* next;
};

extern "C" Entry_141643fb0* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void FUN_141646360(void* table, Entry_141643fb0* entries, uint32_t hash, Entry_141643fb0* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_141643fb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141643fb0* entries;
    void Rehash();
};

static inline Entry_141643fb0* AllocEntries_141643fb0(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_141643fb0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141643fb0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141643fb0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141643fb0* newEntries = AllocEntries_141643fb0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141643fb0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141643fb0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                FUN_141646360(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_141643fb0
