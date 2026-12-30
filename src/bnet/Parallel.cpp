// Functions of bnet/Parallel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>
#include <stdarg.h>
#include <string.h>
#include <atomic>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>
#include <vector>

// @f4 0x1425af850
namespace ns_bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_dtor {
// src: reasoned name 0x1425af850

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
}   // namespace ns_bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_dtor

// @f4 0x1425f9610
extern void* bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_vftable_Job[];
extern void* bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_ThreadSafe_ctor(void* apThis);

void** bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_ThreadSafe_ctor(apThis);
	apThis[0] = bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_vftable_Job;
	apThis[3] = bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_vftable_IJobCollection;
	return apThis;
}

// @f4 0x1425fac70
namespace ns_bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_DoPump {
struct Guard; class Record;
struct Entry { void* job; unsigned __int64 state; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(Record*,Guard*);
extern void bnet_detail_Composite_DoPump(Record*);
extern void bnet_impl_WinSRWMutex_unlock(void*);
extern Entry* bnet_detail_Composite_End(Record*);
extern void bnet_Job_Pump(void*);
struct Guard { void* lock; Guard(Record* r){bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(r,this);} ~Guard(){if(lock) bnet_impl_WinSRWMutex_unlock(lock);} };
class Record { public:
 virtual void method0(); virtual void method1(); virtual void method2(); virtual void method3(); virtual void method4(); virtual void method5(); virtual void Finish();
 unsigned __int64 field08,field10,field18; Entry* first; Entry* allocation; unsigned __int64 field30,field38; Entry local[1];
};
void bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_DoPump(Record* object) {
 { Guard guard(object); bnet_detail_Composite_DoPump(object); }
 Entry* item=object->first==object->allocation ? object->local : object->first;
 for(;item!=bnet_detail_Composite_End(object);++item) bnet_Job_Pump(item->job);
 object->Finish();
}
}   // namespace ns_bnet_Parallel_bnet_ta_ThreadSafe_bnet_ta_NoErrorPropagation_DoPump

// @f4 0x14261fa60
namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump {
namespace bnet {

struct Job {
    uint64_t f00;
    std::atomic<int64_t> error;
};

struct JobEntry {
    Job* pJob;
    uint64_t f08;
};

namespace ta {
struct NonThreadSafe {};
struct ErrorPropagation {};
}

template <class ThreadPolicy, class ErrorPolicy>
class Parallel;

} // namespace bnet

extern void bnet_detail_Composite_DoPump(void* apSelf);
extern bnet::JobEntry* bnet_detail_Composite_End(void* apSelf);
extern void bnet_Job_Pump(bnet::Job* apJob);

namespace bnet {

template <class ThreadPolicy, class ErrorPolicy>
class Parallel {
public:
    virtual ~Parallel();
    virtual void v1();
    virtual void Execute();
    virtual void v3();
    virtual void PropagateError(int64_t aError);
    virtual void v5();
    virtual void Finish();

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    JobEntry* pBegin;
    JobEntry* pEnd;
    uint64_t f30;
    uint64_t f38;
    JobEntry Sentinel;

    JobEntry* Begin() {
        return (pBegin != pEnd) ? pBegin : &Sentinel;
    }
};

// src: RTTI (bnet::Parallel<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>, virtual slot 2)
template <>
void Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute() {
    bnet_detail_Composite_DoPump(this);
    for (JobEntry* it = Begin(); it != bnet_detail_Composite_End(this); ++it) {
        bnet_Job_Pump(it->pJob);
        Job* pJob = it->pJob;
        if (pJob->error.load() != 0) {
            PropagateError(pJob->error.load());
        }
    }
    Finish();
}

} // namespace bnet
}   // namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump

// @f4 0x142620320
namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError

// @f4 0x14269e400
extern "C" void bnet_Composite_bnet_ta_NonThreadSafe_ctor(void* self);

// The primary and secondary virtual tables of the parallel job collection.  src: RTTI (class key)
extern "C" uint8_t bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];
extern "C" uint8_t bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];

// The parallel job collection: its own state first, the second base's vtable at 0x18.  src: RTTI (class key)
struct ParallelJobCollection {
    void* vtable;         // 0x00
    char pad08[0x10];
    void* secondaryVtable;  // 0x18
};

// Initializes the base class and installs both virtual tables.  src: reasoned name
ParallelJobCollection* ParallelJobCollection_Init(ParallelJobCollection* self)
{
    bnet_Composite_bnet_ta_NonThreadSafe_ctor(self);
    self->vtable = bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
    self->secondaryVtable = bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
    return self;
}

// @f4 0x14269e600
namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor {
namespace bnet {

class Job {
};

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};

} // namespace bnet

struct Base {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    ~Base();
};

extern void bnet_detail_Composite_dtor(Base* self);
inline Base::~Base()
{
    bnet_detail_Composite_dtor(this);
}

struct QueueElem_bnet_ProducerConsumerQueue_QueueInternal_dtor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ~QueueElem_bnet_ProducerConsumerQueue_QueueInternal_dtor();
};

class Queue : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
public:
    uint64_t unk08;
    QueueElem_bnet_ProducerConsumerQueue_QueueInternal_dtor elems[2];
};

// Destroys the job queue member and delegates to base class destructor bnet_detail_Composite_dtor.
class bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor : public Base {
public:
    Queue queue;
    ~bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor();
};

bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor::~bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor()
{
}
}   // namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_dtor
