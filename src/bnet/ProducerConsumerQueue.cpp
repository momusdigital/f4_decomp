// Functions of bnet/ProducerConsumerQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <algorithm>
#include <xutility>
#include <utility>
#include <memory>
#include <type_traits>
#include <stdexcept>
#include <assert.h>
#include "BSSpinLock.h"

// @f4 0x1425af8b0
namespace ns_bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[8]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; } };
class bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe(); };
bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe::~bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor_Job_ThreadSafe

// @f4 0x1425f0ce0
namespace ns_bnet_ProducerConsumerQueue_ctor_BaseCallback {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback(void* apSlot);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* bnet_ProducerConsumerQueue_vftable_BaseCallback[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor_BaseCallback {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = bnet_ProducerConsumerQueue_vftable_BaseCallback;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback);
}

}
}   // namespace ns_bnet_ProducerConsumerQueue_ctor_BaseCallback

// @f4 0x1425f0d40
namespace ns_bnet_ProducerConsumerQueue_ctor_Job_ThreadSafe {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job(void* apSlot);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* bnet_ProducerConsumerQueue_vftable_Job[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor_Job {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = bnet_ProducerConsumerQueue_vftable_Job;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job);
}

}
}   // namespace ns_bnet_ProducerConsumerQueue_ctor_Job_ThreadSafe

// @f4 0x1425f1fd0
namespace ns_bnet_ProducerConsumerQueue_dtor_BaseCallback {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[8]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable; } };
class bnet_ProducerConsumerQueue_dtor_BaseCallback : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor_BaseCallback(); };
bnet_ProducerConsumerQueue_dtor_BaseCallback::~bnet_ProducerConsumerQueue_dtor_BaseCallback() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor_BaseCallback

// @f4 0x1425f3f30
namespace ns_bnet_ProducerConsumerQueue_Enqueue_BaseCallback {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);
extern "C" void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback(void* self, void* arg);

extern "C" void bnet_ProducerConsumerQueue_Enqueue_BaseCallback(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    bnet_impl_Mutex_lock(p + 0x10);
    bnet_impl_Mutex_lock(p + 0x50);
    int64_t index = *reinterpret_cast<int32_t*>(p + 8);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback(p + 0x10 + (index << 6), arg);
    bnet_impl_Mutex_unlock(p + 0x50);
    bnet_impl_Mutex_unlock(p + 0x10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue_BaseCallback

// @f4 0x1425f3fa0
namespace ns_bnet_ProducerConsumerQueue_Enqueue_Job_ThreadSafe {
// src: reasoned (a 64-byte lockable slot)
struct Slot
{
    uint8_t data[0x40];
};

void bnet_impl_Mutex_lock(Slot* slot);                // lock
void bnet_impl_Mutex_unlock(Slot* slot);                // unlock
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job(Slot* slot, void* job);     // pushes the job

// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, ThreadSafe>)
struct LocalProducerConsumerQueue
{
    void bnet_ProducerConsumerQueue_Enqueue_Job_ThreadSafe(void* job);

    void*          vtable;
    int32_t        current;  // 0x08
    uint32_t       unk0C;
    Slot slots[2]; // 0x10
};

// Virtual slot 3: pushes the job into the current slot with both slots locked.
void LocalProducerConsumerQueue::bnet_ProducerConsumerQueue_Enqueue_Job_ThreadSafe(void* job)
{
    bnet_impl_Mutex_lock(&slots[0]);
    bnet_impl_Mutex_lock(&slots[1]);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job(&slots[current], job);
    bnet_impl_Mutex_unlock(&slots[1]);
    bnet_impl_Mutex_unlock(&slots[0]);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue_Job_ThreadSafe

// @f4 0x1425f4150
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_BaseCallback {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal_BaseCallback(Object* apArg1, void* apArg2, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_BaseCallback

// @f4 0x1425f41c0
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_Job_ThreadSafe {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal_Job_ThreadSafe(Object* apArg1, void* apArg2, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_Job_ThreadSafe

// @f4 0x1425f4390
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe

// @f4 0x1425f43b0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_2(bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_2

// @f4 0x1425f43d0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe

// @f4 0x1425f43f0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe_2(bnet_ProducerConsumerQueue_GetConsumerQueue_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_ThreadSafe_2

// @f4 0x1425f4410
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe

// @f4 0x1425f4430
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_2(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_2

// @f4 0x1425f4450
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_BaseCallback_ThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe

// @f4 0x1425f4470
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe_2 {
struct BufferSlot
{
    uint8_t bytes[64];
};

struct DoubleBuffer
{
    uint64_t sequence;
    int32_t activeSlot;
    int32_t reserved;
    BufferSlot slots[2];

    BufferSlot* bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe_2();
};

BufferSlot* DoubleBuffer::bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe_2()
{
    const ptrdiff_t inactiveSlot = static_cast<ptrdiff_t>(activeSlot) ^ 1;
    return &slots[inactiveSlot];
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_ThreadSafe_2

// @f4 0x1425f45b0
namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback {
struct bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback(bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback

// @f4 0x1425f45c0
namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_Job_ThreadSafe {
struct bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetProducerQueue_Job_ThreadSafe(bnet_ProducerConsumerQueue_GetProducerQueue_BaseCallback_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_Job_ThreadSafe

// @f4 0x1425f4860
namespace ns_bnet_ProducerConsumerQueue_IsEmpty_BaseCallback {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct bnet_ProducerConsumerQueue_IsEmpty_BaseCallback_Struct
{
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

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty_BaseCallback(bnet_ProducerConsumerQueue_IsEmpty_BaseCallback_Struct* self)
{
    bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bnet_ProducerConsumerQueue_IsEmpty_BaseCallback

// @f4 0x1425f48e0
namespace ns_bnet_ProducerConsumerQueue_IsEmpty_Job_ThreadSafe {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct bnet_ProducerConsumerQueue_IsEmpty_BaseCallback_Struct
{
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

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty_Job_ThreadSafe(bnet_ProducerConsumerQueue_IsEmpty_BaseCallback_Struct* self)
{
    bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bnet_ProducerConsumerQueue_IsEmpty_Job_ThreadSafe

// @f4 0x1425f5bd0
namespace ns_bnet_ProducerConsumerQueue_Size_BaseCallback {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void bnet_impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void bnet_impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    bnet_impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    bnet_impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 Size();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::Size()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size_BaseCallback

// @f4 0x1425f5c40
namespace ns_bnet_ProducerConsumerQueue_Size_Job_ThreadSafe {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void bnet_impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void bnet_impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    bnet_impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    bnet_impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 Size();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::Size()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size_Job_ThreadSafe

// @f4 0x1425f5db0
namespace ns_bnet_ProducerConsumerQueue_Swap_BaseCallback {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap_BaseCallback(Object* apThis)
{
	bnet_impl_Mutex_lock(&apThis->k10);
	bnet_impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	bnet_impl_Mutex_unlock(&apThis->k50);
	bnet_impl_Mutex_unlock(&apThis->k10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap_BaseCallback

// @f4 0x1425f5e10
namespace ns_bnet_ProducerConsumerQueue_Swap_Job_ThreadSafe {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap_Job_ThreadSafe(Object* apThis)
{
	bnet_impl_Mutex_lock(&apThis->k10);
	bnet_impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	bnet_impl_Mutex_unlock(&apThis->k50);
	bnet_impl_Mutex_unlock(&apThis->k10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap_Job_ThreadSafe

// @f4 0x1425f5e70
namespace ns_bnet_ProducerConsumerQueue_SwapInternal_BaseCallback {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal_BaseCallback(Object* apArg1, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_SwapInternal_BaseCallback

// @f4 0x1425f5ed0
namespace ns_bnet_ProducerConsumerQueue_SwapInternal_Job_ThreadSafe {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal_Job_ThreadSafe(Object* apArg1, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_SwapInternal_Job_ThreadSafe

// @f4 0x1425fbd20
namespace ns_bnet_ProducerConsumerQueue_ctor_NonThreadSafe {
extern uint8_t bnet_ProducerConsumerQueue_QueueInternal_dtor_address;
extern uint8_t bnet_ProducerConsumerQueue_QueueInternal_ctor_address;

void eh_vector_constructor_iterator(void* lanes, uint64_t itemSize, int count, const void* ctor, const void* dtor);


struct Lane
{
    void* m0;
    void* m8;
    void* m10;
};


struct QueueBase
{
    QueueBase() {}
    virtual ~QueueBase();
};


// src: RTTI (bnet::ProducerConsumerQueue<UniquePtr<Job>, NonThreadSafe>)
struct Queue :QueueBase
{
    Queue();
    virtual ~Queue();

    int m_count;
    Lane m_lanes[2];
};

Queue::Queue()
    : m_count(0)
{
    eh_vector_constructor_iterator(m_lanes, sizeof(Lane), 2, &bnet_ProducerConsumerQueue_QueueInternal_ctor_address, &bnet_ProducerConsumerQueue_QueueInternal_dtor_address);
}
}

// @f4 0x1425fbf80
namespace ns_bnet_ProducerConsumerQueue_dtor_NonThreadSafe {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[3]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; } };
class bnet_ProducerConsumerQueue_dtor_NonThreadSafe : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor_NonThreadSafe(); };
bnet_ProducerConsumerQueue_dtor_NonThreadSafe::~bnet_ProducerConsumerQueue_dtor_NonThreadSafe() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_dtor);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor_NonThreadSafe

// @f4 0x1425fc900
namespace ns_bnet_ProducerConsumerQueue_Enqueue_NonThreadSafe {
struct Slot {
    char bytes[0x18];
};

struct Queue {
    void* vtable;
    int current;
    int unusedC;
    Slot slots[1];
};

void bnet_ProducerConsumerQueue_QueueInternal_Enqueue(Slot* slot, void* argument);

// Hands the queue's current slot (0x18-byte slots from +0x10, index at +0x8) and the argument to bnet_ProducerConsumerQueue_QueueInternal_Enqueue.
void bnet_ProducerConsumerQueue_Enqueue_NonThreadSafe(Queue* queue, void* argument)
{
    bnet_ProducerConsumerQueue_QueueInternal_Enqueue(&queue->slots[queue->current], argument);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue_NonThreadSafe

// @f4 0x1425fc9b0
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_NonThreadSafe {
struct EmptyTag {};

extern void bnet_ProducerConsumerQueue_QueueInternal_Enqueue(uint64_t, uint64_t);

void bnet_ProducerConsumerQueue_EnqueueInternal_NonThreadSafe(int64_t argument1, uint64_t job, EmptyTag tag)
{
  int64_t index = (int64_t)*(int *)(argument1 + 8);
  char *element = (char *)argument1 + index * 0x18;
  bnet_ProducerConsumerQueue_QueueInternal_Enqueue((uint64_t)(element + 0x10), job);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_NonThreadSafe

// @f4 0x1425fc9e0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe

// @f4 0x1425fca00
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_2(bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_2

// @f4 0x1425fca20
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe(bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe

// @f4 0x1425fca40
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe_2(bnet_ProducerConsumerQueue_GetConsumerQueue_Job_NonThreadSafe_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Job_NonThreadSafe_2

// @f4 0x1425fca80
struct bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_Entry
{
    uint8_t data[0x18];
};

// Reasoned: the current entry (index at 0x08, 24-byte entries from 0x10).
struct bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_List
{
    bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_Entry* bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe();

    uint64_t            unk00;
    int32_t             current; // 0x08
    uint32_t            unk0C;
    bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_Entry entries[1]; // 0x10
};

bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_Entry* bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe_List::bnet_ProducerConsumerQueue_GetProducerQueue_NonThreadSafe()
{
    return &entries[current];
}

// @f4 0x1425fcb90
// Answers whether both of the queue's lists are empty (+0x10 equals +0x18 and +0x28 equals +0x30).
bool bnet_ProducerConsumerQueue_IsEmpty_NonThreadSafe(const char* queue)
{
    const void* const* fields = reinterpret_cast<const void* const*>(queue);
    if (fields[2] == fields[3] && fields[5] == fields[6]) {
        return true;
    }
    return false;
}

// @f4 0x1425fcef0
namespace ns_bnet_ProducerConsumerQueue_Size_NonThreadSafe {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

unsigned __int64 bnet_ProducerConsumerQueue_Size_NonThreadSafe(Object* apThis)
{

	return ((__int64)(apThis->u30 - apThis->u28) >> 4) + ((__int64)(apThis->u18 - apThis->u10) >> 4);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size_NonThreadSafe

// @f4 0x1425fcf40
namespace ns_bnet_ProducerConsumerQueue_Swap_NonThreadSafe {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_Swap_NonThreadSafe(void* self) {
    VTable* vtable = *(VTable**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap_NonThreadSafe

// @f4 0x1425fcf60
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_SwapInternal_NonThreadSafe(void* self) {
    VTable* vtable = *(VTable**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
