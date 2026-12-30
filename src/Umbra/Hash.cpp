// Functions of Umbra/Hash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <stdint.h>
#include <limits.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x1428e5000
namespace ns_Umbra_Hash_int_int_ctor {
extern "C" void* Umbra_getAllocator();

struct Umbra_Hash_int_int_ctor_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" Umbra_Hash_int_int_ctor_Struct* Umbra_Hash_int_int_ctor(Umbra_Hash_int_int_ctor_Struct* self, void* ptr)
{
    self->unk00 = ptr;
    if (ptr == nullptr) {
        self->unk00 = Umbra_getAllocator();
    }
    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    return self;
}
}   // namespace ns_Umbra_Hash_int_int_ctor

// @f4 0x1428e5040
namespace ns_Umbra_Hash_unsigned_int_int_ctor {
extern "C" void* Umbra_getAllocator();

struct Umbra_Hash_int_int_ctor_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" Umbra_Hash_int_int_ctor_Struct* Umbra_Hash_unsigned_int_int_ctor(Umbra_Hash_int_int_ctor_Struct* self, void* ptr)
{
    self->unk00 = ptr;
    if (ptr == nullptr) {
        self->unk00 = Umbra_getAllocator();
    }
    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    return self;
}
}   // namespace ns_Umbra_Hash_unsigned_int_int_ctor

// @f4 0x1428e61b0
struct BlockAllocator
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Deallocate(void* a_block);
};

// Two buffers whose blocks carry a 16-byte header in front of the data.
struct BufferPair
{
	BlockAllocator* m_allocator;
	char* m_first;
	char* m_second;
	int m_current;
	int m_count;
	int m_capacity;

	void Umbra_Hash_int_int_dtor();
};

void BufferPair::Umbra_Hash_int_int_dtor()
{
	if (m_first)
		m_allocator->Deallocate(m_first - 16);
	if (m_second)
		m_allocator->Deallocate(m_second - 16);
	m_current = -1;
	m_first = 0;
	m_second = 0;
	m_count = 0;
	m_capacity = 0;
}

// @f4 0x1428e6200
namespace ns_Umbra_Hash_unsigned_int_int_dtor {
struct Umbra_Hash_unsigned_int_int_dtor_Struct
{
    void* allocator;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" void Umbra_Hash_unsigned_int_int_dtor(Umbra_Hash_unsigned_int_int_dtor_Struct* self)
{
    uint64_t p1 = self->unk08;
    if (p1 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p1 - 0x10));
    }

    uint64_t p2 = self->unk10;
    if (p2 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p2 - 0x10));
    }

    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(&self->unk1c) = 0;
}
}   // namespace ns_Umbra_Hash_unsigned_int_int_dtor

// @f4 0x1428e7580
// src: reasoned (the object a handle part belongs to; the part sits at 0x10)
struct HandleHead
{
    uint8_t unk00[0x10];
};

struct HandlePart
{
    uint8_t unk00[8];
};

struct Handle : HandleHead, HandlePart
{
};

// src: reasoned (the manager that releases handles, slot 2)
class Manager
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(Handle* handle); // slot 2
};

// src: reasoned
struct HandlePair
{
    void Umbra_Hash_int_int_clear();

    Manager*    manager; // 0x00
    HandlePart* first;   // 0x08
    HandlePart* second;  // 0x10
    int32_t               index;   // 0x18
    uint32_t              unk1C;   // 0x1C
    uint32_t              unk20;   // 0x20
};

// Releases both handles and resets the pair.
void HandlePair::Umbra_Hash_int_int_clear()
{
    if (first)
        manager->Release(static_cast<Handle*>(first));
    if (second)
        manager->Release(static_cast<Handle*>(second));
    index = -1;
    first = NULL;
    second = NULL;
    unk1C = 0;
    unk20 = 0;
}

// @f4 0x1428e75d0
namespace ns_Umbra_Hash_unsigned_int_int_clear {
struct Umbra_Hash_unsigned_int_int_dtor_Struct
{
    void* allocator;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" void Umbra_Hash_unsigned_int_int_clear(Umbra_Hash_unsigned_int_int_dtor_Struct* self)
{
    uint64_t p1 = self->unk08;
    if (p1 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p1 - 0x10));
    }

    uint64_t p2 = self->unk10;
    if (p2 != 0)
    {
        void* alloc = self->allocator;
        void** vtable = *reinterpret_cast<void***>(alloc);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(vtable[2]);
        freeFunc(alloc, reinterpret_cast<void*>(p2 - 0x10));
    }

    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    *reinterpret_cast<uint64_t*>(&self->unk1c) = 0;
}
}   // namespace ns_Umbra_Hash_unsigned_int_int_clear

// @f4 0x1428ec0a0
namespace ns_Umbra_Hash_int_int_get {
// Umbra open hash map keyed by a 32-bit id: chained entries of {next, key, value}.
struct UmbraHashEntry
{
    int next;
    unsigned int key;
    unsigned int value;
};

struct UmbraUIntHash
{
    void* allocator;
    int* buckets;
    UmbraHashEntry* entries;
    int count;
    unsigned int bucketCount;
};

// src: reasoned name (Umbra visibility library): returns the value stored for key, or null.
unsigned int* UmbraUIntHashFind(UmbraUIntHash* map, const unsigned int* key)
{
    if (map->bucketCount != 0) {
        unsigned int k = *key;
        int* bucket = &map->buckets[((k >> 20) + (k >> 10) + k + (k >> 5)) & (map->bucketCount - 1)];
        if (bucket != 0) {
            int i = *bucket;
            if (i != -1) {
                UmbraHashEntry* entries = map->entries;
                do {
                    if (entries[i].key == k)
                        return &entries[i].value;
                    i = entries[i].next;
                } while (i != -1);
            }
        }
    }
    return 0;
}
}   // namespace ns_Umbra_Hash_int_int_get

// @f4 0x1428ec120
namespace ns_Umbra_Hash_unsigned_int_int_get {
// Umbra open hash map keyed by a 32-bit id: chained entries of {next, key, value}.
struct UmbraHashEntry
{
    int next;
    unsigned int key;
    unsigned int value;
};

struct UmbraUIntHash
{
    void* allocator;
    int* buckets;
    UmbraHashEntry* entries;
    int count;
    unsigned int bucketCount;
};

// src: reasoned name (Umbra visibility library): returns the value stored for key, or null.
unsigned int* UmbraUIntHashFind(UmbraUIntHash* map, const unsigned int* key)
{
    if (map->bucketCount != 0) {
        unsigned int k = *key;
        int* bucket = &map->buckets[((k >> 20) + (k >> 10) + k + (k >> 5)) & (map->bucketCount - 1)];
        if (bucket != 0) {
            int i = *bucket;
            if (i != -1) {
                UmbraHashEntry* entries = map->entries;
                do {
                    if (entries[i].key == k)
                        return &entries[i].value;
                    i = entries[i].next;
                } while (i != -1);
            }
        }
    }
    return 0;
}
}   // namespace ns_Umbra_Hash_unsigned_int_int_get

// @f4 0x1428ec1a0
void Umbra_Hash_unsigned_int_int_get();

void Umbra_Hash_unsigned_int_int_get_2(void)
{
    Umbra_Hash_unsigned_int_int_get();
    return;
}

// @f4 0x1428ec1b0
void *Umbra_Hash_unsigned_int_int_get(void *first, void *second);

bool Umbra_Hash_unsigned_int_int_get_3(void *first, void *second, uint32_t *output) {
  void *result = Umbra_Hash_unsigned_int_int_get(first, second);
  if (!result) {
    return false;
  }
  *output = *reinterpret_cast<const uint32_t *>(result);
  return true;
}

// @f4 0x1428ec580
extern "C" uint32_t* Umbra_Hash_int_int_get(void* hash, const uint32_t* key);
extern "C" uint32_t* Umbra_Hash_int_int_insert(void* hash, const uint32_t* key, uint32_t* value);

extern "C" uint32_t* Umbra_Hash_int_int_getDefault(void* hash, const uint32_t* key, uint32_t* value)
{
    uint32_t* result = Umbra_Hash_int_int_get(hash, key);
    if (result == nullptr) {
        result = Umbra_Hash_int_int_insert(hash, key, value);
    }
    return result;
}

// @f4 0x1428eda80
namespace ns_Umbra_Hash_int_int_insert {
// One slot of the map: the next slot in its bucket (or the free list), the key and the value.
struct UInt32MapEntry {
    int32_t next;
    uint32_t key;
    uint32_t value;
};

// A hash map from 32-bit keys to 32-bit values with chained slots and a free list.
struct UInt32Map {
    uint32_t* Umbra_Hash_int_int_insert(const uint32_t& key, const uint32_t& value);

    void* unk00;
    int32_t* buckets;
    UInt32MapEntry* entries;
    int32_t freeEntry;
    uint32_t bucketCount;
    uint32_t count;
};

bool Umbra_Hash_int_int_rehash(UInt32Map* map, bool force);

// Inserts key with value; returns the stored value, or null when the map cannot grow.
uint32_t* UInt32Map::Umbra_Hash_int_int_insert(const uint32_t& key, const uint32_t& value) {
    if (freeEntry == -1 && !Umbra_Hash_int_int_rehash(this, false)) {
        return nullptr;
    }
    int32_t index = freeEntry;
    freeEntry = entries[freeEntry].next;
    uint32_t bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) & (bucketCount - 1);
    entries[index].key = key;
    entries[index].value = value;
    entries[index].next = buckets[bucket];
    buckets[bucket] = index;
    ++count;
    return &entries[index].value;
}
}   // namespace ns_Umbra_Hash_int_int_insert

// @f4 0x1428edb50
namespace ns_Umbra_Hash_unsigned_int_int_insert {
// One slot of the map: the next slot in its bucket (or the free list), the key and the value.
struct UInt32MapEntry {
    int32_t next;
    uint32_t key;
    uint32_t value;
};

// A hash map from 32-bit keys to 32-bit values with chained slots and a free list.
struct UInt32Map {
    uint32_t* Umbra_Hash_unsigned_int_int_insert(const uint32_t& key, const uint32_t& value);

    void* unk00;
    int32_t* buckets;
    UInt32MapEntry* entries;
    int32_t freeEntry;
    uint32_t bucketCount;
    uint32_t count;
};

bool Umbra_Hash_unsigned_int_int_rehash(UInt32Map* map, bool force);

// Inserts key with value; returns the stored value, or null when the map cannot grow.
uint32_t* UInt32Map::Umbra_Hash_unsigned_int_int_insert(const uint32_t& key, const uint32_t& value) {
    if (freeEntry == -1 && !Umbra_Hash_unsigned_int_int_rehash(this, false)) {
        return nullptr;
    }
    int32_t index = freeEntry;
    freeEntry = entries[freeEntry].next;
    uint32_t bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) & (bucketCount - 1);
    entries[index].key = key;
    entries[index].value = value;
    entries[index].next = buckets[bucket];
    buckets[bucket] = index;
    ++count;
    return &entries[index].value;
}
}   // namespace ns_Umbra_Hash_unsigned_int_int_insert

namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f25e0
namespace ns_Umbra_Hash_int_int_rehash {
namespace Umbra
{

class OutOfMemoryException // src: PDB 1.10.155
{
};

class MemoryAllocator // src: reasoned (Umbra::Allocator)
{
public:
    virtual ~MemoryAllocator();
    virtual void* allocate(unsigned __int64 size, unsigned int alignment);
    virtual void deallocate(void* memory);
};

// Umbra::Hash<int, int>  // src: PDB 1.10.155
class Hash
{
public:
    struct Entry
    {
        int next;          // 0x00
        unsigned int hash; // 0x04
        int value;         // 0x08
    };

    MemoryAllocator* m_allocator; // 0x00
    int* m_buckets;               // 0x08
    Entry* m_entries;             // 0x10
    int m_numUsed;                // 0x18
    int m_numSlots;               // 0x1c

    bool rehash(unsigned __int64 size);
};

} // namespace Umbra

bool Umbra::Hash::rehash(unsigned __int64 size) // src: PDB 1.10.155
{
    if (size == 0)
    {
        size = 2 * m_numSlots;
        if (size < 4)
            size = 4;
    }

    Umbra::Hash::Entry* newEntries = 0;
    int* newBuckets = 0;
    try
    {
        Umbra::MemoryAllocator* allocator = m_allocator;
        int* memory = (int*)allocator->allocate(12 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newEntries = (Umbra::Hash::Entry*)(memory + 4);

        memory = (int*)m_allocator->allocate(4 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newBuckets = memory + 4;

        size_t entryBytes = 12 * size;
        memset(newEntries, 0, entryBytes);
        memset(newBuckets, 0, 4 * size);

        for (int i = 0; i < (int)size; ++i)
        {
            newEntries[i].next = -1;
            newBuckets[i] = -1;
        }

        int copied = 0;
        if (m_numSlots != 0)
        {
            for (int slot = 0; slot < m_numSlots; ++slot)
            {
                int index = m_buckets[slot];
                if (index != -1)
                {
                    unsigned int mask = (unsigned int)size - 1;
                    do
                    {
                        unsigned int hash = m_entries[index].hash;
                        unsigned int bucket = (hash + (hash >> 10) + (hash >> 20) + (hash >> 5)) & mask;
                        newEntries[copied].hash = hash;
                        newEntries[copied].value = m_entries[index].value;
                        newEntries[copied].next = newBuckets[bucket];
                        newBuckets[bucket] = copied;
                        ++copied;
                        index = m_entries[index].next;
                    } while (index != -1);
                }
            }

            if (m_buckets)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldBuckets = m_buckets - 4;
                allocator->deallocate(oldBuckets);
            }
            if (m_entries)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldEntries = (int*)m_entries - 4;
                allocator->deallocate(oldEntries);
            }
        }

        for (int i = copied; i < (int)size; ++i)
            newEntries[i].next = i + 1;
        ((Umbra::Hash::Entry*)((unsigned char*)newEntries + entryBytes))[-1].next = -1;

        m_numUsed = copied;
        m_buckets = newBuckets;
        m_entries = newEntries;
        m_numSlots = (int)size;
    }
    catch (Umbra::OutOfMemoryException)
    {
        // Q14: Keep the allocator and allocation header in separate locals as above.
        if (newBuckets)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& bucketHeader = newBuckets - 4;
            allocator.deallocate(bucketHeader);
        }
        if (newEntries)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& entryHeader = (int*)newEntries - 4;
            allocator.deallocate(entryHeader);
        }
        throw;
    }

    return true;
}
}   // namespace ns_Umbra_Hash_int_int_rehash
