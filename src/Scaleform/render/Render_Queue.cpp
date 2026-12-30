// Functions of Scaleform/render/Render_Queue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <string.h>

// @f4 0x14232f770  Scaleform/render/Render_Queue.h:96
namespace ns_Scaleform_Render_RenderQueue_Iterator_ctor {
struct Iterator
{
    Iterator* Scaleform_Render_RenderQueue_Iterator_ctor(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Iterator* Iterator::Scaleform_Render_RenderQueue_Iterator_ctor(void* pq, uint32_t pos)
{
    this->pointer = pq;
    this->value = pos;
    return this;
}
}   // namespace ns_Scaleform_Render_RenderQueue_Iterator_ctor

// @f4 0x14232f780  Scaleform/render/Render_Primitive.h:793
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields10And0And8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    return fields;
}

// @f4 0x14232f790  Scaleform/render/Render_Queue.cpp:30
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[24] = 0;
    return fields;
}

// @f4 0x14232f7b0  Scaleform/render/Render_Queue.cpp:108
// src: PC_PDB_2019 0x14232f7b0
struct Processor
{
    volatile uint64_t f00;    // 0x00
    volatile uint64_t f08;    // 0x08
    volatile uint64_t f10;    // 0x10
    volatile uint32_t f18;    // 0x18
    volatile uint64_t f20;    // 0x20
    volatile uint64_t f28;    // 0x28
    volatile uint32_t f30;    // 0x30
    volatile uint64_t f38;    // 0x38
    volatile uint32_t f40;    // 0x40
    volatile uint64_t f48;    // 0x48
    uint8_t pad50[0xb8];      // 0x50..0x107
    volatile uint64_t f108;   // 0x108

    Processor(void* queue, void* hal);
};

Processor::Processor(void* queue, void* hal)
{
    f00 = (uint64_t)hal;
    f18 = 0;
    f08 = 0;
    f10 = 0;
    f28 = 0;
    f30 = 0;
    f20 = (uint64_t)queue;
    f38 = 0;
    f40 = 0;
    f48 = 0;
    f108 = 0;
}

// @f4 0x14232f7f0  Scaleform/render/Render_Queue.cpp:34
namespace ns_Scaleform_Render_RenderQueue_dtor {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* object);
};

struct RenderQueue
{
    uint8_t unknown000[8];
    void* pQueue;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_RenderQueue_dtor(RenderQueue* holder)
{
    void* object = holder->pQueue;
    if (object != NULL)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
        holder->pQueue = NULL;
    }
}
}   // namespace ns_Scaleform_Render_RenderQueue_dtor

// @f4 0x14232f820  Scaleform/render/Render_Queue.cpp:113
// Does nothing (an empty override or callback).
void Scaleform_Render_RenderQueueProcessor_dtor()
{
}

// @f4 0x14232f830  Scaleform/render/Render_Queue.h:100
// A 12-byte record: a pointer and a 32-bit value.
struct PointerAndValue
{
	void* m_pointer;       // 00
	unsigned int m_value;  // 08

	void Scaleform_Render_RenderQueue_Iterator_operator_assign(const PointerAndValue& a_other);
};

// Copies the pointer and the value from another record.
void PointerAndValue::Scaleform_Render_RenderQueue_Iterator_operator_assign(const PointerAndValue& a_other)
{
	m_pointer = a_other.m_pointer;
	m_value = a_other.m_value;
}

// @f4 0x14232f840  Scaleform/render/Render_Queue.h:111
// An object with a 32-bit value at +0x8.
struct Keyed
{
	void* unk00;  // 00
	int m_key;    // 08

	bool Scaleform_Render_RenderQueue_Iterator_operator_ne(const Keyed& a_other) const;
};

// True when the two objects carry different keys.
bool Keyed::Scaleform_Render_RenderQueue_Iterator_operator_ne(const Keyed& a_other) const
{
	return m_key != a_other.m_key;
}

// @f4 0x14232f850  Scaleform/render/Render_Queue.h:117
namespace ns_Scaleform_Render_RenderQueue_Iterator_operator_inc {
struct Container {
    uint32_t count;
};

struct Iterator {
    Container* container;
    uint32_t index;
};

void Scaleform_Render_RenderQueue_Iterator_operator_inc(Iterator* it)
{
    it->index++;
    if (it->index == it->container->count) {
        it->index = 0;
    }
}
}   // namespace ns_Scaleform_Render_RenderQueue_Iterator_operator_inc

// @f4 0x14232f870  Scaleform/render/Render_Queue.cpp:93
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct BufferList
{
    uint32_t count;
    uint8_t unknown004[4];
    Entry* entries;
    uint8_t unknown010[4];
    uint32_t index;
};

void Scaleform_Render_RenderQueue_AdvanceTail(BufferList* object)
{
    uint32_t index = object->index;
    Entry* entry = &object->entries[index];
    entry->unknown000 = 0;
    entry->unknown008 = 0;
    if (++object->index == object->count)
        object->index = 0;
}

// @f4 0x14232f8a0  Scaleform/render/Render_Primitive.h:802
namespace ns_Scaleform_Render_RQCacheInterface_AreCachesLocked {
struct RQCacheInterface
{
    bool Scaleform_Render_RQCacheInterface_AreCachesLocked() const;

    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Compares the field with zero.
bool RQCacheInterface::Scaleform_Render_RQCacheInterface_AreCachesLocked() const
{
    return value != 0;
}
}   // namespace ns_Scaleform_Render_RQCacheInterface_AreCachesLocked

// @f4 0x14232f8b0  Scaleform/render/Render_Queue.cpp:117
struct Inner {
    virtual void v0();
    virtual void v1();
    virtual int GetValue();
};

struct Owner {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual Inner* GetInner();
};

struct Source {
    char pad0[0x14];
    uint32_t value;
};

struct Self {
    Owner* owner;     // 0x00
    char pad08[0x20 - 0x8];
    Source* source;   // 0x20
    uint32_t count;             // 0x28
    char pad2c[0x38 - 0x2c];
    Source* cached;   // 0x38
    uint32_t cachedValue;       // 0x40
};

void Scaleform_Render_MeshCache_SetRQCacheInterface(Inner* inner, void* target);

void Scaleform_Render_RenderQueueProcessor_BeginFrame(Self* self)
{
    Inner* inner = self->owner->GetInner();
    self->count = inner->GetValue();
    Scaleform_Render_MeshCache_SetRQCacheInterface(inner, &self->pad08);
    Source* s = self->source;
    uint32_t v = s->value;
    self->cached = s;
    self->cachedValue = v;
}

// @f4 0x14232f950  Scaleform/render/Render_Queue.cpp:126
namespace ns_Scaleform_Render_RenderQueueProcessor_Flush {
struct RenderQueueProcessor;

struct RenderQueueProcessor
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0xb8];
	unsigned __int64 u108;
    void Flush();
};

void Scaleform_Render_RenderQueueProcessor_ProcessQueue(RenderQueueProcessor*, unsigned int);

void RenderQueueProcessor::Flush()
{
	Scaleform_Render_RenderQueueProcessor_ProcessQueue(this, 2);
	u48 = 0;
	u108 = 0;
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_Flush

// @f4 0x14232f9c0  Scaleform/render/Render_Queue.cpp:39
namespace ns_Scaleform_Render_RenderQueue_Initialize {
extern void* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

struct RenderQueueItem {
    uint64_t unk00;
    uint64_t unk08;
};

class RenderQueue {
public:
    uint32_t QueueSize;
    uint32_t pad04;
    RenderQueueItem* pQueue;
    uint32_t QueueHead;
    uint32_t QueueTail;
    bool HeadReserved;

    bool Initialize(uint64_t itemCount);
};

}
}

// src: PC_PDB_2019 0x14232f9c0
bool Scaleform::Render::RenderQueue::Initialize(uint64_t itemCount)
{
    if (itemCount < 2)
        return false;

    void* allocator = Scaleform_Memory_pGlobalHeap;
    uint64_t bytes = itemCount << 4;
    void** vtable = *(void***)allocator;
    void* queue = ((void* (*)(void*, void*, uint64_t, uint32_t))vtable[0x70 / 8])(allocator, this, bytes, 0);

    QueueSize = static_cast<uint32_t>(itemCount);
    pQueue = static_cast<RenderQueueItem*>(queue);

    if (!queue)
        return false;

    uint32_t index = 0;
    while (index < QueueSize) {
        RenderQueueItem* item = pQueue + index;
        ++index;
        item->unk00 = 0;
        item->unk08 = 0;
    }

    return true;
}
}   // namespace ns_Scaleform_Render_RenderQueue_Initialize

// @f4 0x14232fa60  Scaleform/render/Render_Queue.cpp:170
namespace ns_Scaleform_Render_RenderQueueProcessor_ProcessQueue {
// src: PC_PDB_2019 0x14232fa60 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, enums, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        class HAL;
        class CacheBase;
        class RenderQueueProcessor;

        // src: PDB 1.10.155 (enum)
        struct MeshCache
        {
            enum QueueMode
            {
                QM_WaitForFences = 0,
                QM_ExtendLocks = 1
            };
        };

        // src: PDB 1.10.155 (members, AreCachesLocked, UnlockCaches)
        class RQCacheInterface
        {
        public:
            bool AreCachesLocked() const { return LockFlags != 0; }
            void UnlockCaches();

            CacheBase* pCaches[2];
            unsigned int LockFlags;
        };

        // src: PDB 1.10.155 (members, enum, Prepare, virtual slots)
        class RenderQueueItem
        {
        public:
            enum QIPrepareResult
            {
                QIP_Done = 0,
                QIP_NeedCache = 1
            };

            class Interface
            {
            public:
                virtual ~Interface();
                virtual QIPrepareResult Prepare(RenderQueueItem& item, RenderQueueProcessor& processor, bool wait);
                virtual void EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& processor);
            };

            QIPrepareResult Prepare(RenderQueueProcessor& processor, bool wait)
            {
                return pImpl->Prepare(*this, processor, wait);
            }

            Interface* pImpl;
            void* Data;
        };

        // src: PDB 1.10.155 (members, Iterator, GetHead)
        class RenderQueue
        {
        public:
            class Iterator
            {
            public:
                Iterator(RenderQueue* queue, unsigned int position) : pQueue(queue), QueuePos(position) {}

                bool operator!=(const Iterator& other) const { return QueuePos != other.QueuePos; }

                void operator++()
                {
                    QueuePos++;
                    if (QueuePos == pQueue->QueueSize)
                    {
                        QueuePos = 0;
                    }
                }

                RenderQueueItem* GetItem() const { return pQueue->pQueue + QueuePos; }

                RenderQueue* pQueue;
                unsigned int QueuePos;
            };

            Iterator GetHead() { return Iterator(this, QueueHead); }

            unsigned int QueueSize;
            RenderQueueItem* pQueue;
            unsigned int QueueHead;
            unsigned int QueueTail;
            bool HeadReserved;
        };

        // src: PDB 1.10.155 (members, enums, ProcessQueue, drawProcessedPrimitives)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessMode
            {
                QPM_Any = 0,
                QPM_One = 1,
                QPM_All = 2
            };

            enum QueueProcessFilter
            {
                QPF_All = 0,
                QPF_CacheableOnly = 1
            };

            void ProcessQueue(QueueProcessMode mode);

        private:
            void drawProcessedPrimitives();

        public:
            HAL* pHAL;
            RQCacheInterface Caches;
            RenderQueue& Queue;
            MeshCache::QueueMode QueueMode;
            QueueProcessFilter QueuePrepareFilter;
            QueueProcessFilter QueueEmitFilter;
            RenderQueue::Iterator CurrentItem;
            unsigned char PrepareItemBufferBytes[192];
            unsigned char EmitItemBufferBytes[64];
        };

        void RenderQueueProcessor::ProcessQueue(QueueProcessMode mode)
        {
            bool wait = false;

            // with fences the items wait for the cache; with extended locks any held lock is let go first
            if (mode != QPM_Any)
            {
                if (QueueMode == MeshCache::QM_WaitForFences)
                {
                    wait = true;
                }
                else if (Caches.AreCachesLocked())
                {
                    Caches.UnlockCaches();
                }
            }

            while (CurrentItem != Queue.GetHead())
            {
                RenderQueueItem* item = CurrentItem.GetItem();
                RenderQueueItem::QIPrepareResult prepared;

                // draw what is ready until the item reports it is done
                while ((prepared = item->Prepare(*this, wait)) != RenderQueueItem::QIP_Done)
                {
                    if (prepared == RenderQueueItem::QIP_NeedCache)
                    {
                        wait = true;
                    }
                    drawProcessedPrimitives();
                }

                if (mode == QPM_One)
                {
                    wait = false;
                }
                ++CurrentItem;
            }

            if (QueueMode != MeshCache::QM_ExtendLocks || !Caches.AreCachesLocked())
            {
                drawProcessedPrimitives();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_ProcessQueue

// @f4 0x14232fb80  Scaleform/render/Render_Queue.cpp:72
struct Scaleform_Render_RenderQueue_ReserveHead_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" void* Scaleform_Render_RenderQueue_ReserveHead(Scaleform_Render_RenderQueue_ReserveHead_Struct* self)
{
    uint32_t r9d = self->unk10;
    uint32_t edx = self->unk14;
    if (r9d <= edx) {
        if (edx - r9d == 1) {
            return nullptr;
        }
    } else {
        if (self->unk00 + edx == r9d + 1) {
            return nullptr;
        }
    }
    self->unk18 = 1;
    return reinterpret_cast<uint8_t*>(self->unk08) + (static_cast<uint64_t>(r9d) << 4);
}

// @f4 0x14232fbc0  Scaleform/render/Render_Queue.cpp:61
namespace ns_Scaleform_Render_RenderQueue_Shutdown {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* object);
};

struct RenderQueue
{
    uint8_t unknown000[8];
    void* unknown008;
    void Shutdown();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void RenderQueue::Shutdown()
{
    void* object = unknown008;
    if (object != NULL)
    {
        Scaleform_Memory_pGlobalHeap->Free(object);
        unknown008 = NULL;
    }
}
}   // namespace ns_Scaleform_Render_RenderQueue_Shutdown

// @f4 0x14232fbf0  Scaleform/render/Render_Primitive.h:804
struct Cls {
    void* ptr00;
    void* ptr08;
    uint32_t flags10;
    uint32_t unk14;
};

extern "C" void Scaleform_Render_RQCacheInterface_UnlockCaches(Cls* self)
{
    uint32_t bit = 1;
    Cls* p = self;
    uint32_t* flags = &self->flags10;
    uint64_t count = 2;
    do {
        if ((*flags & bit) != 0) {
            void* obj = p->ptr00;
            if (obj != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(obj);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
            }
        }
        bit = (bit << 1) | (bit >> 31);
        p = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(p) + 8);
        --count;
    } while (count != 0);
}

// @f4 0x14232fc50  Scaleform/render/Render_Queue.cpp:134
namespace ns_Scaleform_Render_RenderQueueProcessor_drawProcessedPrimitives {
namespace Scaleform {
namespace Render {

class HAL;
class RenderQueueItem;
class RenderQueueProcessor;

// src: PC_PDB_2019, cache base type
class CacheBase
{
public:
    virtual ~CacheBase();
    virtual void UnlockBuffers(); // src: PC_PDB_2019, mesh and glyph cache overrides
};

// src: PC_PDB_2019, UnlockCaches
class RQCacheInterface
{
public:
    enum { CacheCount = 2 }; // src: Reasoned name for the number of registered caches.
    CacheBase* pCaches[CacheCount]; // src: Reasoned name for the registered caches.
    unsigned LockFlags; // src: Reasoned name for the per-cache lock mask.

    // src: Reasoned name for releasing the caches selected by the lock mask.
    void UnlockLockedCaches()
    {
        CacheBase** cache = pCaches;
        for (size_t cacheIndex = 0; cacheIndex < CacheCount; ++cacheIndex, ++cache) {
            if ((LockFlags & (1u << cacheIndex)) != 0 && *cache)
                (*cache)->UnlockBuffers();
        }
    }
};

// src: PC_PDB_2019, ReserveHead and primitive bundle overrides
class RenderQueueItem
{
public:
    enum QIPrepareResult : int;

    class Interface
    {
    public:
        virtual ~Interface();
        virtual QIPrepareResult Prepare(RenderQueueItem& item,
                                        RenderQueueProcessor& processor, bool waitForCache);
        virtual void EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& processor);
    };

    Interface* pInterface; // src: Reasoned name for the item's operations.
    void* pData; // src: Reasoned name for the item's payload.
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class RenderQueue
{
public:
    class Iterator
    {
    public:
        RenderQueue* pQueue; // src: Reasoned name for the iterated queue.
        unsigned Index; // src: Reasoned name for the cursor's position.
    };

    // src: Reasoned names for a ring buffer's capacity, storage and cursors.
    unsigned QueueSize;
    RenderQueueItem* pQueue;
    unsigned Head;
    unsigned Tail;
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class MeshCache
{
public:
    enum QueueMode : int;
};

class RQPrepareBuffer
{
public:
    void* pItem; // src: Reasoned name for the item being prepared.
};

class RQEmitBuffer
{
public:
    void* pItem; // src: Reasoned name for the item being emitted.
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class RenderQueueProcessor
{
    enum QueueProcessFilter : int;

    HAL* pHAL;
    RQCacheInterface Caches;
    RenderQueue& Queue;
    MeshCache::QueueMode QueueMode;
    QueueProcessFilter QueuePrepareFilter;
    QueueProcessFilter QueueEmitFilter;
    RenderQueue::Iterator CurrentItem;
    union
    {
        RQPrepareBuffer PrepareItemBuffer;
        std::aligned_storage<192, 8>::type PrepareItemBufferBytes;
    };
    union
    {
        RQEmitBuffer EmitItemBuffer;
        std::aligned_storage<64, 8>::type EmitItemBufferBytes;
    };

    void drawProcessedPrimitives();
};

// src: PC_PDB_2019 0x14232fc50
void RenderQueueProcessor::drawProcessedPrimitives()
{
    RenderQueue& queue = Queue;
    if (Caches.LockFlags != 0)
        Caches.UnlockLockedCaches();

    while (queue.Tail != CurrentItem.Index) {
        RenderQueueItem& item = queue.pQueue[queue.Tail];
        item.pInterface->EmitToHAL(item, *this);
        RenderQueueItem& released = queue.pQueue[queue.Tail];
        released.pInterface = nullptr;
        released.pData = nullptr;
        ++queue.Tail;
        if (queue.Tail == queue.QueueSize)
            queue.Tail = 0;
    }

    if (CurrentItem.Index != queue.Head) {
        RenderQueueItem& item = queue.pQueue[queue.Tail];
        item.pInterface->EmitToHAL(item, *this);
    }

    PrepareItemBuffer.pItem = nullptr;
    EmitItemBuffer.pItem = nullptr;
}

}
}
}   // namespace ns_Scaleform_Render_RenderQueueProcessor_drawProcessedPrimitives

// @f4 0x142b24960  Scaleform/kernel/sf_array.h:61
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_Queue()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
