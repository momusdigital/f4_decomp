// Functions of bnet/FixedPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <assert.h>

// @f4 0x1425e8c30
namespace ns_bnet_impl_FixedPool_152_50_ctor {

struct PoolAllocator {
    PoolAllocator(PoolAllocator& source);

    unsigned char storage[0x10];
};

struct PoolEntry {
    unsigned char storage[0x98];
};

struct PoolBase {
    PoolBase() {}
    virtual ~PoolBase();
};

struct FixedPool : PoolBase {
    PoolAllocator allocator;
    PoolEntry entries[50];
    PoolEntry* freeList[50];
    PoolEntry* firstFree;

    FixedPool(PoolAllocator& source);
    virtual ~FixedPool();
};

FixedPool::FixedPool(PoolAllocator& source) : allocator(source)
{
    memset(&firstFree, 0, sizeof(firstFree));
    PoolEntry** link = freeList;
    PoolEntry* entry = entries;
    __int64 count = 50;
    do {
        *link = entry;
        ++entry;
        ++link;
    } while (--count != 0);
}

}   // namespace ns_bnet_impl_FixedPool_152_50_ctor

// @f4 0x1425e9310
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_impl_IPool_vftable[];
}

void bnet_impl_FixedPool_432_50_dtor(void* self)
{
    *(void**)self = bnet_impl_IPool_vftable;
}

// @f4 0x1425e9320
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_impl_IPool_vftable[];
}

void bnet_impl_FixedPool_152_50_dtor(void* self)
{
    *(void**)self = bnet_impl_IPool_vftable;
}

// @f4 0x1425e9cb0
namespace ns_bnet_impl_FixedPool_432_50_Allocate {
// Minimal stand-in for the fixed-size pool's implementation object.
struct FixedPoolImpl {
    char reserved0[8];
    void* (*allocate)(int size);
    char reserved1[0x5478 - 0x10];
    void* slots[50];
    int cursor;
};

void* bnet_impl_FixedPool_432_50_Allocate(FixedPoolImpl* self) {
    int index = self->cursor;
    void* entry = self->slots[index];
    if (entry == nullptr) {
        return self->allocate(0x1b0);
    }
    self->slots[index] = nullptr;
    ++self->cursor;
    if (self->cursor >= 50) {
        self->cursor = 0;
    }
    return entry;
}
}   // namespace ns_bnet_impl_FixedPool_432_50_Allocate

// @f4 0x1425e9d00
namespace ns_bnet_impl_FixedPool_152_50_Allocate {
// Minimal stand-in for ?$FixedPool@$0JI@$0DC@@_impl@bnet: only the fields this
// function touches. src: offsets derived from the function's memory accesses.
struct FixedPoolImpl {
    void* vtable;                          // +0x000
    void* (*allocateBlock)(unsigned int);  // +0x008
    unsigned char reserved[0x1dc8 - 0x10];
    void* blocks[0x32];                    // +0x1dc8
    int index;                             // +0x1f58
};

void* bnet_impl_FixedPool_152_50_Allocate(FixedPoolImpl* self) {
    const int idx = self->index;
    void* block = self->blocks[idx];
    if (block == nullptr) return self->allocateBlock(0x98);
    self->blocks[idx] = nullptr;
    ++self->index;
    if (self->index >= 0x32) self->index = 0;
    return block;
}
}   // namespace ns_bnet_impl_FixedPool_152_50_Allocate

// @f4 0x1425ea0c0
struct PoolBlock
{
    uint64_t storage[54];
};

struct BlockPool
{
    void* (*allocate)(size_t bytes);
    void* (*reallocate)(void* block, size_t bytes);
    void (*release)(void* block);

    PoolBlock blocks[50];
    void* freeBlocks[50];
    int32_t nextBlock;
    int32_t freeCount;

    void bnet_impl_FixedPool_432_50_Deallocate(void* block);
};

void BlockPool::bnet_impl_FixedPool_432_50_Deallocate(void* block)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(block);
    if (address >= reinterpret_cast<uintptr_t>(blocks)
        && address < reinterpret_cast<uintptr_t>(blocks + 50))
    {
        freeBlocks[freeCount] = block;
        ++freeCount;
        if (freeCount >= 50)
            freeCount = 0;
    }
    else
    {
        release(block);
    }
}

// @f4 0x1425ea110
void bnet_impl_FixedPool_152_50_Deallocate(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  char *entry = static_cast<char *>(value);
  if (entry < bytes + 0x18 || entry >= bytes + 0x1dc8) {
    typedef void (*Release)(void *value);
    Release release = *reinterpret_cast<Release *>(bytes + 0x10);
    release(value);
    return;
  }
  int32_t &count = *reinterpret_cast<int32_t *>(bytes + 0x1f5c);
  *reinterpret_cast<void **>(bytes + 0x1dc8 + count * 8) = value;
  ++count;
  if (count >= 0x32) {
    count = 0;
  }
}

// @f4 0x1425ea430
// Returns the fixed value 0x1b0; what the value means is not known yet.
int bnet_impl_FixedPool_432_50_GetElementSize()
{
    return 0x1b0;
}

// @f4 0x1425ea440
// bnet::_impl::FixedPool<152,50>::GetElementSize  // src: reasoned
// Returns the fixed element size used by the pool.
int bnet_impl_FixedPool_152_50_GetElementSize()
{
    return 152;
}

// @f4 0x1425ea5d0
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void bnet_impl_FixedPool_432_50_Increment(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}

// @f4 0x1425ea5e0
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void bnet_impl_FixedPool_152_50_Increment(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}

// @f4 0x1426dab20
namespace ns_bnet_impl_FixedPool_163840_3_ctor {
namespace bnet
{
    class Allocator;

    namespace _impl
    {
        class FixedPoolBase
        {
        public:
            FixedPoolBase() {}
            virtual ~FixedPoolBase();
        };

        template <size_t BlockSize, size_t Count>
        class FixedPool : public FixedPoolBase
        {
        public:
            // src: PDB 1.10.155
            FixedPool(const Allocator& alloc);
            virtual ~FixedPool();

            uint8_t m_member[0x10];
            uint8_t m_blocks[Count][BlockSize];
            void* m_freeHeads[Count];
            uint32_t m_countersLow;
    uint32_t m_countersHigh;
        };
    }
}

void bnet_Allocator_ctor(void* member, const bnet::Allocator& alloc);

// src: PDB 1.10.155
template <>
bnet::_impl::FixedPool<0x28000, 3>::FixedPool(const bnet::Allocator& alloc)
{
    bnet_Allocator_ctor(m_member, alloc);
    m_countersLow = 0;
    m_countersHigh = 0;
    m_freeHeads[0] = m_blocks[0];
    m_freeHeads[1] = m_blocks[1];
    m_freeHeads[2] = m_blocks[2];
}
}   // namespace ns_bnet_impl_FixedPool_163840_3_ctor

// @f4 0x1426dabd0
namespace ns_bnet_impl_FixedPool_163840_3_Allocate {
struct Pool {
    char pad00[8];
    void* (*allocate)(size_t size);  // 08
    char pad10[0x78008];
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
};

// Takes a cached 0x28000-byte block (rotating through the three slots), else allocates one.
void* bnet_impl_FixedPool_163840_3_Allocate(Pool* pool)
{
    void** slot = &pool->cache[pool->next];
    void* block = *slot;
    if (!block) {
        return pool->allocate(0x28000);
    }
    *slot = 0;
    ++pool->next;
    pool->next = pool->next >= 3 ? 0 : pool->next;
    return block;
}
}   // namespace ns_bnet_impl_FixedPool_163840_3_Allocate

// @f4 0x1426dac20
namespace ns_bnet_impl_FixedPool_163840_3_Deallocate {
struct Pool {
    char pad00[0x10];
    void (*release)(void* block);    // 10
    char blocks[0x78000];            // 18
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
    int32_t free;                    // 78034
};

// Caches a block from the pool's own storage (rotating through the three slots), else releases it.
void bnet_impl_FixedPool_163840_3_Deallocate(Pool* pool, char* block)
{
    if (block >= pool->blocks && block < reinterpret_cast<char*>(pool->cache)) {
        pool->cache[pool->free] = block;
        ++pool->free;
        if (pool->free >= 3) {
            pool->free = 0;
        }
        return;
    }
    pool->release(block);
}
}   // namespace ns_bnet_impl_FixedPool_163840_3_Deallocate

// @f4 0x1426dac70
// Returns the fixed value 0x28000; what the value means is not known yet.
int bnet_impl_FixedPool_163840_3_GetElementSize()
{
    return 0x28000;
}

// @f4 0x1426dac80
// Advances a counter that cycles through 0, 1 and 2.
void bnet_impl_FixedPool_163840_3_Increment(void* owner, int* index)
{
    if (++*index >= 3) {
        *index = 0;
    }
}
