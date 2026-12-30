// Functions of bnet/JobProcessorCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>

// @f4 0x1425afbb0
// src: reasoned name 0x1425afbb0

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job {
    uint8_t pad[0x40];
    ~_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job m_buffers[2];
};

class _bnet_detail_Composite_dtor {
public:
    uint8_t pad[0xe8];
    ~_bnet_detail_Composite_dtor();
};

// the worker with nothing of its own to destroy
class JobWorker : public _bnet_detail_Composite_dtor {
public:
    ~JobWorker() {}
};

class JobQueueHolder : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder();
};

JobQueueHolder::~JobQueueHolder()
{
}

// @f4 0x1425f9a90
extern void* bnet_JobProcessorCollection_vftable_Job[];
extern void* bnet_JobProcessorCollection_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_ThreadSafe_ctor(void* apThis);

void** bnet_JobProcessorCollection_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_ThreadSafe_ctor(apThis);
	apThis[0] = bnet_JobProcessorCollection_vftable_Job;
	apThis[3] = bnet_JobProcessorCollection_vftable_IJobCollection;
	return apThis;
}

// @f4 0x1425fac00
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}

// @f4 0x1425fae10
// The part of an object's virtual table this routine reaches.  src: reasoned name
struct Vtbl
{
    char pad000[0x28];
    size_t (*m_pfn28)(void* aSelf);  // 0x28
    char pad030[0x08];
    void* (*m_pfn38)(void* aSelf);   // 0x38
};

// The object being measured.  src: reasoned name
struct Self
{
    Vtbl* m_pVtbl;  // 0x00
    char pad008[0x30];
    size_t m_p38;   // 0x38
};

// Reports whether the measured size is non-zero.
// src: reasoned name
bool bnet_JobProcessorCollection_HasOpenJobs(Self* self)
{
    void* obj = self->m_pVtbl->m_pfn38(self);
    size_t offset = self->m_p38;
    size_t value = ((Vtbl*)*(void**)obj)->m_pfn28(obj);
    return (value + offset) != 0;
}
