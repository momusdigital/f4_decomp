// Functions of bnet/BaseCallbackJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <atomic>
#include <new>

// @f4 0x142661620
namespace ns_bnet_BaseCallbackJob_ctor {
// bnet::BaseCallbackJob<Sequence<ThreadSafe, ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ThreadSafe>
// constructor.  src: RTTI (vtable names ??_7?$BaseCallbackJob@...@6BJob@1@@ / 6BIJobCollection@1@@)
namespace bnet {

namespace ta {
struct ThreadSafe;
struct ErrorPropagation;

template <class T>
class Atomic
{
public:
    Atomic(T v) { _InterlockedExchange(&value, v); }
    long value;
};
}

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

class Job
{
public:
    virtual ~Job();
    virtual void Run();
    void* jobData[2];
};

class IJobCollection
{
public:
    virtual void Add();
};

// Composite<ThreadSafe> (out-of-line ctor 0x1425f92f0)
class bnet_Composite_bnet_ta_ThreadSafe_ctor_ : public Job, public IJobCollection
{
public:
    bnet_Composite_bnet_ta_ThreadSafe_ctor_();
    ~bnet_Composite_bnet_ta_ThreadSafe_ctor_();
    char compositeData[0x178 - 0x20];
};

template <class P, class E>
class Sequence : public bnet_Composite_bnet_ta_ThreadSafe_ctor_
{
public:
    Sequence() {}
};

// type-erased callable stored in place; copies itself into a destination buffer
class CallbackImpl
{
public:
    virtual ~CallbackImpl();
    virtual void Invoke();
    virtual void Unused2();
    virtual void Unused3();
    virtual void CloneTo(void* where) const;
};

template <class R, class A>
class Callback
{
public:
    void* storage[4];
};

template <class Base, class CB, class P>
class BaseCallbackJob : public Base
{
public:
    BaseCallbackJob(void* const& context, const CallbackImpl& cb);

    ta::Atomic<long> state;
    ta::Atomic<long> result;
    void* context;
    CB callback;
};

template <class Base, class CB, class P>
BaseCallbackJob<Base, CB, P>::BaseCallbackJob(void* const& ctx, const CallbackImpl& cb)
    : state(0), result(0), context(ctx)
{
    cb.CloneTo(&callback);
}

template BaseCallbackJob<Sequence<ta::ThreadSafe, ta::ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ta::ThreadSafe>::BaseCallbackJob(void* const&, const CallbackImpl&);

}
}   // namespace ns_bnet_BaseCallbackJob_ctor

// @f4 0x142661be0
namespace ns_bnet_BaseCallbackJob_dtor {
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void* apSlot);

namespace bnet {
template <class T>
class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }

    T* pObject;
    void (*pDeleter)(T*);
};

class ExternalAccountInfo;
class Job;
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08, field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20[25]; };
struct JobBase_bnet_detail_Composite_dtor : JobStorage, JobCollectionStorage { virtual ~JobBase_bnet_detail_Composite_dtor(); };
template <class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue() {} unsigned __int64 head; };
struct JobQueueSlot { char Storage[0x40]; };
struct JobQueue {
    IProducerConsumerQueue<Job> Interface;
    JobQueueSlot Slots[2];

    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job); }
};
// Never the final class, so it has no tables of its own.
struct __declspec(novtable) JobHolder : JobBase_bnet_detail_Composite_dtor { virtual ~JobHolder() {} };
struct __declspec(novtable) QueueJobBase : JobHolder {
    JobQueue Jobs;

    virtual ~QueueJobBase() {}
};

class ExternalAccountInfoCallbackJob_bnet_BaseCallbackJob_dtor : public QueueJobBase {
public:
    virtual ~ExternalAccountInfoCallbackJob_bnet_BaseCallbackJob_dtor();

    char unk178[0x188 - 0x178];
    UniquePtr<ExternalAccountInfo> Result;
};

// src: RTTI 0x142661be0 (vtables in the code)
// src: RTTI (bnet::UniquePtr<T>)
// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
// src: RTTI (the fixed two-slot producer/consumer job queue)
// src: RTTI (bnet::BaseCallbackJob's base part, destroyed out of line)
// src: RTTI (bnet::BaseCallbackJob<..., Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ...>)
ExternalAccountInfoCallbackJob_bnet_BaseCallbackJob_dtor::~ExternalAccountInfoCallbackJob_bnet_BaseCallbackJob_dtor() {}
}
}   // namespace ns_bnet_BaseCallbackJob_dtor

// @f4 0x142662260
// BaseCallbackJob<...>::DoAbort: abort the composite job under its job lock,
// then mark the job aborted.

struct WinSRWMutex_impl {
    long state;
};

void bnet_impl_WinSRWMutex_unlock(WinSRWMutex_impl* self);

struct ScopedMutex_impl {
    WinSRWMutex_impl* mutex;
    ~ScopedMutex_impl()
    {
        if (mutex)
            bnet_impl_WinSRWMutex_unlock(mutex);
    }
};

// The job's locking base; named with its address placeholder so the undefined
// member symbol binds to that address.
struct bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock {
    ScopedMutex_impl JobLock();
};

void bnet_detail_Composite_DoAbort(void* self);

struct BaseCallbackJob_impl : bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock {
    uint8_t unk_0000[0x17c];
    long abortFlag;
};

void bnet_BaseCallbackJob_DoAbort(BaseCallbackJob_impl* self)
{
    {
        ScopedMutex_impl lock = self->JobLock();
        bnet_detail_Composite_DoAbort(self);
    }
    _InterlockedExchange(&self->abortFlag, 1);
}

// @f4 0x1426622b0
struct Guard;
struct Record { unsigned char pad00[0x178]; long count; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_BaseCallbackJob_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}

// @f4 0x142662330
namespace ns_bnet_BaseCallbackJob_DoPump {
struct CallbackResult;
struct CallbackSink;
struct Cleanup;

struct CallbackResult
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;
};

struct CallbackSink
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup& result) = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
    uint64_t unk20Data;
    volatile uint64_t unk28Data;
};

struct Cleanup
{
    CallbackSink* context;
    void (*callback)(void*);

    Cleanup(CallbackSink*& aContext, void (*&aCallback)(void*)) : context(aContext), callback(aCallback)
    {
        aContext = nullptr;
        aCallback = nullptr;
    }
    ~Cleanup()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct BaseCallbackJob
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;

    volatile long long refFlag; // +0x8
    uint8_t padding[0x168]; // +0x10
    long state; // +0x178
    CallbackSink* sink; // +0x180
    CallbackSink* pendingSink; // +0x188
    void (*pendingCallback)(void*); // +0x190

    void DoPump();
};

extern "C" int bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(BaseCallbackJob* job);

static inline void DispatchResult(CallbackSink* sink, const Cleanup& result)
{
    if (sink != nullptr) {
        sink->unk18(result);
    } else {
        (&result.context)[0]->unk08();
    }
}

void BaseCallbackJob::DoPump()
{
    bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);

    if (!this->unk48())
        return;

    if (_InterlockedOr(&this->state, 0) != 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (oldRef != 0)
    {
        CallbackSink* sink = this->pendingSink;
        void** vtable = *(void***)sink;
        CallbackResult* result = ((CallbackResult* (*)(CallbackSink*))vtable[3])(sink);
        if (result == nullptr)
        {
            long long oldRef2 = _InterlockedOr64(&this->refFlag, 0);
            (&this->pendingSink->unk28Data)[0] = oldRef2;
        }
    }

    {
      Cleanup cleanup(this->pendingSink, this->pendingCallback);

      DispatchResult(this->sink, cleanup);
    }

    const int& done = 1;
    _InterlockedExchange((long*)&this->state, done);
}
}   // namespace ns_bnet_BaseCallbackJob_DoPump

// @f4 0x1426624b0
// Reasoned: atomically reads the flag (0x17c) and returns whether it is set.
struct bnet_BaseCallbackJob_IsCallbackReady_Object
{
    bool bnet_BaseCallbackJob_IsCallbackReady();

    uint8_t       unk00[0x17c];
    volatile long flag; // 0x17c
};

bool bnet_BaseCallbackJob_IsCallbackReady_Object::bnet_BaseCallbackJob_IsCallbackReady()
{
    return _InterlockedOr(&flag, 0) != 0;
}

// @f4 0x142662700
struct Cls {
    uint8_t unk00[0x188];
    void* ptr188;
};

struct Cls_b {
    void* unk00;
    void* unk08;
};

extern "C" void bnet_BaseCallbackJob_SetCallbackData(Cls* self, Cls_b* other)
{
    void* p = self->ptr188;
    if (p != nullptr) {
        uint8_t* b = static_cast<uint8_t*>(p);
        b[0x10] = 1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        void* rax = other->unk08;
        void* rcx = *reinterpret_cast<void**>(b + 0x20);
        *reinterpret_cast<void**>(b + 0x20) = rax;
        rax = other->unk00;
        other->unk08 = rcx;
        rcx = *reinterpret_cast<void**>(b + 0x18);
        *reinterpret_cast<void**>(b + 0x18) = rax;
        rax = other->unk08;
        other->unk00 = rcx;
        if (rax != nullptr) {
            reinterpret_cast<void(*)()>(rax)();
        }
        other->unk00 = nullptr;
    }
}
