// Functions of Scaleform/render/Render_MeshCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/AllocInfo.h"
#include "shared/Matrix3x4.h"
#include "shared/TableEntry.h"
#include "enums/Scaleform_Render.h"

// @f4 0x14243bc70  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_MeshCacheItem {
struct MeshCacheItem
{
    char pad00[0x30];
    uint32_t hash;      // 0x30
};

struct Entry
{
    Entry(const Entry& e) : nextInChain(e.nextInChain), hashValue(e.hashValue), value(e.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
    bool IsEndOfChain() const { return nextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }
    void Clear() { nextInChain = -2; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    MeshCacheItem* value;        // 0x10
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase::RemoveAlt over a pointer set hashed by the object's stored hash.
struct HashSet
{
    Entry& E(uint64_t index) { return pTable->entries[index]; }

    void Scaleform_HashSetBase_RemoveAlt_MeshCacheItem(MeshCacheItem* const& key);

    TableType* pTable;
};

void HashSet::Scaleform_HashSetBase_RemoveAlt_MeshCacheItem(MeshCacheItem* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = key->hash;
    int64_t index = hashValue & pTable->sizeMask;

    Entry* e = &E(index);

    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != (uint64_t)index)
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while (e->GetCachedHash(pTable->sizeMask) != (uint64_t)naturalIndex || !(e->value == key))
    {
        prevIndex = index;
        index = e->nextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index)
    {
        if (!e->IsEndOfChain())
        {
            Entry* enext = &E(e->nextInChain);
            e->Clear();
            new (e) Entry(*enext);
            e = enext;
        }
    }
    else
    {
        E(prevIndex).nextInChain = e->nextInChain;
    }

    e->Clear();
    pTable->entryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_MeshCacheItem

// @f4 0x14243bd40  Scaleform/kernel/sf_hash.h:741
// src: PC_PDB_2019 0x14243bd40

extern void Scaleform_HashSetBase_setRawCapacity_MeshCacheItem(void* self, void* out, unsigned long long newCap);

struct Bucket {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table {
    unsigned long long count;
    unsigned long long mask;
    Bucket buckets[1];
};

struct Hash {
    Table* tab;
};

void LocalFn(Hash* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table* t = self->tab;
    if (!t) {
        Scaleform_HashSetBase_setRawCapacity_MeshCacheItem(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        Scaleform_HashSetBase_setRawCapacity_MeshCacheItem(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}

// @f4 0x14243bf90  Scaleform/render/Render_MeshCache.cpp:904
namespace ns_Scaleform_Render_MeshCache_ctor {
// src: PC_PDB_2019 0x14243bf90
extern void* Scaleform_Render_MeshCache_vftable_CacheBase[]; // MeshCache vtable (CacheBase part)
extern void* Scaleform_Render_MeshCache_vftable_MeshCacheConfig[]; // MeshCache vtable (MeshCacheConfig part)

namespace Scaleform {
class MemoryHeap;
namespace Render {

class RQCacheInterface;

struct MeshCacheParams
{
    MeshCacheParams(const MeshCacheParams& p)
        : MemReserve(p.MemReserve), MemLimit(p.MemLimit), MemGranularity(p.MemGranularity), LRUTailSize(p.LRUTailSize),
          StagingBufferSize(p.StagingBufferSize), VBLockEvictSizeLimit(p.VBLockEvictSizeLimit), MaxBatchInstances(p.MaxBatchInstances),
          InstancingThreshold(p.InstancingThreshold), NoBatchVerticesSizeThreshold(p.NoBatchVerticesSizeThreshold),
          MaxVerticesSizeInBatch(p.MaxVerticesSizeInBatch), MaxIndicesInBatch(p.MaxIndicesInBatch) {}
    unsigned __int64 MemReserve;
    unsigned __int64 MemLimit;
    unsigned __int64 MemGranularity;
    unsigned __int64 LRUTailSize;
    unsigned __int64 StagingBufferSize;
    unsigned __int64 VBLockEvictSizeLimit;
    unsigned int MaxBatchInstances;
    unsigned int InstancingThreshold;
    unsigned int NoBatchVerticesSizeThreshold;
    unsigned int MaxVerticesSizeInBatch;
    unsigned int MaxIndicesInBatch;
};

struct ListNodeBase
{
    void* pPrev;
    void* pNext;
};

struct NodeOwner
{
    void* pOwner;
};

struct MeshStagingNode : NodeOwner, ListNodeBase {};

struct StagingList
{
    StagingList()
    {
        pFirst = static_cast<MeshStagingNode*>((ListNodeBase*)this);
        pLast = pFirst;
    }
    MeshStagingNode* pFirst;
    MeshStagingNode* pLast;
};

struct MeshStagingBuffer
{
    MeshStagingBuffer() : pBuffer(0), BufferSize(0), AllocSize(0), Position(0) {}
    void* pBuffer;
    unsigned __int64 BufferSize;
    unsigned __int64 AllocSize;
    unsigned __int64 Position;
    StagingList Nodes;          // +0x20
};

struct HashSetLH
{
    HashSetLH() : pTable(0) {}
    void* pTable;
};

struct CacheBaseOverlay
{
    CacheBaseOverlay(MemoryHeap* pheap)
    {
        pHeap = pheap;
        pCacheBaseVTable = Scaleform_Render_MeshCache_vftable_CacheBase;
        pRQCaches = 0;
        pMeshCacheConfigVTable = Scaleform_Render_MeshCache_vftable_MeshCacheConfig;
    }
    void** pCacheBaseVTable;          // +0x00
    void** pMeshCacheConfigVTable;    // +0x08
    MemoryHeap* pHeap;                // +0x10
    RQCacheInterface* pRQCaches;      // +0x18
};

class MeshCache : public CacheBaseOverlay
{
public:
    MeshCache(MemoryHeap* pheap, const MeshCacheParams& params);
    MeshCacheParams Params;           // +0x20
    MeshStagingBuffer StagingBuffer;  // +0x68
    HashSetLH CacheItems;   // +0x98
};

MeshCache::MeshCache(MemoryHeap* pheap, const MeshCacheParams& params)
    : CacheBaseOverlay(pheap), Params(params)
{
}

} }
}   // namespace ns_Scaleform_Render_MeshCache_ctor

// @f4 0x14243c040
namespace ns_Scaleform_Render_MeshCacheConfig_ctor {
struct MeshCacheConfig {
    void* m_value;
};

extern "C" char Scaleform_Render_MeshCacheConfig_vftable;
MeshCacheConfig* Scaleform_Render_MeshCacheConfig_ctor(MeshCacheConfig* self) { self->m_value = &Scaleform_Render_MeshCacheConfig_vftable; return self; }
}   // namespace ns_Scaleform_Render_MeshCacheConfig_ctor

// @f4 0x14243c050  Scaleform/render/Render_MeshCache.h:604
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Scaleform_Render_MeshCache_MeshResult_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14243c060  Scaleform/render/Render_MeshCache.h:603
struct LocalS { int value00; };
LocalS* Scaleform_Render_MeshCache_MeshResult_ctor_ResultType(LocalS* self, int value) { self->value00 = value; return self; }

// @f4 0x14243c070  Scaleform/render/Render_MeshCache.cpp:557
namespace ns_Scaleform_Render_MeshStagingBuffer_ctor {
struct MeshStagingBuffer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern "C" MeshStagingBuffer* Scaleform_Render_MeshStagingBuffer_ctor(MeshStagingBuffer* self)
{
    void* zero = nullptr;
    void** rdx = &self->unk20;
    self->unk00 = zero;
    self->unk08 = zero;
    self->unk10 = zero;
    self->unk18 = zero;
    void* rax = nullptr;
    if (rdx != nullptr) {
        rax = (reinterpret_cast<uint8_t*>(rdx) - 8);
    }
    *rdx = rax;
    rdx[1] = rax;
    return self;
}
}   // namespace ns_Scaleform_Render_MeshStagingBuffer_ctor

// @f4 0x14243c0a0  Scaleform/render/Render_MeshCache.cpp:392
namespace ns_Scaleform_Render_MeshVertexOutput_ctor {
struct SubscriptionOwner;
struct SubscriptionSource;
struct SubscriptionRegion;
struct SubscriptionListener;

extern const void* Scaleform_Render_MeshVertexOutput_vftable;

struct MeshVertexOutput
{
    const void* dispatch;
    SubscriptionSource* source;
    bool immediate;
    SubscriptionOwner* owner;
    SubscriptionRegion* region;
    SubscriptionListener* listener;
    void* listenerContext;
    uint32_t state;
    MeshVertexOutput* previous;
    MeshVertexOutput* next;
    void* activeRegistration;

    MeshVertexOutput* Scaleform_Render_MeshVertexOutput_ctor(SubscriptionOwner* subscriptionOwner,
        SubscriptionSource* subscriptionSource, SubscriptionRegion* subscriptionRegion,
        SubscriptionListener* subscriptionListener, void* context, bool activateImmediately);
};

MeshVertexOutput* MeshVertexOutput::Scaleform_Render_MeshVertexOutput_ctor(SubscriptionOwner* mesh,
    SubscriptionSource* cache, SubscriptionRegion* sourceFormat,
    SubscriptionListener* singleFormat, void* batchFormat, bool waitForCache)
{
    source = cache;
    owner = mesh;
    dispatch = &Scaleform_Render_MeshVertexOutput_vftable;
    region = sourceFormat;
    immediate = waitForCache;
    listener = singleFormat;
    listenerContext = batchFormat;
    uint32_t& registrationState = state;
    registrationState = 6;
    previous = 0;
    next = 0;
    activeRegistration = 0;
    return this;
}
}   // namespace ns_Scaleform_Render_MeshVertexOutput_ctor

// @f4 0x14243c0f0  Scaleform/render/Render_MeshCache.cpp:710
// A shared resource counted by the scopes that hold it.
struct PooledResource {
    uint8_t unknown00[0x28];
    uint64_t size;
    uint8_t unknown30[0x10];
    uint32_t holders;
};

// Strided array of resource pointers.
struct PooledResourceList {
    uint8_t* entries;
    uint32_t count;
    uint64_t stride;
};

struct PooledResourceBudget {
    uint8_t unknown00[0x78];
    uint64_t heldSize;
};

struct PooledResourceScope {
    PooledResourceBudget* budget;
    PooledResourceList* list;
    bool flag;
    bool active;
    void* context;
    bool held[1];
};

void Scaleform_Render_MeshCache_StagingBufferPrep_GenerateMeshes(PooledResourceScope* scope, int mode);

// src: reasoned name (constructor: takes a hold on every non-empty resource in the list, charging the budget for
// resources nobody held before)
PooledResourceScope* Scaleform_Render_MeshCache_StagingBufferPrep_ctor(PooledResourceScope* scope, PooledResourceBudget* budget, PooledResourceList* list, void* context, bool flag)
{
    scope->budget = budget;
    scope->list = list;
    scope->active = true;
    scope->context = context;
    scope->flag = flag;
    uint32_t count = list->count;
    for (uint32_t i = 0; i < count; ++i) {
        PooledResource* resource = *reinterpret_cast<PooledResource**>(scope->list->entries + i * scope->list->stride);
        if (resource->size) {
            if (resource->holders == 0) {
                budget->heldSize += resource->size;
            }
            ++resource->holders;
            scope->held[i] = true;
        } else {
            scope->held[i] = false;
        }
    }
    Scaleform_Render_MeshCache_StagingBufferPrep_GenerateMeshes(scope, 0);
    return scope;
}

// @f4 0x14243c190  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_MeshCacheItem {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_MeshCacheItem(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_MeshCacheItem

// @f4 0x14243c1f0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_MeshCacheItem {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_MeshCacheItem(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_MeshCacheItem

// @f4 0x14243c250  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_MeshCacheItem {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetLH_dtor_MeshCacheItem(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetLH_dtor_MeshCacheItem

// @f4 0x14243c2c0  Scaleform/render/Render_MeshCache.cpp:910
namespace ns_Scaleform_Render_MeshCache_dtor {
// src: PC_PDB_2019 0x14243c2c0
// Scaleform::Render::MeshCache::~MeshCache
//
// The cache owns a heap-allocated table of entries.  Destruction marks every live
// entry as removed (the same sentinel the table itself uses), releases the table
// through the global heap, then resets the staging buffer and restores the two
// base vtable pointers.

namespace Scaleform
{
namespace Render
{
    struct MeshStagingBuffer
    {
        uint8_t data[0x30];
        void Reset();
    };

    struct CacheEntry
    {
        int64_t state;
        void*   data;
        void*   owner;
    };

    struct CacheTable
    {
        void*      reserved;
        uint64_t   count;
        CacheEntry entries[1];
    };
}
}

namespace Scaleform
{
    struct MemoryHeap
    {
        virtual void*  Alloc(size_t size) = 0;
        virtual void*  Alloc(size_t size, size_t align) = 0;
        virtual void*  Alloc(size_t size, size_t align, unsigned flags) = 0;
        virtual void*  Realloc(void* ptr, size_t size) = 0;
        virtual void*  Realloc(void* ptr, size_t size, size_t align) = 0;
        virtual void   Free(void* ptr) = 0;
        virtual void   Free(void* ptr, size_t size) = 0;
        virtual size_t GetSize(void* ptr) = 0;
        virtual void   SetLimit(size_t limit) = 0;
        virtual size_t GetLimit() = 0;
        virtual size_t GetUsedSpace() = 0;
        virtual void   DumpStats() = 0;
        virtual void   Release(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern void* Scaleform_Render_MeshCache_vftable_CacheBase;
extern void* Scaleform_Render_MeshCache_vftable_MeshCacheConfig;
extern void* Scaleform_Render_MeshCacheConfig_vftable;
extern void* Scaleform_Render_CacheBase_vftable;

struct MeshCache
{
    void* vtable;
    void* secondaryVtable;
    uint8_t reserved10[0x58];
    Scaleform::Render::MeshStagingBuffer stagingBuffer;
    Scaleform::Render::CacheTable* cacheTable;
};

void Scaleform_Render_MeshCache_dtor(MeshCache* self)
{
    self->vtable = &Scaleform_Render_MeshCache_vftable_CacheBase;
    self->secondaryVtable = &Scaleform_Render_MeshCache_vftable_MeshCacheConfig;

    if (self->cacheTable != 0)
    {
        uint64_t count = self->cacheTable->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (self->cacheTable->entries[i].state != -2)
                self->cacheTable->entries[i].state = -2;
        }
        Scaleform_Memory_pGlobalHeap->Release(self->cacheTable);
        self->cacheTable = 0;
    }

    self->stagingBuffer.Reset();

    self->secondaryVtable = &Scaleform_Render_MeshCacheConfig_vftable;
    self->vtable = &Scaleform_Render_CacheBase_vftable;
}
}   // namespace ns_Scaleform_Render_MeshCache_dtor

// @f4 0x14243c3a0  Scaleform/render/Render_MeshCache.cpp:792
namespace ns_Scaleform_Render_MeshCache_StagingBufferPrep_dtor {
namespace Scaleform { namespace Render {

// src: Scaleform GFx 4 (Render_MeshCache.h; reduced to the fields used here)
struct MeshBase
{
    char            m_pad[0x28];
    size_t          StagingBufferSize;
    char            m_pad2[0x10];
    unsigned        PinCount;
};

// src: PC_PDB_2019 (Scaleform::Render::MeshCacheItem::MeshContent)
class MeshCacheItem
{
public:
    class MeshContent
    {
    public:
        MeshBase**  pMeshes;
        unsigned    Count;
        size_t      Stride;

        unsigned  GetMeshCount() const          { return Count; }
        MeshBase* operator[](unsigned i) const  { return *(MeshBase**)((char*)pMeshes + i * Stride); }
    };
};

// src: PC_PDB_2019 (Scaleform::Render::MeshCache; reduced)
class MeshCache
{
public:
    char            m_pad[0x78];
    size_t          StagingPinnedSize;

    // src: PC_PDB_2019 0x14243c3a0
    class StagingBufferPrep
    {
    public:
        ~StagingBufferPrep();

        MeshCache*                      pCache;
        MeshCacheItem::MeshContent&     MC;
        bool                            CanCopyData;
        bool                            PinMeshes;
        const void*                     pVertexFormat;
        bool                            PinnedFlagArray[256];
    };
};

// Unpins every mesh this staging pass pinned; a mesh whose pin count drops to zero no longer counts against the cache.
MeshCache::StagingBufferPrep::~StagingBufferPrep()
{
    MeshCache* cache = pCache;
    for (unsigned i = 0; i < MC.GetMeshCount(); i++)
    {
        if (MC[i]->StagingBufferSize)
        {
            MeshBase* mesh = MC[i];
            if (mesh->PinCount && --mesh->PinCount == 0)
                cache->StagingPinnedSize -= mesh->StagingBufferSize;
        }
    }
}

} }
}   // namespace ns_Scaleform_Render_MeshCache_StagingBufferPrep_dtor

// @f4 0x14243c410  Scaleform/render/Render_Primitive.h:324
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Scaleform_Render_VertexOutput_vftable[];
}

void Scaleform_Render_VertexOutput_dtor(void* self)
{
    *(void**)self = Scaleform_Render_VertexOutput_vftable;
}

// @f4 0x14243c420  Scaleform/render/Render_MeshCache.h:179
// Reasoned: a strided array (data at 0x00, stride at 0x10); the pointer at the start of element i.
struct Scaleform_Render_MeshCacheItem_MeshBaseContent_operator_index_Array
{
    void* Scaleform_Render_MeshCacheItem_MeshBaseContent_operator_index(uint32_t index) const;

    uint8_t* data;   // 0x00
    uint64_t unk08;
    uint64_t stride; // 0x10
};

void* Scaleform_Render_MeshCacheItem_MeshBaseContent_operator_index_Array::Scaleform_Render_MeshCacheItem_MeshBaseContent_operator_index(uint32_t index) const
{
    return *reinterpret_cast<void* const*>(data + index * stride);
}

// @f4 0x14243c440  Scaleform/render/Render_MeshCache.h:199
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int Scaleform_Render_MeshCacheItem_HashFunctor_operator_call(const void* context, const Record* record)
{
    return record->unk30;
}

// @f4 0x14243c450
namespace ns_Scaleform_Render_ComplexMeshVertexOutput_scalar_deleting_dtor {
extern void* Scaleform_Render_VertexOutput_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ComplexMeshVertexOutput_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_VertexOutput_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ComplexMeshVertexOutput_scalar_deleting_dtor

// @f4 0x14243c480
void Scaleform_Render_MeshCache_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_Render_MeshCache_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_MeshCache_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14243c4b0
namespace ns_Scaleform_Render_MeshCacheConfig_scalar_deleting_dtor {
extern void* Scaleform_Render_MeshCacheConfig_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_MeshCacheConfig_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_MeshCacheConfig_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshCacheConfig_scalar_deleting_dtor

// @f4 0x14243c4e0
namespace ns_Scaleform_Render_MeshVertexOutput_scalar_deleting_dtor {
extern void* Scaleform_Render_VertexOutput_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_MeshVertexOutput_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_VertexOutput_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MeshVertexOutput_scalar_deleting_dtor

// @f4 0x14243c510
namespace ns_Scaleform_Render_VertexOutput_scalar_deleting_dtor {
extern void* Scaleform_Render_VertexOutput_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_VertexOutput_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_VertexOutput_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_VertexOutput_scalar_deleting_dtor

// @f4 0x14243c540  Scaleform/render/render_containers.h:1229
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Scaleform_Render_MeshCacheItem_2_Add {
extern "C" void* Scaleform_Render_ArrayReserveLH_Mov_insertSpot_MeshCacheItem(void* self, void* arg);

// src: reasoned name
struct Self
{
    void* m_pField00;  // 0x00
};

// src: reasoned name — stores the value into the found slot.
bool Scaleform_Render_ArrayReserveLH_Mov_Scaleform_Render_MeshCacheItem_2_Add(Self* self, void** val)
{
    void* result = Scaleform_Render_ArrayReserveLH_Mov_insertSpot_MeshCacheItem(self, self->m_pField00);
    if (result)
    {
        *(void**)result = *val;
        return true;
    }

    return false;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Scaleform_Render_MeshCacheItem_2_Add

// @f4 0x14243c570  Scaleform/render/render_containers.h:1252
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Add_NoDuplicate {
namespace Scaleform
{
	namespace Render
	{
		class MeshCacheItem;

		template <class T, int N>
		class ArrayReserveLH_Mov
		{
		public:
			size_t GetSize() const { return Size; }
			T* GetData() { return Size > N ? Data.pData : Data.Static; }
			bool Add_NoDuplicate(const T& val);
		private:
			T* insertSpot(size_t pos);
			size_t Size;  // 00
			union
			{
				T Static[N];
				T* pData;
			} Data;       // 08
		};

		// src: PC_PDB_2019 0x14243c570
		template <>
		bool ArrayReserveLH_Mov<MeshCacheItem*, 2>::Add_NoDuplicate(MeshCacheItem* const& val)
		{
			MeshCacheItem* const* data = GetData();
			for (size_t i = 0; i < Size; i++) {
				if (data[i] == val)
					return false;
			}
			MeshCacheItem** p = insertSpot(Size);
			if (p) {
				*p = val;
				return true;
			}
			return false;
		}
	}
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Add_NoDuplicate

// @f4 0x14243c5d0  Scaleform/render/Render_MeshCache.cpp:605
namespace ns_Scaleform_Render_MeshStagingBuffer_AllocateBufferSpace {
// src: PC_PDB_2019 0x14243c5d0

extern "C" void memmove_2(void* dst, const void* src, size_t count);

namespace Scaleform {
    template <class T>
    struct ListNode {
        T* pPrev;
        T* pNext;

        void RemoveNode() {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(uintptr_t)-1;
            pNext = (T*)(uintptr_t)-1;
        }
    };

    template <class T, class B = T>
    class List {
    public:
        ListNode<B> Root;

        bool IsEmpty() const {
            return Root.pNext == (T*)&Root;
        }

        T* GetFirst() const {
            return Root.pNext;
        }

        T* GetLast() const {
            return Root.pPrev;
        }

        void PushFront(T* pNode) {
            pNode->pNext = Root.pNext;
            pNode->pPrev = (T*)&Root;
            Root.pNext->pPrev = pNode;
            Root.pNext = pNode;
        }
    };

    namespace Render {
        struct MeshStagingNode : ListNode<MeshStagingNode> {
            virtual ~MeshStagingNode() {}
            virtual void OnStagingNodeEvict() {}

            unsigned __int64 StagingBufferSize;
            unsigned __int64 StagingBufferOffset;
            unsigned __int64 StagingBufferIndexOffset;
            unsigned int PinCount;
            unsigned int VertexCount;
            unsigned int IndexCount;
        };

        class MeshStagingBuffer {
        public:
            unsigned char* pBuffer;
            unsigned __int64 BufferSize;
            unsigned __int64 TotalPinnedSize;
            unsigned __int64 PinSizeLimit;
            Scaleform::List<MeshStagingNode> MeshList;

            bool AllocateBufferSpace(unsigned __int64* poffset, unsigned __int64 size);
        };
    }
}

bool Scaleform::Render::MeshStagingBuffer::AllocateBufferSpace(unsigned __int64* poffset, unsigned __int64 size) {
    if (size > PinSizeLimit) {
        return false;
    }

    while (!MeshList.IsEmpty()) {
        MeshStagingNode* pPrev = MeshList.GetLast();
        unsigned __int64 stagingBufferOffset = pPrev->StagingBufferOffset;
        MeshStagingNode* pNext = MeshList.GetFirst();
        unsigned __int64 nextEnd = pNext->StagingBufferOffset + pNext->StagingBufferSize;

        unsigned __int64 freeSpace;
        if (nextEnd <= stagingBufferOffset) {
            freeSpace = stagingBufferOffset - nextEnd;
        } else {
            if (BufferSize - nextEnd >= size) {
                *poffset = nextEnd;
                return true;
            }
            freeSpace = stagingBufferOffset;
        }

        if (freeSpace >= size) {
            *poffset = stagingBufferOffset - freeSpace;
            return true;
        }

        pPrev->RemoveNode();

        if (pPrev->PinCount != 0) {
            if (freeSpace != 0) {
                memmove_2(&pBuffer[pPrev->StagingBufferOffset - freeSpace],
                              &pBuffer[pPrev->StagingBufferOffset],
                              pPrev->StagingBufferSize);
                pPrev->StagingBufferIndexOffset -= freeSpace;
                pPrev->StagingBufferOffset -= freeSpace;
            }
            MeshList.PushFront(pPrev);
        } else {
            pPrev->OnStagingNodeEvict();
        }
    }

    *poffset = 0;
    return true;
}
}   // namespace ns_Scaleform_Render_MeshStagingBuffer_AllocateBufferSpace

// @f4 0x14243c710  Scaleform/render/Render_MeshCache.cpp:672
namespace ns_Scaleform_Render_MeshStagingBuffer_AllocateMesh {
extern "C" bool Scaleform_Render_MeshStagingBuffer_AllocateBufferSpace(void* self, void* out, uint64_t size);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    uint8_t unk28[0x18];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

struct Mesh {
    uint8_t unk00[8];
    Mesh* prev;
    Mesh* next;
};

extern "C" bool Scaleform_Render_MeshStagingBuffer_AllocateMesh(Cls* self, Mesh* pmesh, uint64_t vertexCount, uint64_t vertexSize, uint64_t align)
{
    uint64_t rsi = vertexCount * vertexSize;
    uint64_t rbp = (align * 2 + 0xf + rsi) & 0xfffffffffffffff0ULL;
    uint64_t out;
    if (!Scaleform_Render_MeshStagingBuffer_AllocateBufferSpace(self, &out, rbp)) {
        return false;
    }
    uint64_t rax = out;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(pmesh) + 0x28) = rbp;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pmesh) + 0x44) = static_cast<uint32_t>(vertexCount);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(pmesh) + 0x30) = rax;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pmesh) + 0x48) = static_cast<uint32_t>(align);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(pmesh) + 0x38) = rax + rsi;
    uint64_t head = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28);
    Mesh* link = reinterpret_cast<Mesh*>(reinterpret_cast<uint8_t*>(pmesh) + 0x10);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(link) + 0x10) = head;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(link) + 8) = reinterpret_cast<uint64_t>(reinterpret_cast<uint8_t*>(self) + 0x18);
    uint64_t head2 = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28);
    *reinterpret_cast<uint64_t*>(head2 + 8) = reinterpret_cast<uint64_t>(link);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28) = reinterpret_cast<uint64_t>(link);
    return true;
}
}   // namespace ns_Scaleform_Render_MeshStagingBuffer_AllocateMesh

// @f4 0x14243c7c0  Scaleform/render/Render_MeshCache.h:541
// Always false (a trivial override).
bool Scaleform_Render_MeshCache_AreBuffersLocked()
{
    return false;
}

// @f4 0x14243c7d0  Scaleform/render/Render_MeshCache.h:526
// Does nothing (an empty override or callback).
void Scaleform_Render_MeshCache_BeginFrame()
{
}

// @f4 0x14243c7e0  Scaleform/render/Render_MeshCache.cpp:825
namespace ns_Scaleform_Render_ComplexMeshVertexOutput_BeginOutput {
namespace Scaleform {
namespace Render {

class ComplexMesh;
class HAL;
class MeshCacheItem;
class MeshProvider;
class PrimitiveBatch;
class PrimitiveFillManager;
class Renderer2DImpl;
struct VertexFormat;

template <class T> class __declspec(align(16)) Matrix2x4 {
    T rows[2][4];
};

class VertexOutput {
public:
    struct Fill;
    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned int fillCount, const Matrix2x4<float>& vertexMatrix) = 0;
};

class RefCountImplCore {
protected:
    virtual ~RefCountImplCore();

private:
    int refCount;
};

class MeshStagingNode {
protected:
    virtual ~MeshStagingNode();

private:
    MeshStagingNode* previous;
    MeshStagingNode* next;
    size_t stagingSize;
    size_t stagingOffset;
    size_t vertexOffset;
    size_t indexOffset;
    unsigned int pinCount;
};

class MeshBase : public RefCountImplCore, public MeshStagingNode {
    Renderer2DImpl* renderer;
    MeshProvider* provider;
    MeshCacheItem* stagingItem;
    unsigned int stagingFlags;
    Matrix2x4<float> viewMatrix;
    float morphRatio;
    unsigned int layer;
    unsigned int meshGenFlags;
};

class ComplexMesh : public MeshBase {
public:
    bool InitFillRecords(const VertexOutput::Fill* fills, unsigned int fillCount,
                         const Matrix2x4<float>& vertexMatrix, HAL* hal, size_t* vertexBytes,
                         unsigned int* vertexCount, unsigned int* indexCount);
    void SetAllocationFailed() { allocationFailed = true; }

private:
    struct UpdateNode {
        UpdateNode* previous;
        UpdateNode* next;
    } updateNode;
    PrimitiveFillManager* fillManager;
    MeshCacheItem* cacheItem;
    bool allocationFailed;
};

struct MeshBaseContent {
    ComplexMesh* const* meshes;
    size_t meshCount;
    size_t meshStride;
    unsigned int hashKey;
};

class MeshCache {
public:
    enum MeshType { RegularMesh, ComplexMeshAllocation };
    enum AllocResult { AllocTooBig = 1, AllocSuccess = 3 };
    struct MeshContent;
    enum CacheItemStatus : int;

    virtual ~MeshCache();
    virtual void UnlockBuffers();
    virtual unsigned int GetMaxBatchBuffers() const;
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual bool LockBuffers();
    virtual bool AreBuffersLocked() const;
    virtual CacheItemStatus GetCacheItemStatus(const MeshCacheItem* item) const;
    virtual bool SetLargeMeshVertices(MeshCacheItem* item, const VertexFormat* sourceFormat,
                                      unsigned int vertexCount);
    virtual bool PreparePrimitive(PrimitiveBatch* batch, MeshContent& content, bool waitForCache);
    virtual bool SetVertexData(MeshCacheItem* item, const VertexFormat* format, size_t vertexOffset,
                               const void* vertices, unsigned int vertexCount, const VertexFormat* destFormat,
                               unsigned char* destination);
    virtual bool SetIndexData(MeshCacheItem* item, size_t indexOffset, size_t indexCount,
                              const unsigned short* indices, unsigned short* destination);
    virtual AllocResult AllocCacheItem(MeshCacheItem** item, unsigned char** vertexData, unsigned short** indexData,
                                      MeshType type, MeshBaseContent& content, size_t vertexBytes,
                                      unsigned int vertexCount, unsigned int indexCount, bool waitForCache,
                                      const VertexFormat* format);
};

class ComplexMeshVertexOutput : public VertexOutput {
public:
    bool BeginOutput(const Fill* fills, unsigned int fillCount, const Matrix2x4<float>& vertexMatrix) override;

private:
    ComplexMesh* mesh;
    MeshCache* cache;
    HAL* hal;
    bool waitForCache;
    const Fill* outputFills;
    MeshCache::AllocResult result;
    unsigned char* vertices;
    unsigned short* indices;
};

static_assert(sizeof(MeshBase) == 0xa0, "Mesh base layout");

// src: PC_PDB_2019 0x14243c7e0
bool ComplexMeshVertexOutput::BeginOutput(const Fill* fills, unsigned int fillCount,
                                         const Matrix2x4<float>& vertexMatrix)
{
    size_t vertexBufferSize;
    unsigned int vertexCount;
    unsigned int indexCount;
    if (!mesh->InitFillRecords(fills, fillCount, vertexMatrix, hal, &vertexBufferSize, &vertexCount, &indexCount)) {
        mesh->SetAllocationFailed();
        return false;
    }

    MeshBaseContent mc = { &mesh, 1, sizeof(mesh), static_cast<unsigned int>(reinterpret_cast<uintptr_t>(mesh) >> 5) };
    MeshCacheItem* batchData;
    result = cache->AllocCacheItem(&batchData, &vertices, &indices, MeshCache::ComplexMeshAllocation, mc, vertexBufferSize,
                                   vertexCount, indexCount, waitForCache, nullptr);
    outputFills = fills;
    if (result == MeshCache::AllocTooBig)
        mesh->SetAllocationFailed();
    return result == MeshCache::AllocSuccess;
}

}
}
}   // namespace ns_Scaleform_Render_ComplexMeshVertexOutput_BeginOutput

// @f4 0x14243c900  Scaleform/render/Render_MeshCache.cpp:402
namespace ns_Scaleform_Render_MeshVertexOutput_BeginOutput {
// src: PC_PDB_2019 0x14243c900 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enum and member names of the stand-in types; layouts, vtable slot order)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            void* pSysFormat;
        };

        // src: PDB 1.10.155 (struct, two rows of four floats)
        struct Matrix2x4
        {
            float M[2][4];

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                for (int row = 0; row < 2; row++)
                {
                    for (int col = 0; col < 4; col++)
                    {
                        M[row][col] = src.M[row][col];
                    }
                }
                return *this;
            }
        };

        // src: PDB 1.10.155 (the mesh node base of the staging buffer is laid out in the gaps)
        class MeshBase
        {
        public:
            virtual ~MeshBase();

            unsigned char unknown008[0x44 - 0x8];
            unsigned VertexCount;
            unsigned IndexCount;
            unsigned char unknown04c[0xa0 - 0x4c];
        };

        // src: PDB 1.10.155 (class)
        class Mesh : public MeshBase
        {
        public:
            unsigned char unknown0a0[0xc0 - 0xa0];
            Matrix2x4 VertexMatrix;
            bool LargeMesh;
            unsigned char unknown0e1[0xf0 - 0xe1];
        };

        // src: PDB 1.10.155 (class; the batch of cache items stays in the library)
        class MeshCacheItem
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum MeshType
            {
                Mesh_Regular = 0,
                Mesh_Complex = 1,
                Mesh_Destroyed = 2
            };

            // src: PDB 1.10.155 (struct: the meshes of one cache item and their hash)
            struct MeshBaseContent
            {
                MeshBase** pData;
                unsigned __int64 Size;
                unsigned __int64 StrideSize;
                unsigned HashKey;

                MeshBaseContent(MeshBase** pmeshes, unsigned meshCount)
                    : pData(pmeshes), Size(meshCount), StrideSize(sizeof(MeshBase*)),
                      HashKey((unsigned)CalcHashKey(pmeshes, meshCount))
                {
                }

                static unsigned __int64 CalcHashKey(MeshBase** pmeshes, unsigned meshCount)
                {
                    unsigned __int64 i, key = 0;
                    for (i = 0; i < meshCount; i++)
                    {
                        key ^= ((unsigned __int64)pmeshes[i]) >> 5;
                    }
                    return key;
                }
            };
        };

        // src: PDB 1.10.155 (enum)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (struct; only the vertex size threshold is used here)
        struct MeshCacheParams
        {
            unsigned __int64 MemReserve;
            unsigned __int64 MemLimit;
            unsigned __int64 MemGranularity;
            unsigned __int64 LRUTailSize;
            unsigned __int64 StagingBufferSize;
            unsigned __int64 VBLockEvictSizeLimit;
            unsigned MaxBatchInstances;
            unsigned InstancingThreshold;
            unsigned NoBatchVerticesSizeThreshold;
            unsigned MaxVerticesSizeInBatch;
            unsigned MaxIndicesInBatch;
        };

        // src: PDB 1.10.155 (class; the allocation of staging space stays in the library)
        class MeshStagingBuffer
        {
        public:
            bool AllocateMesh(Mesh* pmesh, unsigned __int64 vertexCount, unsigned __int64 vertexSize,
                              unsigned __int64 indexCount);

            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class; the virtual slots before AllocCacheItem are named by offset)
        class MeshCache
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocResult
            {
                Alloc_Fail = 0,
                Alloc_Fail_TooBig = 1,
                Alloc_Fail_ThisFrame = 2,
                Alloc_Success = 3,
                Alloc_StateError = 4
            };

            virtual ~MeshCache();
            virtual void unknown008();
            virtual void unknownVirtual010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual AllocResult AllocCacheItem(MeshCacheItem** pitem, unsigned char** pvertices, unsigned short** pindices,
                                               MeshCacheItem::MeshType type, MeshCacheItem::MeshBaseContent& content,
                                               unsigned __int64 allocSize, unsigned vertexCount, unsigned indexCount,
                                               bool waitForCache, const VertexFormat* pformat);

            void MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* pitem);

            void* unknownField008;
            unsigned char unknown010[0x20 - 0x10];
            MeshCacheParams Params;
            MeshStagingBuffer StagingBuffer;
        };

        // src: PDB 1.10.155 (class)
        class VertexOutput
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct Fill
            {
                unsigned VertexCount;
                unsigned IndexCount;
                const VertexFormat* pFormat;
                unsigned FillIndex0;
                unsigned FillIndex1;
                unsigned MergeFlags;
                unsigned MeshIndex;
            };

            virtual ~VertexOutput();
            virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix) = 0;
            virtual void EndOutput() = 0;
            virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset, void* vertices, unsigned vertexCount) = 0;
            virtual void SetIndices(unsigned fillIndex, unsigned indexOffset, unsigned short* indices, unsigned indexCount) = 0;
        };

        // src: PDB 1.10.155 (class)
        class MeshVertexOutput : public VertexOutput
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct MeshResult
            {
                // src: PDB 1.10.155 (enum)
                enum ResultType
                {
                    Success_Staging = 0,
                    Success_LargeMesh = 1,
                    Fail_Staging_NoBuffer = 2,
                    Fail_LargeMesh_NeedCache = 3,
                    Fail_LargeMesh_TooBig = 5,
                    Fail_General = 6,
                    Fail_LargeMesh_ThisFrame = 7
                };

                MeshResult(ResultType value) : Value(value) {}
                bool Succeded() const { return Value <= Success_LargeMesh; }

                ResultType Value;
            };

            virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix);
            virtual void EndOutput();
            virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset, void* vertices, unsigned vertexCount);
            virtual void SetIndices(unsigned fillIndex, unsigned indexOffset, unsigned short* indices, unsigned indexCount);

        private:
            MeshCache* pCache;
            bool WaitForCache;
            Mesh* pMesh;
            const VertexFormat* pSourceFormat;
            const VertexFormat* pSingleFormat;
            const VertexFormat* pBatchFormat;
            MeshResult Result;
            unsigned char* pVertexDataStart;
            unsigned short* pIndexDataStart;
            MeshCacheItem* BatchData;
        };

        bool MeshVertexOutput::BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix)
        {
            if (pMesh->LargeMesh || (!pBatchFormat && pSingleFormat)
                || (pBatchFormat && fills->VertexCount * pBatchFormat->Size > pCache->Params.NoBatchVerticesSizeThreshold))
            {
                MeshCacheItem::MeshBaseContent mc((MeshBase**)&pMesh, 1);
                unsigned __int64 vertexBufferSize = fills->VertexCount * pSingleFormat->Size;

                pMesh->VertexCount = fills->VertexCount;
                pMesh->IndexCount = fills->IndexCount;
                pMesh->LargeMesh = true;

                MeshCache::AllocResult allocState =
                    pCache->AllocCacheItem(&BatchData, &pVertexDataStart, &pIndexDataStart, MeshCacheItem::Mesh_Regular, mc,
                                           vertexBufferSize, fills->VertexCount, fills->IndexCount, WaitForCache, pSingleFormat);

                if (allocState == MeshCache::Alloc_Success)
                {
                    Result = MeshResult::Success_LargeMesh;
                    pCache->MoveToCacheListFront(MCL_ThisFrame, BatchData);
                }
                else if (allocState == MeshCache::Alloc_Fail)
                {
                    Result = MeshResult::Fail_LargeMesh_NeedCache;
                }
                else if (allocState == MeshCache::Alloc_Fail_TooBig)
                {
                    Result = MeshResult::Fail_LargeMesh_TooBig;
                }
                else if (allocState == MeshCache::Alloc_Fail_ThisFrame)
                {
                    Result = MeshResult::Fail_LargeMesh_ThisFrame;
                }
            }
            else
            {
                if (pCache->StagingBuffer.AllocateMesh(pMesh, fills->VertexCount, pSourceFormat->Size, fills->IndexCount))
                {
                    Result = MeshResult::Success_Staging;
                }
                else
                {
                    Result = MeshResult::Fail_Staging_NoBuffer;
                }
            }

            pMesh->VertexMatrix = vertexMatrix;
            return Result.Succeded();
        }
    }
}
}   // namespace ns_Scaleform_Render_MeshVertexOutput_BeginOutput

// @f4 0x14243cb50  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_MeshCacheItem {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_Clear_MeshCacheItem(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_MeshCacheItem

// @f4 0x14243cda0  Scaleform/render/Render_MeshCache.cpp:105
namespace ns_Scaleform_Render_MeshCacheItem_Destroy {
// The memory manager the pieces are given back to.  src: reasoned
class MemoryManager {
public:
    virtual void Slot00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Deallocate(void* memory);  // src: reasoned
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

struct Group;

// A link in an intrusive list; parent is the group the link belongs to.  src: reasoned
struct GroupLink {
    GroupLink* prev;
    GroupLink* next;
    void* parent;
};

// Told when a member has no more groups.  src: reasoned
class MeshProvider {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void OnReleased(struct Member* member);  // src: reasoned
};

// A list of groups that keeps up to two entries in place.  src: reasoned
struct SmallGroupList {
    uint64_t size;
    union {
        Group** heap;
        Group* local[2];
    } storage;
};

// Something that can be in several groups.  src: reasoned
struct Member {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    void* owner;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    MeshProvider* listener;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    SmallGroupList groups;
    Group* activeGroup;
};

struct GroupWorld {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    void* groupSet;
};

struct GroupBucket {
    int64_t usedSize;
    uint64_t unknown08;
    uint64_t unknown10;
};

struct GroupOwner {
    GroupWorld* world;
    uint64_t unknown08;
    uint64_t unknown10;
    GroupBucket buckets[1];
};

struct GroupListHead {
    GroupLink* prev;
    GroupLink* next;
};

// src: reasoned
struct Group {
    GroupLink* prev;
    GroupLink* next;
    GroupOwner* owner;
    int32_t bucketIndex;
    uint32_t state;
    GroupListHead links;
    uint32_t capacity;
    uint32_t memberCount;
    Member** members;
    int64_t size;
    uint64_t unknown48;
    void* data;

    // Takes the group out of its owner, lets go of its members and, when asked, frees it.  src: reasoned
    void Release(Member* keep, bool release);
};

void Scaleform_HashSetBase_RemoveAlt_MeshCacheItem(void** groupSet, Group** group);
void Scaleform_RefCountImpl_AddRef(Member* member);
void Scaleform_RefCountImpl_Release(Member* member);
void Scaleform_Render_Fence_Release(void* data);
// memmove, reached through its import thunk.
void* memmove_2(void* destination, const void* source, size_t size);

void Group::Release(Member* pskipMesh, bool freeMemory)
{
    Group* group = this;
    GroupOwner* owner = group->owner;
    group->prev->next = group->next;
    group->next->prev = group->prev;
    group->prev = (GroupLink*)-1;
    group->next = (GroupLink*)-1;
    owner->buckets[group->bucketIndex].usedSize -= group->size;

    if (group->state <= 1) {
        GroupLink* head = (GroupLink*)&group->links;
        for (GroupLink* link = group->links.next; link != head; link = link->next)
            link->parent = 0;
        head->prev = head;
        head->next = head;
    }

    if (group->state == 0) {
        void** groupSet = &group->owner->world->groupSet;
        Group* self = this;
        Scaleform_HashSetBase_RemoveAlt_MeshCacheItem(groupSet, &self);
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != pskipMesh)
                Scaleform_RefCountImpl_AddRef(member);
        }
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != pskipMesh) {
                SmallGroupList& groups = member->groups;
                Group** data = groups.size > 2 ? groups.storage.heap : groups.storage.local;
                for (uint64_t index = 0; index < groups.size; ++index) {
                    if (data[index] == this) {
                        data = groups.size > 2 ? groups.storage.heap : groups.storage.local;
                        memmove_2(&data[index], &data[index + 1], (groups.size - index - 1) * sizeof(Group*));
                        --groups.size;
                        if (groups.size == 2) {
                            Group** heap = groups.storage.heap;
                            Group** local = groups.storage.local;
                            local[0] = heap[0];
                            local[1] = heap[1];
                            Scaleform_Memory_pGlobalHeap->Deallocate(heap);
                        }
                        break;
                    }
                }
                if (member->groups.size == 0 && member->owner == 0 && member->listener)
                    member->listener->OnReleased(member);
            }
        }
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != pskipMesh)
                Scaleform_RefCountImpl_Release(member);
        }
    } else if (group->state == 1) {
        Member* member = group->members[0];
        if (member != pskipMesh) {
            member->activeGroup = 0;
            if (member->listener)
                member->listener->OnReleased(member);
        }
    }

    group->state = 2;
    if (freeMemory) {
        if (group->data)
            Scaleform_Render_Fence_Release(group->data);
        group->data = 0;
        Scaleform_Memory_pGlobalHeap->Deallocate(group);
    }
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_Destroy

// @f4 0x14243d010  Scaleform/render/Render_MeshCache.cpp:322
namespace ns_Scaleform_Render_MeshCacheListSet_EndFrame {
namespace Scaleform {
namespace Render {
enum MeshCacheListType {
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail
};

class MeshCacheItem;
class MeshCacheListSet;
template <class T>
struct ListNode {
    ListNode* pPrev;
    ListNode* pNext;
};

class MeshCacheItem : public ListNode<MeshCacheItem> {
public:
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
};

class MeshCacheListSet {
    struct ListSlot {
        typedef ListNode<MeshCacheItem> Node;
        Node Root;
        size_t Size;

        bool IsEmpty() { return Root.pNext == &Root; }

        void SetListType(MeshCacheListType type) {
            for (Node* item = Root.pNext; item != &Root; item = item->pNext)
                static_cast<MeshCacheItem*>(item)->ListType = type;
        }
    };

    void* pCache;
    ListSlot Slots[5];

    void Prepend(ListSlot& source, MeshCacheListType destinationType) {
        ListSlot::Node* first = source.Root.pNext;
        ListSlot& destination = Slots[destinationType];
        if (first == &source.Root)
            return;
        ListSlot::Node* last = source.Root.pPrev;
        source.Root.pNext = &source.Root;
        source.Root.pPrev = &source.Root;
        last->pNext = destination.Root.pNext;
        first->pPrev = &destination.Root;
        destination.Root.pNext->pPrev = last;
        destination.Root.pNext = first;
    }

public:
    void EndFrame();
    void PushListToFront(MeshCacheListType destination, MeshCacheListType source);
};

// src: PC_PDB_2019 0x14243d010
void MeshCacheListSet::EndFrame() {
    if (!Slots[MCL_InFlight].IsEmpty())
        PushListToFront(MCL_PrevFrame, MCL_InFlight);
    ListSlot& previousFrame = Slots[MCL_PrevFrame];
    previousFrame.SetListType(MCL_LRUTail);
    Prepend(previousFrame, MCL_LRUTail);
    Slots[MCL_LRUTail].Size += previousFrame.Size;
    previousFrame.Size = 0;

    ListSlot& thisFrame = Slots[MCL_ThisFrame];
    thisFrame.SetListType(MCL_PrevFrame);
    Prepend(thisFrame, MCL_PrevFrame);
    Slots[MCL_PrevFrame].Size += thisFrame.Size;
    thisFrame.Size = 0;
}
}
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_EndFrame

// @f4 0x14243d0f0  Scaleform/render/Render_MeshCache.cpp:852
class Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Handle(void* value); // 0x68
};

struct Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Source
{
    uint8_t unk00[0xb8];
    void*   value; // 0xb8
};

// Reasoned: hands the source's value (0x08 -> 0xb8) to the target at 0x10.
struct Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Owner
{
    void Scaleform_Render_ComplexMeshVertexOutput_EndOutput();

    uint64_t               unk00;
    Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Source* source; // 0x08
    Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Target* target; // 0x10
};

void Scaleform_Render_ComplexMeshVertexOutput_EndOutput_Owner::Scaleform_Render_ComplexMeshVertexOutput_EndOutput()
{
    target->Handle(source->value);
}

// @f4 0x14243d110  Scaleform/render/Render_MeshCache.cpp:470
class Scaleform_Render_MeshVertexOutput_EndOutput_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Handle(void* value); // 0x68
};

// Reasoned: while flag 1 (0x38) is set, hands the value at 0x50 to the target at 0x08.
struct Scaleform_Render_MeshVertexOutput_EndOutput_Owner
{
    void Scaleform_Render_MeshVertexOutput_EndOutput();

    uint64_t               unk00;
    Scaleform_Render_MeshVertexOutput_EndOutput_Target* target; // 0x08
    uint8_t                unk10[0x28];
    uint8_t                flags;  // 0x38
    uint8_t                unk39[0x17];
    void*                  value;  // 0x50
};

void Scaleform_Render_MeshVertexOutput_EndOutput_Owner::Scaleform_Render_MeshVertexOutput_EndOutput()
{
    if (flags & 1)
        target->Handle(value);
}

// @f4 0x14243d130  Scaleform/render/Render_MeshCache.cpp:287
namespace ns_Scaleform_Render_MeshCacheListSet_EvictAll {
namespace Scaleform
{
    typedef size_t UPInt;

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* p) const { return p == (const T*)&Root; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<T> Root;
    };

    namespace Render
    {
        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            bool IsPending(FenceType waitType) const
            {
                if (!HasData || !pImpl)
                    return false;
                return pImpl->IsPending(waitType);
            }

            void WaitFence(FenceType waitType) const
            {
                if (HasData && pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            uint16_t RefCount;
            bool HasData;
        };

        class MeshBase;
        class AllocAddr;

        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            Fence* GPUFence;
        };

        class MeshCache
        {
        public:
            virtual ~MeshCache();
            virtual void v08();
            virtual void v10();
            virtual void v18();
            virtual void v20();
            virtual void v28();
            virtual void v30();
            virtual void v38();
            virtual bool Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0) = 0;
        };

        enum MeshCacheListType
        {
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                UPInt Size;
            };

            void EvictAll();

            MeshCache* pCache;
            ListSlot Slots[MCL_ItemCount];
        };
    }
}

// src: PC_PDB_2019 0x14243d130
void Scaleform::Render::MeshCacheListSet::EvictAll()
{
    for (unsigned i = 0; i < MCL_ItemCount; i++)
    {
        if (i == MCL_PendingFree)
            continue;
        while (!Slots[i].IsEmpty())
            pCache->Evict(Slots[i].GetFirst());
    }

    // Evict items which are pending free, waiting for the GPU to release each one first.
    while (!Slots[MCL_PendingFree].IsEmpty())
    {
        MeshCacheItem* pitem = Slots[MCL_PendingFree].GetFirst();
        while (!Slots[MCL_PendingFree].IsNull(pitem))
        {
            if (pitem->GPUFence && pitem->GPUFence->IsPending(FenceType_Vertex))
                pitem->GPUFence->WaitFence(FenceType_Vertex);
            pCache->Evict(pitem);
            pitem = Slots[MCL_PendingFree].GetFirst();
        }
    }
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_EvictAll

// @f4 0x14243d220  Scaleform/render/Render_MeshCache.cpp:228
// Drains a circular queue: while the queue (sentinel node) is not empty, the handler processes its first node
// (virtual slot 8; it unlinks what it handles) and the loop stops with true once the handler's result reaches the
// limit. Returns false when the queue empties first. Real names unknown.

struct QueueNode
{
    QueueNode* next;   // 00
    QueueNode* prev;   // 08
};

class Handler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual size_t Process(QueueNode* node, void* context, void* extra);   // slot 8
};

struct Drainer
{
    bool Drain(QueueNode* queue, void* context, size_t limit);

    Handler* handler;   // 00
};

bool Drainer::Drain(QueueNode* queue, void* context, size_t limit)
{
    while (queue->next != queue) {
        if (handler->Process(queue->next, context, 0) >= limit)
            return true;
    }
    return false;
}

// @f4 0x14243d290  Scaleform/render/Render_MeshCache.cpp:245
namespace ns_Scaleform_Render_MeshCacheListSet_EvictLRUTillLimit {
namespace Scaleform
{
class AllocAddr;

namespace Render
{
class MeshBase;
class MeshCacheItem;

class MeshCache
{
public:
    virtual ~MeshCache();
    virtual void ClearCache();
    virtual void EndFrame();
    virtual void BeginFrame();
    virtual void LockBuffers();
    virtual void UnlockBuffers();
    virtual void GetStats();
    virtual bool SetParams();
    virtual size_t Evict(MeshCacheItem* item, AllocAddr* allocator = 0, MeshBase* skipMesh = 0);
};

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        MeshCacheItem* first;
        MeshCacheItem* last;
        size_t Size;

        MeshCacheItem* GetFirst() const { return first; }
        bool IsNull(const MeshCacheItem* item) const { return item == reinterpret_cast<const MeshCacheItem*>(this); }
    };

    bool EvictLRUTillLimit(ListSlot& slot, AllocAddr& allocator, size_t size, size_t limit);

    MeshCache* pCache;
};

// src: PC_PDB_2019 0x14243d290
bool MeshCacheListSet::EvictLRUTillLimit(ListSlot& list, AllocAddr& a, size_t size, size_t limit)
{
    MeshCacheItem* item = list.GetFirst();
    while (!list.IsNull(item) && (list.Size > limit))
    {
        if (pCache->Evict(item, &a) >= size)
            return true;
        item = list.GetFirst();
    }
    return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshCacheListSet_EvictLRUTillLimit

// @f4 0x14243d310  Scaleform/render/Render_MeshCache.cpp:263
namespace ns_Scaleform_Render_MeshCacheListSet_EvictPendingFree {
namespace Scaleform { namespace Render {

enum FenceType { Fence_Vertex };

class FenceImpl {
public:
    bool IsPending(FenceType type) const;
    void WaitFence(FenceType type) const;
};

struct FenceHolder {
    FenceImpl* impl;
    char pad[2];
    bool valid;
};

struct ListNode {
    void* pad0;
    ListNode* next;
    char pad1[0x40];
    FenceHolder* fence;
};

struct Processor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Process(ListNode* node, void* arg, int flags);
};

struct Owner {
    Processor* processor;
    char pad[0x78];
    void* listRootPrev;
    ListNode* first;
};

}}

using namespace Scaleform::Render;

bool Scaleform_Render_MeshCacheListSet_EvictPendingFree(Owner* self, void* a, bool forceWait)
{
    ListNode* root = (ListNode*)&self->listRootPrev;
    ListNode* node = root->next;
    while (node != root) {
        ListNode* next = node->next;
        if (forceWait && node->fence && node->fence->valid && node->fence->impl
            && node->fence->impl->IsPending(Fence_Vertex)) {
            if (node->fence->valid && node->fence->impl)
                node->fence->impl->WaitFence(Fence_Vertex);
        }
        self->processor->Process(node, a, 0);
        node = next;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_EvictPendingFree

// @f4 0x14243d3c0  Scaleform/render/Render_MeshCache.cpp:173
namespace ns_Scaleform_Render_MeshCacheItem_FindMeshSourceBatch {
namespace Scaleform { namespace Render {
class MeshCacheItem;
class MeshBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    unsigned VertexCount;   // 44
    unsigned IndexCount;    // 48
};
template <class T, int N>
class ArrayReserveLH_Mov {
public:
    unsigned __int64 GetSize() const { return Size; }
    T* GetData() { return Size > N ? pHeapData : StaticData; }
    unsigned __int64 Size;   // 00
    union {
        T* pHeapData;
        T StaticData[N];
    };
};
class Mesh : public MeshBase {
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    ArrayReserveLH_Mov<MeshCacheItem*, 2> CacheItems;   // a0
};
class MeshCacheItem {
public:
    static MeshCacheItem* FindMeshSourceBatch(Mesh* pmesh, unsigned* pprevVertexCount, unsigned* pprevIndexCount, MeshCacheItem* pskipBatch);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    unsigned MeshCount;      // 34
    MeshBase** pMeshes;      // 38
};
}}

using namespace Scaleform::Render;

// src: PC_PDB_2019 0x14243d3c0
MeshCacheItem* MeshCacheItem::FindMeshSourceBatch(Mesh* pmesh, unsigned* pprevVertexCount, unsigned* pprevIndexCount, MeshCacheItem* pskipBatch) {
    MeshCacheItem* pbatch = 0;
    MeshCacheItem** items = pmesh->CacheItems.GetData();
    for (unsigned i = 0; i < pmesh->CacheItems.GetSize(); i++) {
        if (items[i] && items[i] != pskipBatch) {
            pbatch = items[i];
            break;
        }
    }
    *pprevVertexCount = 0;
    *pprevIndexCount = 0;
    for (unsigned j = 0; j < pbatch->MeshCount; j++) {
        MeshBase* pm = pbatch->pMeshes[j];
        if (pmesh == pm)
            break;
        *pprevVertexCount += pm->VertexCount;
        *pprevIndexCount += pm->IndexCount;
    }
    return pbatch;
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_FindMeshSourceBatch

// @f4 0x14243d470  Scaleform/render/Render_MeshCache.cpp:956
namespace ns_Scaleform_Render_MeshCache_GenerateMesh {
// src: PC_PDB_2019 0x14243d470 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_Render_MeshVertexOutput_vftable[];

uint8_t* Scaleform_Render_MeshCache_GenerateMesh(uint8_t* self, uint8_t* a1, uint8_t* mesh, uint8_t* sourceFormat, uint8_t* singleFormat, uint8_t* batchFormat, bool waitForCache)
{
    uint64_t out[12];
    uint64_t t0;
    uint32_t t1;
    *(uint64_t*)((uint8_t*)out + 0x8) = (uint64_t)self;
    t0 = *(uint64_t*)(mesh + 0x58);
    *(uint64_t*)(out) = (uint64_t)Scaleform_Render_MeshVertexOutput_vftable;
    *(uint8_t*)((uint8_t*)out + 0x10) = (uint8_t)(uint8_t)waitForCache;
    *(uint64_t*)((uint8_t*)out + 0x18) = (uint64_t)mesh;
    *(uint64_t*)((uint8_t*)out + 0x28) = (uint64_t)singleFormat;
    *(uint64_t*)((uint8_t*)out + 0x20) = (uint64_t)sourceFormat;
    t1 = *(uint32_t*)(mesh + 0x98);
    *(uint64_t*)((uint8_t*)out + 0x30) = (uint64_t)batchFormat;
    *(uint32_t*)((uint8_t*)out + 0x38) = 6;
    *(__m128i*)((uint8_t*)out + 0x40) = _mm_setzero_si128();
    *(uint64_t*)((uint8_t*)out + 0x50) = (uint64_t)0;
    ((void (*)(uint64_t, uint8_t*, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x18))(t0, mesh, ((uint8_t*)out), t1);
    *(uint32_t*)(a1) = *(uint32_t*)((uint8_t*)out + 0x38);
    return a1;
}
}   // namespace ns_Scaleform_Render_MeshCache_GenerateMesh

// @f4 0x14243d500  Scaleform/render/Render_MeshCache.cpp:737
namespace ns_Scaleform_Render_MeshCache_StagingBufferPrep_GenerateMeshes {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.cpp, MeshCache::StagingBufferPrep::GenerateMeshes
// src: PC_PDB_2019 0x14243d500

extern const void* const Scaleform_Render_MeshVertexOutput_vftable[];

namespace Scaleform { namespace Render {

typedef size_t UPInt;
class MeshCacheItem;
struct VertexFormat;
class Mesh;

class MeshStagingBuffer
{
public:
    bool IsCached(Mesh* pmesh);
    void PinMesh(Mesh* pmesh);
    char pad[8];
    UPInt TotalPinnedSize;
};

class MeshCache
{
public:
    char pad[0x70];
    MeshStagingBuffer StagingBuffer;
};

struct MeshResult
{
    enum ResultType { Fail_General = 0x6 };
    MeshResult(ResultType val) : Value(val) { }
    ResultType Value;
};

struct MeshVertexOutput
{
    const void* const* vtable;
    MeshCache* pCache;
    bool WaitForCache;
    Mesh* pMesh;
    const VertexFormat* pSourceFormat;
    const VertexFormat* pSingleFormat;
    const VertexFormat* pBatchFormat;
    MeshResult Result;
    unsigned char* pVertexDataStart;
    unsigned short* pIndexDataStart;
    MeshCacheItem* BatchData;

    MeshVertexOutput(Mesh* mesh, MeshCache* cache, const VertexFormat* sourceFormat,
                     const VertexFormat* singleFormat, const VertexFormat* batchFormat,
                     bool waitForCache)
        : vtable(Scaleform_Render_MeshVertexOutput_vftable), pCache(cache), WaitForCache(waitForCache), pMesh(mesh),
          pSourceFormat(sourceFormat), pSingleFormat(singleFormat), pBatchFormat(batchFormat),
          Result(MeshResult::Fail_General), pVertexDataStart(0), pIndexDataStart(0), BatchData(0)
    {
    }
    const MeshResult& GetResult() const { return Result; }
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void v01();
    virtual void v02();
    virtual void GetData(Mesh* mesh, MeshVertexOutput* out, unsigned flags);
};

class Mesh
{
public:
    char pad0[0x28];
    UPInt StagingBufferSize;
    char pad1[0x40 - 0x30];
    unsigned PinCount;
    char pad2[0x58 - 0x44];
    MeshProvider* pProvider;
    char pad3[0x98 - 0x60];
    unsigned MeshGenFlags;
    unsigned pad4;
    struct
    {
        UPInt Size;
        MeshCacheItem* Items[1];
        UPInt GetSize() const { return Size; }
        MeshCacheItem* operator[](UPInt i) const { return Items[i]; }
    } CacheItems;
    MeshProvider* GetProvider() const { return pProvider; }
    unsigned GetMeshGenFlags() const { return MeshGenFlags; }
};

struct MeshContent
{
    Mesh** pMeshes;
    UPInt Size;
    UPInt Stride;
    unsigned HashKey;
    unsigned GetMeshCount() const { return (unsigned)Size; }
    Mesh* operator[](unsigned i) const { return *(Mesh**)((char*)pMeshes + Stride * i); }
};

inline bool MeshStagingBuffer::IsCached(Mesh* pmesh) { return pmesh->StagingBufferSize != 0; }
inline void MeshStagingBuffer::PinMesh(Mesh* pmesh)
{
    if (!pmesh->PinCount)
        TotalPinnedSize += pmesh->StagingBufferSize;
    pmesh->PinCount++;
}

class StagingBufferPrep
{
public:
    void GenerateMeshes(MeshCacheItem* skipBatch);

    MeshCache* pCache;
    MeshContent& MC;
    bool CanCopyData;
    bool PinMeshes;
    const VertexFormat* pVertexFormat;
    bool PinnedFlagArray[256];

    MeshResult GenerateMesh(Mesh* mesh)
    {
        MeshVertexOutput out(mesh, pCache, pVertexFormat, 0, 0, false);
        mesh->GetProvider()->GetData(mesh, &out, mesh->GetMeshGenFlags());
        return out.GetResult();
    }
};

void StagingBufferPrep::GenerateMeshes(MeshCacheItem* skipBatch)
{
    unsigned imesh;
    const unsigned meshCount = MC.GetMeshCount();
    MeshStagingBuffer& sbuffer = pCache->StagingBuffer;

    if (CanCopyData)
    {
        for (imesh = 0; imesh < meshCount; imesh++)
        {
            Mesh* pmesh = MC[imesh];

            if (!PinnedFlagArray[imesh] && (pmesh->CacheItems.GetSize() == 0 ||
                (pmesh->CacheItems.GetSize() == 1 && pmesh->CacheItems[0] == skipBatch)))
            {
                if (!sbuffer.IsCached(pmesh))
                {
                    MeshResult mr = GenerateMesh(pmesh);
                }
                if (PinMeshes || pmesh->PinCount == 0)
                    sbuffer.PinMesh(pmesh);
            }
        }
    }
    else
    {
        for (imesh = 0; imesh < meshCount; imesh++)
        {
            if (!PinnedFlagArray[imesh])
            {
                Mesh* pmesh = MC[imesh];
                if (!sbuffer.IsCached(pmesh))
                {
                    MeshResult mr = GenerateMesh(pmesh);
                }
                if (PinMeshes || pmesh->PinCount == 0)
                    sbuffer.PinMesh(pmesh);
            }
        }
    }

    PinMeshes = false;
}

}}
}   // namespace ns_Scaleform_Render_MeshCache_StagingBufferPrep_GenerateMeshes

// @f4 0x14243d780  Scaleform/render/Render_MeshCache.cpp:933
namespace ns_Scaleform_Render_MeshCache_GetItemUseStatus {
struct MeshCacheItem
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

uint32_t Scaleform_Render_MeshCache_GetItemUseStatus(void* object, const MeshCacheItem* item)
{
    switch (item->unknown018)
    {
    case 1:
        return Scaleform::Render::MUS_InUse;
    case 2:
        return Scaleform::Render::MUS_ThisFrame;
    case 3:
        return Scaleform::Render::MUS_PrevFrame;
    case 4:
        return Scaleform::Render::MUS_LRUTail;
    }
    return Scaleform::Render::MUS_Uncached;
}
}   // namespace ns_Scaleform_Render_MeshCache_GetItemUseStatus

// @f4 0x14243d7b0  Scaleform/kernel/sf_list.h:146
__int64 Scaleform_List_GetLast_MeshStagingNode(const __int64* value)
{
    return *value;
}

// @f4 0x14243d7c0  Scaleform/kernel/sf_list.h:146
namespace ns_Scaleform_List_GetLast_MeshCacheItem {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_List_GetLast_MeshCacheItem(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_List_GetLast_MeshCacheItem

// @f4 0x14243d7d0  Scaleform/render/Render_MeshCache.h:142
namespace ns_Scaleform_Render_MeshCacheItem_GetListType {
struct MeshCacheItem
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int GetListType() const;
};
int MeshCacheItem::GetListType() const
{
    return unk18;
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_GetListType

// @f4 0x14243d7e0  Scaleform/render/Render_MeshCache.h:524
// Reports that no special handling is requested.
int Scaleform_Render_MeshCache_GetQueueMode()
{
    return 0;
}

// @f4 0x14243d7f0  Scaleform/render/Render_MeshCache.cpp:821
namespace ns_Scaleform_Render_ComplexMeshVertexOutput_GetResult {
struct ComplexMeshVertexOutput
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int AllocState;
    int GetResult() const;
};
int ComplexMeshVertexOutput::GetResult() const
{
    return AllocState;
}
}   // namespace ns_Scaleform_Render_ComplexMeshVertexOutput_GetResult

// @f4 0x14243d800  Scaleform/render/Render_MeshCache.cpp:398
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* Scaleform_Render_MeshVertexOutput_GetResult(UnkObject* self) {
    return &self->unk38;
}

// @f4 0x14243d810  Scaleform/render/Render_MeshCache.h:688
// Does nothing (an empty override or callback).
void Scaleform_Render_MeshCache_GetStats()
{
}

// @f4 0x14243d820  Scaleform/render/Render_MeshCache.cpp:220
namespace ns_Scaleform_Render_MeshCacheItem_GetUseStatus {
struct MeshCacheItem;
struct MeshCacheListSet;
class MeshCache;

struct MeshCacheItem
{
	char pad00[0x10];
	MeshCacheListSet* p10;
    void GetUseStatus();
};

struct MeshCacheListSet
{
	MeshCache* pCache;
};

class MeshCache
{

public:
	virtual void V0();
	virtual void UnlockBuffers();
	virtual void GetQueueMode();
	virtual void BeginFrame();
	virtual void EndFrame();
	virtual void LockBuffers();
	virtual void AreBuffersLocked();
	virtual void GetItemUseStatus(MeshCacheItem*);
};

void MeshCacheItem::GetUseStatus()
{
	p10->pCache->GetItemUseStatus(this);
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_GetUseStatus

// @f4 0x14243d840  Scaleform/render/Render_MeshCache.cpp:566
namespace ns_Scaleform_Render_MeshStagingBuffer_Initialize {
// Scaleform::Render::MeshStagingBuffer::Initialize  // src: PDB 1.10.155
// Scaleform_Render_MeshStagingBuffer_Reset is MeshStagingBuffer::Reset.  // src: PDB 1.10.155

extern "C" void Scaleform_Render_MeshStagingBuffer_Reset(void* self);

struct MemoryHeapVtable
{
    void* slots[10];
    unsigned char* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct MemoryHeap
{
    MemoryHeapVtable* vtable;
};

struct MeshStagingBuffer
{
    unsigned char* pBuffer;            // 0x00
    unsigned __int64 BufferSize;       // 0x08
    unsigned __int64 TotalPinnedSize;  // 0x10
    unsigned __int64 PinSizeLimit;     // 0x18
    bool Initialize(MemoryHeap* pheap, unsigned __int64 size);
};

bool MeshStagingBuffer::Initialize(MemoryHeap* pheap, unsigned __int64 size)
{
    if (pBuffer != nullptr && size != BufferSize)
        Scaleform_Render_MeshStagingBuffer_Reset(this);

    unsigned char* buffer = pheap->vtable->Alloc_2(pheap, size, 0);
    pBuffer = buffer;
    if (buffer == nullptr)
        return false;

    BufferSize = size;
    PinSizeLimit = size >> 1;
    TotalPinnedSize = 0;
    return true;
}
}   // namespace ns_Scaleform_Render_MeshStagingBuffer_Initialize

// @f4 0x14243d940  Scaleform/render/Render_MeshCache.h:539
// Always false (a trivial override).
bool Scaleform_Render_MeshCache_LockBuffers()
{
    return false;
}

// @f4 0x14243d950  Scaleform/render/Render_MeshCache.cpp:215
namespace ns_Scaleform_Render_MeshCacheItem_NotifyMeshRelease {
struct MeshCacheItem;
struct MeshCacheListSet;
class MeshCache;

struct MeshCacheItem
{
	char pad00[0x10];
	MeshCacheListSet* p10;
    void NotifyMeshRelease(unsigned __int64 auiArg1);
};

struct MeshCacheListSet
{
	MeshCache* p0;
};

class MeshCache
{

public:
	virtual void V0();
	virtual void UnlockBuffers();
	virtual void GetQueueMode();
	virtual void BeginFrame();
	virtual void EndFrame();
	virtual void LockBuffers();
	virtual void AreBuffersLocked();
	virtual void GetItemUseStatus();
	virtual void Evict(MeshCacheItem*, unsigned int, unsigned __int64);
};

void MeshCacheItem::NotifyMeshRelease(unsigned __int64 pmesh)
{
	p10->p0->Evict(this, 0, pmesh);
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_NotifyMeshRelease

// @f4 0x14243d970  Scaleform/kernel/SF_RefCount.h:515
struct Obj {
    void* m_value;
};

void Scaleform_Ptr_Scaleform_Render_Fence_NullWithoutRelease(Obj* self) { self->m_value = 0; }

// @f4 0x14243d980  Scaleform/render/Render_MeshCache.h:377
struct Scaleform_Render_MeshStagingBuffer_PinMesh_Item
{
    uint8_t  unk00[0x28];
    uint64_t size;  // 0x28
    uint8_t  unk30[0x10];
    uint32_t count; // 0x40
};

// Reasoned: counts an item, adding its size to the total the first time.
struct Scaleform_Render_MeshStagingBuffer_PinMesh_Total
{
    void Scaleform_Render_MeshStagingBuffer_PinMesh(Scaleform_Render_MeshStagingBuffer_PinMesh_Item* item);

    uint8_t  unk00[0x10];
    uint64_t total; // 0x10
};

void Scaleform_Render_MeshStagingBuffer_PinMesh_Total::Scaleform_Render_MeshStagingBuffer_PinMesh(Scaleform_Render_MeshStagingBuffer_PinMesh_Item* item)
{
    if (item->count == 0)
        total += item->size;
    ++item->count;
}

// @f4 0x14243d9a0  Scaleform/render/Render_MeshCache.cpp:967
namespace ns_Scaleform_Render_MeshCache_PrepareComplexMesh {
// src: PC_PDB_2019 0x14243d9a0
// Scaleform::Render::MeshCache::PrepareComplexMesh

extern const void* Scaleform_Render_ComplexMeshVertexOutput_vftable;  // ComplexMeshVertexOutput vtable

struct MeshCacheItem;
struct ComplexMesh;

struct MeshCache;

struct VertexOutput
{
    const void* const* vtable;
    ComplexMesh*       mesh;
    MeshCache*         cache;
    void*              fillData;
    bool               waitForCache;
    void*              reserved;
    int32_t            status;
    void*              resultMesh;
    void*              resultBatch;

    VertexOutput(MeshCache* ownerCache, ComplexMesh* sourceMesh, void* sourceFill, bool wait)
        : mesh(sourceMesh), cache(ownerCache), fillData(sourceFill), waitForCache(wait)
    {
        vtable = &Scaleform_Render_ComplexMeshVertexOutput_vftable;
        status = 4;
    }
};

struct MeshProvider
{
    virtual void Reserved0();
    virtual void AddRef();
    virtual void Release();
    virtual void GetData(ComplexMesh* mesh, VertexOutput* output, uint32_t meshGenFlags);
};

struct PrimitiveFillManager
{
    void* reserved0;
    void* reserved1;
    void* pHAL;
};

struct ComplexMesh
{
    uint8_t         header[0x58];
    MeshProvider*   provider;
    uint8_t         pad60[0x98 - 0x60];
    uint32_t        meshGenFlags;
    uint8_t         pad9c[0xb0 - 0x9c];
    PrimitiveFillManager* fillDataHolder;
    MeshCacheItem*  cacheItem;
    bool            hasFailed;
};

struct MeshCache
{
    void MoveToCacheListFront(int listType, MeshCacheItem* item);
    bool PrepareComplexMesh(ComplexMesh* mesh, bool waitForCache);
};

bool MeshCache::PrepareComplexMesh(ComplexMesh* mesh, bool waitForCache)
{
    if (mesh && !mesh->hasFailed)
    {
        if (!mesh->cacheItem)
        {
            VertexOutput out(this, mesh, mesh->fillDataHolder->pHAL, waitForCache);
            mesh->provider->GetData(mesh, &out, mesh->meshGenFlags);
            if (out.status == 0)
                return false;
            if (out.status != 3)
                return true;
        }
        if (mesh->cacheItem)
            MoveToCacheListFront(1, mesh->cacheItem);
    }
    return true;
}
}   // namespace ns_Scaleform_Render_MeshCache_PrepareComplexMesh

// @f4 0x14243dad0  Scaleform/render/Render_MeshCache.h:264
namespace ns_Scaleform_Render_MeshCacheListSet_PushListToFront {
// src: PC_PDB_2019 0x14243dad0
namespace Scaleform {
namespace Render {

enum MeshCacheListType {
    MCL_Free = 0
};

struct MeshCache;

struct MeshCacheItem {
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    unsigned long long unk10;
    int ListType;
};

class MeshCacheListSet {
public:
    struct ListSlot {
        MeshCacheItem* pPrev;
        MeshCacheItem* pNext;
        unsigned long long Size;
    };

    void PushListToFront(MeshCacheListType to, MeshCacheListType from);

    MeshCache* pCache;
    ListSlot Slots[6];
};

void MeshCacheListSet::PushListToFront(MeshCacheListType to, MeshCacheListType from)
{
    ListSlot* src = &Slots[from];
    MeshCacheItem* root = reinterpret_cast<MeshCacheItem*>(src);
    for (MeshCacheItem* p = src->pNext; p != root; p = p->pNext)
        p->ListType = to;
    ListSlot* dst = &Slots[to];
    MeshCacheItem* first = src->pNext;
    if (first != root) {
        MeshCacheItem* last = src->pPrev;
        src->pNext = root;
        src->pPrev = root;
        last->pNext = dst->pNext;
        first->pPrev = reinterpret_cast<MeshCacheItem*>(dst);
        dst->pNext->pPrev = last;
        dst->pNext = first;
    }
    Slots[to].Size += src->Size;
    src->Size = 0;
}

}
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_PushListToFront

// @f4 0x14243db50  Scaleform/render/render_containers.h:1278
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Remove {
extern "C" void* memmove_2(void* dst, const void* src, size_t count);

namespace Scaleform {
namespace Render {

class MeshCacheItem;

class SysHeapLike {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

extern SysHeapLike* Scaleform_Memory_pGlobalHeap;

template <class T, uint32_t N>
class ArrayReserveLH_Mov {
public:
    void Remove(T const& val);

    uint64_t Size;
    union {
        T Data[N];
        T* pData;
    };
};

}
}

// src: PC_PDB_2019 0x14243db50
void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem*, 2>::Remove(Scaleform::Render::MeshCacheItem* const& val)
{
    uint64_t count = this->Size;
    Scaleform::Render::MeshCacheItem** data = count > 2 ? this->pData : this->Data;
    uint64_t index = 0;
    if (count != 0) {
        Scaleform::Render::MeshCacheItem* const value = val;
        do {
            if (data[index] == value) {
                Scaleform::Render::MeshCacheItem** current = count > 2 ? this->pData : this->Data;
                memmove_2(current + index, current + index + 1, (count - index) * sizeof(Scaleform::Render::MeshCacheItem*) - sizeof(Scaleform::Render::MeshCacheItem*));
                --this->Size;
                if (this->Size == 2) {
                    Scaleform::Render::MeshCacheItem** oldData = this->pData;
                    Scaleform::Render::MeshCacheItem** dst = this->Data;
                    dst[0] = oldData[0];
                    dst[1] = oldData[1];
                    Scaleform_Memory_pGlobalHeap->Free(oldData);
                }
                return;
            }
            ++index;
        } while (index < count);
    }
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_Remove

// @f4 0x14243dc00  Scaleform/render/render_containers.h:1261
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_RemoveAt_MeshCacheItem {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;

struct Object
{
    unsigned __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* __restrict Scaleform_Memory_pGlobalHeap;
void memmove_2(Object3*, void*, unsigned __int64);

void Scaleform_Render_ArrayReserveLH_Mov_RemoveAt_MeshCacheItem(Object* apArg1, unsigned __int64 index)
{
    void* value2;
    Object2* value3;
    if ((unsigned __int64)((unsigned __int64)apArg1->m0) > 2) {
        Object2* sub = (Object2*)&apArg1->m8;
        value2 = sub->m0;
        value3 = sub;
    } else {
        value2 = &apArg1->m8;
    }
    value3 = (Object2*)&apArg1->m8;
    Object3* sub2 = (Object3*)((uint8_t*)value2 + index * 8);
    memmove_2(sub2, &sub2->m8, (apArg1->m0 - index) * 8 - 8);
    --(*(__int64*)&apArg1->m0);
    if ((unsigned __int64)(*(void**)&apArg1->m0) == 2)
    {
        Object4* value5 = value3->m0;
        value3->m0 = (Object4*)value3->m0->m0;
        value3->m8 = value5->m8;
        Scaleform_Memory_pGlobalHeap->Free(value5);
        return;
    }
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_RemoveAt_MeshCacheItem

// @f4 0x14243dcb0  Scaleform/render/Render_Primitive.h:404
namespace ns_Scaleform_Render_Mesh_RemoveMeshCacheItem {
struct Subscription;
struct Mesh;

struct SubscriptionList
{
    size_t count;
    union
    {
        Subscription* inlineEntries[2];
        Subscription** heapEntries;
    };
};

struct MeshProvider
{
    virtual ~MeshProvider();
    virtual void OnSubscribe(Mesh* source);
    virtual void OnActivate(Mesh* source);
    virtual void OnDeactivate(Mesh* source);
    virtual void OnEmpty(Mesh* source);
};

void Scaleform_Render_ArrayReserveLH_Mov_Remove(SubscriptionList* list, Subscription* const& subscription);

struct Mesh
{
    uint8_t sourceHeader[0x28];
    SubscriptionList activeSubscriptions;
    uint8_t ownerData[0x18];
    MeshProvider* owner;
    uint8_t sourceData[0x40];
    SubscriptionList pendingSubscriptions;

    void Scaleform_Render_Mesh_RemoveMeshCacheItem(Subscription* subscription);
};

void Mesh::Scaleform_Render_Mesh_RemoveMeshCacheItem(Subscription* p)
{
    Scaleform_Render_ArrayReserveLH_Mov_Remove(&pendingSubscriptions, p);
    if (!pendingSubscriptions.count && !activeSubscriptions.count && owner)
        owner->OnEmpty(this);
}
}   // namespace ns_Scaleform_Render_Mesh_RemoveMeshCacheItem

// @f4 0x14243dd10  Scaleform/render/Render_MeshCache.cpp:579
namespace ns_Scaleform_Render_MeshStagingBuffer_Reset {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.cpp, MeshStagingBuffer::Reset
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_List.h (ListNode, List), Src/Kernel/SF_Memory.h (SF_FREE)
// src: PC_PDB_2019 0x14243dd10

namespace Scaleform {

typedef uint8_t UByte;
typedef uint64_t UPInt;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };

    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return Root.pNext; }
          ValueType* GetFirst()       { return Root.pNext; }

    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }

private:
    ListNode<B> Root;
};

class MeshStagingNode : public ListNode<MeshStagingNode>
{
public:
    virtual ~MeshStagingNode();
    virtual void OnStagingNodeEvict();
    UPInt Pad18;
    UPInt StagingBufferOffset;
    UPInt StagingBufferIndexOffset;
};

class GlobalHeapStub
{
public:
    virtual ~GlobalHeapStub();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern GlobalHeapStub* Scaleform_Memory_pGlobalHeap;

class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode> MeshList;
public:
    void    Reset();
};

void MeshStagingBuffer::Reset()
{
    if (!pBuffer)
        return;

    while (!MeshList.IsEmpty())
    {
        MeshStagingNode *p = MeshList.GetFirst();
        p->StagingBufferOffset      = 0;
        p->StagingBufferIndexOffset = 0;
        p->RemoveNode();
        p->OnStagingNodeEvict();
    }

    Scaleform_Memory_pGlobalHeap->Free(pBuffer);
    pBuffer    = 0;
    BufferSize = 0;
    TotalPinnedSize = 0;
}

} // Scaleform
}   // namespace ns_Scaleform_Render_MeshStagingBuffer_Reset

// @f4 0x14243ddd0  Scaleform/render/Render_MeshCache.cpp:875
struct MeshGroup {
    uint8_t unk00[0x18];
    uint32_t firstIndex;
    uint8_t unk1c[0x1c];
};

struct MeshData {
    uint8_t unk00[0xf0];
    MeshGroup* groups;
};

struct DynamicMesh {
    void Scaleform_Render_ComplexMeshVertexOutput_SetIndices(uint32_t group, uint32_t offset, const uint16_t* indices, uint32_t count);

    uint64_t unk00;
    MeshData* data;
    uint8_t unk10[0x20];
    uint32_t mode;
    uint32_t unk34;
    uint64_t unk38;
    uint16_t* indices;
};

// Copies indices into the group's slice of the index buffer.
void DynamicMesh::Scaleform_Render_ComplexMeshVertexOutput_SetIndices(uint32_t group, uint32_t offset, const uint16_t* source, uint32_t count) {
    if (mode == 3) {
        uint16_t* target = indices + (static_cast<size_t>(data->groups[group].firstIndex) + offset);
        memcpy(target, source, static_cast<size_t>(count) * sizeof(uint16_t));
    }
}

// @f4 0x14243de10  Scaleform/render/Render_MeshCache.cpp:506
namespace ns_Scaleform_Render_MeshVertexOutput_SetIndices {
class MeshCache {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SetLargeMeshIndices(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t, uint64_t, uint64_t) = 0;
};
uint64_t memcpy_2(uint64_t, uint64_t, uint64_t, uint32_t);

void Scaleform_Render_MeshVertexOutput_SetIndices(uint64_t self, uint32_t fillIndex, uint32_t indexOffset, uint64_t indices, uint32_t indexCount)
{
    if (!(fillIndex != 0)) {
        const uint32_t value91 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        if (!(static_cast<int32_t>(value91) > static_cast<int32_t>(1))) {
            const uint8_t value241 = *reinterpret_cast<const uint8_t*>(self + 0x38);
            if (!((value241 & 1) != 0)) {
                const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0x18);
                const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value301 + 0x68);
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value341 + 0x38);
                memcpy_2((value431 + value501) + (static_cast<uint64_t>(indexOffset) * 2), indices, (static_cast<uint64_t>(indexCount) + static_cast<uint64_t>(indexCount)), indexOffset);
            } else {
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(self + 0x48);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value791 = *reinterpret_cast<const uint64_t*>(self + 0x20);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(self + 0x50);
                const uint64_t value951 = *reinterpret_cast<const uint64_t*>(self + 0x28);
                reinterpret_cast<MeshCache*>(value751)->SetLargeMeshIndices(value861, value791, indexOffset, indices, indexCount, value951, value711);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_MeshVertexOutput_SetIndices

// @f4 0x14243de90  Scaleform/render/Render_MeshCache.cpp:1012
namespace ns_Scaleform_Render_MeshCache_SetLargeMeshIndices {
uint64_t memcpy_2(uint64_t, uint64_t, uint64_t);

uint8_t Scaleform_Render_MeshCache_SetLargeMeshIndices(uint64_t self, uint64_t pcacheItem, uint64_t pSourceFormat, uint64_t indexOffset, uint64_t pindices, uint64_t indexCount, uint64_t pDestFormat, uint64_t pdestIndex)
{
    memcpy_2(pdestIndex + (indexOffset * 2), pindices, (static_cast<uint64_t>(static_cast<uint32_t>(indexCount)) + static_cast<uint64_t>(static_cast<uint32_t>(indexCount))));
    return 1;
}
}   // namespace ns_Scaleform_Render_MeshCache_SetLargeMeshIndices

// @f4 0x14243dec0  Scaleform/render/Render_MeshCache.cpp:1001
uint64_t Scaleform_Render_ConvertVertices_Buffered_Render_Vertex(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint8_t Scaleform_Render_MeshCache_SetLargeMeshVertices(uint64_t self, uint64_t pcacheItem, uint64_t pSourceFormat, uint64_t vertexOffset, uint64_t pvertices, uint64_t vertexCount, uint64_t pDestFormat, uint64_t pdestStart)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(pDestFormat);
    Scaleform_Render_ConvertVertices_Buffered_Render_Vertex(pSourceFormat, pvertices, pDestFormat, ((vertexOffset * static_cast<uint64_t>(value1)) + pdestStart), static_cast<uint32_t>(vertexCount), 0);
    return 1;
}

// @f4 0x14243df00  Scaleform/render/Render_MeshCache.cpp:29
namespace ns_Scaleform_Render_MeshCacheItemUseNode_SetMeshItem {
struct MeshCacheItem {
    MeshCacheItem* next;
    MeshCacheItem* prev;
};

struct MeshCacheItemUseNode {
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    MeshCacheItem* pMeshItem;
};

extern "C" void Scaleform_Render_MeshCacheItemUseNode_SetMeshItem(MeshCacheItemUseNode* self, MeshCacheItem* p)
{
    if (self->pMeshItem != nullptr) {
        MeshCacheItem* head = self->pPrev;
        MeshCacheItem* tail = self->pNext;
        head->prev = tail;
        MeshCacheItem* tail2 = self->pNext;
        MeshCacheItem* head2 = self->pPrev;
        tail2->next = head2;
        self->pPrev = reinterpret_cast<MeshCacheItem*>(0xFFFFFFFFFFFFFFFFULL);
        self->pNext = reinterpret_cast<MeshCacheItem*>(0xFFFFFFFFFFFFFFFFULL);
    }
    self->pMeshItem = p;
    if (p != nullptr) {
        MeshCacheItem* link = reinterpret_cast<MeshCacheItem*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        self->pNext = link->prev;
        self->pPrev = link;
        link->prev->next = reinterpret_cast<MeshCacheItem*>(self);
        link->prev = reinterpret_cast<MeshCacheItem*>(self);
    }
}
}   // namespace ns_Scaleform_Render_MeshCacheItemUseNode_SetMeshItem

// @f4 0x14243df60  Scaleform/render/Render_MeshCache.cpp:914
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

void Scaleform_Render_MeshCache_SetRQCacheInterface(uint64_t self, uint64_t rqCaches)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value1 == rqCaches) {
        return;
    }
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x18) = rqCaches;
        if (rqCaches == 0) {
            return;
        }
        *reinterpret_cast<uint64_t*>(rqCaches) = self;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface_35*>(self)->Invoke();
        if (static_cast<uint8_t>(callResult1) == 0) {
            return;
        }
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        *reinterpret_cast<uint32_t*>(value6 + 0x10) = (*reinterpret_cast<const uint32_t*>(value6 + 0x10) | 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xfffffffeu);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(value3) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x18) = rqCaches;
    if (rqCaches == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(rqCaches) = self;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_35*>(self)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint32_t*>(value9 + 0x10) = (*reinterpret_cast<const uint32_t*>(value9 + 0x10) | 1);
    return;
}

// @f4 0x14243dfb0  Scaleform/render/Render_MeshCache.cpp:858
namespace ns_Scaleform_Render_ComplexMeshVertexOutput_SetVertices {
struct VertexFormat {
    uint32_t Size;
};

struct FillRecord {
    char unk00[0x08];
    VertexFormat* value;
    char unk10[0x10];
    uint64_t VertexByteOffset;
    char unk28[0x10];
};

struct Fill {
    char unk00[0x08];
    void* pFormat;
    char unk10[0x10];
};

struct ComplexMesh {
    char unk00[0xf0];
    FillRecord* FillRecords_Data_Data;
};

struct ComplexMeshVertexOutput {
    char unk00[0x08];
    ComplexMesh* pMesh;
    char unk10[0x18];
    Fill* pFills;
    uint32_t AllocState;
    char unk34[0x04];
    uint64_t pVertexDataStart;
};

void Scaleform_Render_ConvertVertices_Buffered_Render_Vertex(void* target, void* tag, VertexFormat* value, uint64_t computed, uint32_t flag, uint64_t extra);

void Scaleform_Render_ComplexMeshVertexOutput_SetVertices(ComplexMeshVertexOutput* context, uint32_t fillIndex, uint32_t vertexOffset, void* vertices, uint32_t vertexCount)
{
    if (context->AllocState != 3)
        return;

    Fill* item = &context->pFills[fillIndex];
    ComplexMesh* outer = context->pMesh;
    FillRecord* entry = &outer->FillRecords_Data_Data[fillIndex];
    VertexFormat* value = entry->value;

    uint64_t computed = (uint64_t)(vertexOffset * value->Size) + entry->VertexByteOffset + context->pVertexDataStart;

    Scaleform_Render_ConvertVertices_Buffered_Render_Vertex(item->pFormat, vertices, value, computed, vertexCount, 0);
}
}   // namespace ns_Scaleform_Render_ComplexMeshVertexOutput_SetVertices

// @f4 0x14243e010  Scaleform/render/Render_MeshCache.cpp:479
namespace ns_Scaleform_Render_MeshVertexOutput_SetVertices {
class MeshCache {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t SetLargeMeshVertices(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t, uint64_t, uint64_t) = 0;
};
uint64_t memcpy_2(uint64_t, uint64_t, uint32_t, uint32_t);

void Scaleform_Render_MeshVertexOutput_SetVertices(uint64_t self, uint32_t fillIndex, uint32_t vertexOffset, uint64_t vertices, uint32_t vertexCount)
{
    if (!(fillIndex != 0)) {
        const uint32_t value131 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        if (!(static_cast<int32_t>(value131) > static_cast<int32_t>(1))) {
            const uint8_t value281 = *reinterpret_cast<const uint8_t*>(self + 0x38);
            if (!((value281 & 1) != 0)) {
                const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0x20);
                const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value341);
                const uint64_t value401 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value401 + 0x68);
                const uint64_t value661 = *reinterpret_cast<const uint64_t*>(self + 0x18);
                const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value661 + 0x30);
                memcpy_2(((static_cast<uint64_t>((value381 * vertexOffset)) + value621) + value701), vertices, (value381 * vertexCount), vertexOffset);
            } else {
                const uint64_t value841 = *reinterpret_cast<const uint64_t*>(self + 0x40);
                const uint64_t value881 = *reinterpret_cast<const uint64_t*>(self + 0x8);
                const uint64_t value921 = *reinterpret_cast<const uint64_t*>(self + 0x20);
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value881);
                const uint64_t value991 = *reinterpret_cast<const uint64_t*>(self + 0x50);
                const uint64_t value1081 = *reinterpret_cast<const uint64_t*>(self + 0x28);
                reinterpret_cast<MeshCache*>(value881)->SetLargeMeshVertices(value991, value921, vertexOffset, vertices, vertexCount, value1081, value841);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_MeshVertexOutput_SetVertices

// @f4 0x14243e0a0  Scaleform/render/Render_MeshCache.h:540
// Does nothing (an empty override or callback).
void Scaleform_Render_MeshCache_UnlockBuffers()
{
}

// @f4 0x14243e0b0  Scaleform/render/Render_MeshCache.h:384
void Scaleform_Render_MeshStagingBuffer_UnpinMesh(uint64_t self, uint64_t pmesh)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(pmesh + 0x40);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(pmesh + 0x40) = (value1 - 1);
    if ((value1 - 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(pmesh + 0x28);
    *reinterpret_cast<uint64_t*>(self + 0x10) = (*reinterpret_cast<const uint64_t*>(self + 0x10) - value3);
    return;
}

// @f4 0x14243e0d0  Scaleform/render/render_containers.h:1147
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

int64_t Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem(uint64_t self,uint64_t index,int64_t source,uint64_t size, int64_t allocSize)
{
  int64_t value1;

  value1 = ((Callback4R)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x70)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(self), (uint64_t)(allocSize * 8), (uint64_t)(0));
  if (value1 != 0) {
    if (index != 0) {
      memcpy((void *)(value1), (const void *)(source), (size_t)(index * 8));
    }
    if (index < size) {
      memcpy((void *)(value1 + (index + 1) * 8), (const void *)(source + index * 8), (size_t)((size - index) * 8));
    }
  }
  return value1;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem

// @f4 0x14243e1c0  Scaleform/render/render_containers.h:1167
namespace ns_Scaleform_Render_ArrayReserveLH_Mov_insertSpot_MeshCacheItem {
extern "C" void* memmove_2(void* d, const void* s, unsigned long long n);   // memmove, src: reasoned

// src: PC_PDB_2019 0x14243e1c0 Scaleform::Render::ArrayReserveLH_Mov<MeshCacheItem*,2>::insertSpot
class MemoryHeap {
public:
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v9(); virtual void v10(); virtual void Realloc();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // src: reasoned

struct MeshArr {
    unsigned long long Size;
    union {
        void* Data[2];
        struct { void** pData; unsigned long long Cap; };
    };
};

void** Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem(MeshArr* self, unsigned long long idx, void** old, unsigned long long oldSize, unsigned long long newCap);

void** Scaleform_Render_ArrayReserveLH_Mov_insertSpot_MeshCacheItem(MeshArr* self, unsigned long long index)
{
    unsigned long long n = self->Size;
    void** p;
    if (n < 2) {
        void** base = self->Data;
        if (index < n)
            memmove_2(base + index + 1, base + index, (n - index) * 8);
        p = (void**)self + (index + 1);
    } else if (n == 2) {
        void** r = Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem(self, index, self->Data, 2, 4);
        if (!r) return 0;
        p = r + index;
        self->pData = r;
        self->Cap = 4;
    } else if (n < self->Cap) {
        void** d = self->pData;
        if (index < n)
            memmove_2(d + index + 1, d + index, (n - index) * 8);
        p = self->pData + index;
    } else {
        unsigned long long newCap = (n + 4) & ~3ULL;
        void** r = Scaleform_Render_ArrayReserveLH_Mov_allocInsertCopy_MeshCacheItem(self, index, self->pData, n, newCap);
        if (!r) return 0;
        p = r + index;
        Scaleform_Memory_pGlobalHeap->Free(self->pData);
        self->pData = r;
        self->Cap = newCap;
    }
    ++self->Size;
    return p;
}
}   // namespace ns_Scaleform_Render_ArrayReserveLH_Mov_insertSpot_MeshCacheItem

// @f4 0x14243e2d0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_MeshCacheItem {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace Render {
class MeshCacheItem {
public:
    uint8_t unk00[0x30];
    uint32_t HashKey;
    class HashFunctor {
    public:
        __forceinline uint64_t operator()(MeshCacheItem* const& p) const {
            return p->HashKey;
        }
    };
};
}

typedef Render::MeshCacheItem* ValT;
typedef Render::MeshCacheItem::HashFunctor HashT;
typedef HashsetCachedEntry<ValT, HashT> EntryT;
typedef HashSetBase<ValT, HashT, HashT, AllocatorLH<ValT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14243e2d0
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_MeshCacheItem

// @f4 0x142b37f20  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
