// Functions of bnet/Sequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include <algorithm>
#include "BSSpinLock.h"
#include <cstdint>
#include <utility>
#include <stdarg.h>
#include <cstdarg>
#include <memory>

// @f4 0x1425fbd80
extern void* bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];
extern void* bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_NonThreadSafe_ctor(void* apThis);

void** bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_NonThreadSafe_ctor(apThis);
	apThis[0] = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
	apThis[3] = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
	return apThis;
}

// @f4 0x1425fc720
namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump {
namespace bnet {
namespace ta { struct NonThreadSafe; struct ErrorPropagation; }

class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*);
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T* end() { return first != last ? first + count : local + count; }
};

namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}

template<class ThreadPolicy, class ErrorPolicy> class Sequence;
template<> class Sequence<ta::NonThreadSafe, ta::ErrorPropagation> : public _detail::Composite {
public:
    void Tick();
};
}

typedef bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation> SequenceType;
void bnet_detail_Composite_DoPump(bnet::_detail::Composite*); // Composite's own Tick (its vtable slot 2)
bool bnet_Job_Pump(bnet::Job*);

// src: reasoned 0x1425fc720, advances the first job in the sequence
void SequenceType::Tick()
{
    bnet_detail_Composite_DoPump(this);
    if (jobs.begin() != jobs.end()) {
        Job* job = jobs.begin()->ptr;
        bnet_Job_Pump(job);
        if (job->error.load())
            SetError(job->error.load());
    }
    CollectFinished();
}
}   // namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump

// @f4 0x1425fcc10
namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError {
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

void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace ns_bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError

// @f4 0x1426165c0
extern void* bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];
extern void* bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_ThreadSafe_ctor(void* apThis);

void** bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_ThreadSafe_ctor(apThis);
	apThis[0] = bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
	apThis[3] = bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
	return apThis;
}

// @f4 0x142616b50
namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_dtor {
// src: reasoned name 0x142616b50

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
}   // namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_dtor

// @f4 0x1426175e0
namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump {
void bnet_impl_WinSRWMutex_unlock(void* srwLock);

// Exclusive SRW lock held for a scope; released only when one was taken.
struct ScopedExclusiveLock
{
    ~ScopedExclusiveLock()
    {
        if (lock)
        {
            bnet_impl_WinSRWMutex_unlock(lock);
        }
    }

    void* lock;
};

struct SequenceTask
{
    void bnet_Job_Pump();

    const void* const* vtable;
    volatile __int64 error;

    __int64 GetError() { return _InterlockedOr64(&error, 0); }
};

struct SequenceEntry
{
    SequenceTask* task;
    void* unk08;
};

// Task list: heap block when one is allocated, inline storage otherwise.
struct SequenceTaskList
{
    SequenceEntry* Data() { return first == last ? local : first; }
    SequenceEntry* begin() { return first != last ? first : local; }
    SequenceEntry* end() { return first != last ? first + count : &local[count]; }
    SequenceEntry& front() { return *Data(); }

    SequenceEntry* first;
    SequenceEntry* last;
    SequenceEntry* capacityEnd;
    size_t count;
    SequenceEntry local[1];
};

// bnet::Sequence<bnet::ta::ThreadSafe, bnet::ta::ErrorPropagation>  // src: RTTI
class Sequence
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump();
    virtual void Unknown03();
    virtual void OnError(__int64 error);
    virtual void Unknown05();
    virtual void Finish();

    ScopedExclusiveLock bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock();
    void bnet_detail_Composite_DoPump();

    void* unk08;
    void* unk10;
    void* unk18;
    SequenceTaskList tasks;
};

void Sequence::bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump()
{
    {
        ScopedExclusiveLock lock = bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock();
        bnet_detail_Composite_DoPump();
    }
    SequenceTaskList& list = tasks;
    if (list.begin() != list.end())
    {
        SequenceTask* task = list.front().task;
        task->bnet_Job_Pump();
        if (task->GetError() != 0)
        {
            OnError(task->GetError());
        }
    }
    Finish();
}
}   // namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump

// @f4 0x142618230
namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_OnError {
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

void bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace ns_bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_OnError
