// Functions of bnet/ProducerConsumerQueue/QueueInternal_ThreadSafe in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <stdexcept>

// @f4 0x1425f1af0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback {
extern "C" {
    void bnet_impl_Mutex_ctor(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback(void* self) {
    TargetObject* obj = (TargetObject*)self;
    bnet_impl_Mutex_ctor(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback

// @f4 0x1425f1b20
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job {
extern "C" {
    void bnet_impl_Mutex_ctor(void* self);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t field_0x28;
    uint64_t field_0x30;
    uint64_t field_0x38;
};

void* bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job(void* self) {
    TargetObject* obj = (TargetObject*)self;
    bnet_impl_Mutex_ctor(self);
    obj->field_0x28 = 0;
    obj->field_0x30 = 0;
    obj->field_0x38 = 0;
    return self;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job

// @f4 0x1425f4010
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback {
extern void bnet_impl_Mutex_lock(void* apMutex);
extern void bnet_impl_Mutex_unlock(void* apMutex);
extern void std_vector_Reserve_BaseCallback(void* apVector, size_t auiCount);

struct SharedPtr
{
    SharedPtr(SharedPtr&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector
{
    bool Inside(const SharedPtr* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            std_vector_Reserve_BaseCallback(this, auiCount);
        }
    }

    static void Construct(SharedPtr* apDst, SharedPtr&& arVal)
    {
        ::new (apDst) SharedPtr(std::move(arVal));
    }

    void PushBack(SharedPtr&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr* pFirst;
    SharedPtr* pLast;
    SharedPtr* pEnd;
};

struct Queue
{
    void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback(SharedPtr&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector kItems;
};

void Queue::bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback(SharedPtr&& arVal)
{
    bnet_impl_Mutex_lock(this);
    kItems.PushBack(std::move(arVal));
    bnet_impl_Mutex_unlock(this);
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_BaseCallback

// @f4 0x1425f40b0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job {
extern void bnet_impl_Mutex_lock(void* apMutex);
extern void bnet_impl_Mutex_unlock(void* apMutex);
extern void std_vector_Reserve_Job(void* apVector, size_t auiCount);

struct SharedPtr
{
    SharedPtr(SharedPtr&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector
{
    bool Inside(const SharedPtr* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            std_vector_Reserve_Job(this, auiCount);
        }
    }

    static void Construct(SharedPtr* apDst, SharedPtr&& arVal)
    {
        ::new (apDst) SharedPtr(std::move(arVal));
    }

    void PushBack(SharedPtr&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr* pFirst;
    SharedPtr* pLast;
    SharedPtr* pEnd;
};

struct Queue
{
    void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job(SharedPtr&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector kItems;
};

void Queue::bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job(SharedPtr&& arVal)
{
    bnet_impl_Mutex_lock(this);
    kItems.PushBack(std::move(arVal));
    bnet_impl_Mutex_unlock(this);
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_Job

// @f4 0x1425f4960
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

extern "C" bool bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_IsEmpty_BaseCallback(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    bnet_impl_Mutex_lock(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    bnet_impl_Mutex_unlock(self);
    return result;
}

// @f4 0x1425f49a0
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

extern "C" bool bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_IsEmpty_Job(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    bnet_impl_Mutex_lock(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    bnet_impl_Mutex_unlock(self);
    return result;
}

// @f4 0x1425f5cb0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_BaseCallback {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

void bnet_impl_Mutex_lock();
void bnet_impl_Mutex_unlock(Object*);

unsigned __int64 bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_BaseCallback(Object* apThis)
{
	bnet_impl_Mutex_lock();
	unsigned __int64 v0 = (__int64)(apThis->u30 - apThis->u28) >> 4;
	bnet_impl_Mutex_unlock(apThis);
	return v0;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_BaseCallback

// @f4 0x1425f5cf0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job {
struct bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Element {
    uint64_t first;
    uint64_t second;
};

struct bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Container {
    uint8_t base[0x28];
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Element* begin;
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Element* end;
};

void bnet_impl_Mutex_lock(bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Container* container);
void bnet_impl_Mutex_unlock(bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Container* container);

// Returns the element count while holding the container's lock.
int64_t bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job(bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job_Container* container)
{
    bnet_impl_Mutex_lock(container);
    int64_t count = container->end - container->begin;
    bnet_impl_Mutex_unlock(container);
    return count;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Size_Job

// @f4 0x1425f5f90
void bnet_impl_Mutex_unlock();

void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Unlock_BaseCallback(void)
{
    bnet_impl_Mutex_unlock();
    return;
}

// @f4 0x1425f5fa0
void bnet_impl_Mutex_unlock();

void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Unlock_Job(void)
{
    bnet_impl_Mutex_unlock();
    return;
}
