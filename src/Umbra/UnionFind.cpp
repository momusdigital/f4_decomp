// Functions of Umbra/UnionFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <stdint.h>
#include <limits.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1428e5150
namespace ns_Umbra_UnionFind_unsigned_int_ctor {
class Allocator;

Allocator* Umbra_getAllocator();

// Remembers the allocator a container uses, falling back to the default one.
struct AllocatorRef
{
    AllocatorRef(Allocator* allocator) : m_allocator(allocator)
    {
        if (!allocator)
            m_allocator = Umbra_getAllocator();
    }

    Allocator* m_allocator;
};

struct HashMapStorage : AllocatorRef
{
    HashMapStorage(Allocator* allocator)
        : AllocatorRef(allocator), m_buckets(0), m_entries(0), m_firstFree(-1), m_count(0), m_capacity(0)
    {
    }
    ~HashMapStorage();

    void* m_buckets;
    void* m_entries;
    int m_firstFree;
    int m_count;
    int m_capacity;
};

struct ArrayStorage : AllocatorRef
{
    ArrayStorage(Allocator* allocator) : AllocatorRef(allocator), m_data(0), m_count(0), m_capacity(0)
    {
    }
    ~ArrayStorage();

    void* m_data;
    int m_count;
    int m_capacity;
};

class Umbra_UnionFind_unsigned_int_ctor_Container : public AllocatorRef
{
public:
    Umbra_UnionFind_unsigned_int_ctor_Container(Allocator* allocator);

    HashMapStorage m_map;
    ArrayStorage m_first;
    ArrayStorage m_second;
};

// Every container shares the allocator it was given (or the default one).
Umbra_UnionFind_unsigned_int_ctor_Container::Umbra_UnionFind_unsigned_int_ctor_Container(Allocator* allocator)
    : AllocatorRef(allocator), m_map(allocator), m_first(allocator), m_second(allocator)
{
}
}   // namespace ns_Umbra_UnionFind_unsigned_int_ctor

// @f4 0x1428e62c0
namespace ns_Umbra_UnionFind_unsigned_int_dtor {
namespace Umbra
{
    // src: RTTI for Allocator and reasoned names for its virtual operations
    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t size, const char* description) = 0;
        virtual void deallocate(void* memory) = 0;
    };

    // src: Base::newArray symbol and reasoned names for the array cleanup
    struct Base
    {
        Allocator* allocator;

        void deleteArray(void* data) const
        {
            const size_t arrayHeaderSize = 16;
            if (data)
            {
                Allocator* owner = allocator;
                char* allocation = static_cast<char*>(data) - arrayHeaderSize;
                owner->deallocate(allocation);
            }
        }
    };

    // src: symbol names for Umbra arrays and reasoned field names
    struct ArrayStorage : Base
    {
        void* data;
        int size;
        int capacity;

        ~ArrayStorage()
        {
            deleteArray(data);
            data = nullptr;
            size = 0;
            capacity = 0;
        }
    };

    // src: reasoned name for the buffers and counters of a subdivision hash table
    // Q14: The buffer owner releases storage before the base resets the counters.
    struct HashState
    {
        Allocator* subdivisionAllocator;
        Allocator* hashAllocator;
        void* entries;
        void* buckets;
        int freeEntry;
        int size;
        int capacity;

        ~HashState()
        {
            freeEntry = -1;
            size = 0;
            capacity = 0;
        }
    };

    // src: reasoned name for the allocator and the state it owns
    struct HashStorage : HashState
    {
        ~HashStorage()
        {
            release(entries);
            release(buckets);
            entries = nullptr;
            buckets = nullptr;
        }

        // src: reasoned name for releasing a hash buffer via its allocation header
        void release(void* data)
        {
            if (data)
            {
                Allocator* owner = hashAllocator;
                const size_t arrayHeaderSize = 16;
                char* allocation = static_cast<char*>(data) - arrayHeaderSize;
                owner->deallocate(allocation);
            }
        }
    };

    // src: reasoned name for a hash table with two auxiliary arrays
    struct SubdivisionStorage : HashStorage
    {
        ArrayStorage nodes;
        ArrayStorage splits;

        ~SubdivisionStorage();
    };

    // src: reasoned destructor name from member destruction order
    SubdivisionStorage::~SubdivisionStorage()
    {
    }
}
}   // namespace ns_Umbra_UnionFind_unsigned_int_dtor

// @f4 0x1428e7620
// A block allocator whose third vtable slot releases a block.
class BlockAllocator
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Free(void* block);
};

void Umbra_Array_int_reset(void* container, int mode);

// Releases the two owned blocks, clears the entry fields and resets the two
// inline containers of the owning object.
void Umbra_UnionFind_unsigned_int_clear(unsigned char* self)
{
    void* first = *(void**)(self + 0x10);
    if (first)
        (*(BlockAllocator**)(self + 0x08))->Free((unsigned char*)first - 0x10);

    void* second = *(void**)(self + 0x18);
    if (second)
        (*(BlockAllocator**)(self + 0x08))->Free((unsigned char*)second - 0x10);

    *(void**)(self + 0x10) = 0;
    *(void**)(self + 0x18) = 0;
    *(int*)(self + 0x20) = -1;
    *(long long*)(self + 0x24) = 0;
    Umbra_Array_int_reset(self + 0x30, 0);
    Umbra_Array_int_reset(self + 0x48, 0);
}

// @f4 0x1428ea240
namespace ns_Umbra_UnionFind_unsigned_int_findSet {
// Parent links of an index forest, stored as signed indices (-1 marks a root).
struct ParentLinkedSet {
    uint64_t field_0x00;
    uint64_t field_0x08;
    uint64_t field_0x10;
    uint64_t field_0x18;
    uint64_t field_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    int32_t* parents;
};

int Umbra_UnionFind_unsigned_int_getIndex(ParentLinkedSet* object);
// Finds the root of the element's set, then points every element on the path directly at that root.
int Umbra_UnionFind_unsigned_int_findSet(ParentLinkedSet* object) {
    int index = Umbra_UnionFind_unsigned_int_getIndex(object);
    int root = index;
    while (object->parents[root] != root && object->parents[root] != -1) {
        root = object->parents[root];
    }
    if (index != root) {
        int current = index;
        int next;
        do {
            next = object->parents[current];
            object->parents[current] = root;
            current = next;
        } while (next != root);
    }
    return root;
}
}   // namespace ns_Umbra_UnionFind_unsigned_int_findSet

// @f4 0x1428ec770
namespace ns_Umbra_UnionFind_unsigned_int_getIndex {
extern "C" unsigned int* Umbra_Hash_unsigned_int_int_get(void*, const unsigned int*);
extern "C" void Umbra_Hash_unsigned_int_int_insert(void*, const unsigned int*, unsigned int*);
extern "C" void Umbra_Array_int_pushBack(void*, unsigned int*);
struct Map { char pad[8]; char pad2[0x3c]; unsigned int fallback; };
unsigned int Umbra_UnionFind_unsigned_int_getIndex(Map* self, const unsigned int* key) {

    unsigned int* found = Umbra_Hash_unsigned_int_int_get((char*)self + 8, key);
    if (found) return *found;
    unsigned int v = self->fallback;
    unsigned int slot[1]; slot[0] = v;
    Umbra_Hash_unsigned_int_int_insert((char*)self + 8, key, slot);
    Umbra_Array_int_pushBack((char*)self + 0x30, slot);
    slot[0] = 1;
    Umbra_Array_int_pushBack((char*)self + 0x48, slot);
    return v;
}
}   // namespace ns_Umbra_UnionFind_unsigned_int_getIndex

// @f4 0x1428f4db0
namespace ns_Umbra_UnionFind_unsigned_int_unionSets {
namespace Umbra
{
template <class T> class UnionFind
{
 public:
    int getIndex(const T& key);

    int find(const T& key)
    {
        int index = getIndex(key);
        int root = index;
        while (m_parents[root] != root && m_parents[root] != -1)
            root = m_parents[root];
        while (index != root)
        {
            int next = m_parents[index];
            m_parents[index] = root;
            index = next;
        }
        return root;
    }

    void unionSets(const T& a, const T& b);

 private:
    unsigned char m_reserved0[0x38];
    int* m_parents;
    unsigned char m_reserved1[0x10];
    int* m_ranks;
};

template <class T> void UnionFind<T>::unionSets(const T& first, const T& second)
{
    int a = find(first);
    int b = find(second);
    if (m_ranks[a] < m_ranks[b])
    {
        m_parents[a] = b;
        m_parents[b] = -1;
    }
    else if (m_ranks[a] > m_ranks[b])
    {
        m_parents[a] = -1;
        m_parents[b] = a;
    }
    else if (a != b)
    {
        m_parents[a] = b;
        m_parents[b] = -1;
        m_ranks[b]++;
    }
}

// src: PDB 1.10.155 0x1428f4db0 (Umbra::UnionFind<unsigned int>::unionSets); shape from the CK twin 0x142c442d0
template void UnionFind<unsigned int>::unionSets(const unsigned int& first, const unsigned int& second);
}
}   // namespace ns_Umbra_UnionFind_unsigned_int_unionSets
