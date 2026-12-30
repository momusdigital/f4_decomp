// Functions of bnet/RetrieveExternalAccountJob in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x1426619e0
typedef void* (*AllocateFn)(unsigned __int64 size);
extern AllocateFn bnet_impl_Memory_s_allocator;

struct CbBase
{
    virtual ~CbBase() {}
};

namespace bnet
{

class ExternalAccountInfo;
class CallbackImpl;
class RetrieveExternalAccountRequest;

enum BNetError
{
    BNetErrorNone = 0
};

struct OnOperationCompleted
{
    void* handler;
    OnOperationCompleted() : handler(0) {}
};

// Q14: Pass the borrowed handler as a one-word value so VC11 can reuse
// the fourth argument's home slot for the saved register.
struct CompletionRef
{
    void* const& handler;
};

namespace ta
{
struct ThreadSafe
{
};
struct ErrorPropagation
{
};
} // namespace ta

class Job
{
public:
    virtual ~Job();
    unsigned __int64 error;
    unsigned int started;
    unsigned int errorReported;
};

class HttpJob : public Job
{
public:
    virtual ~HttpJob();
};

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template<class T> class UniquePtr;

class IJobCollection
{
public:
    virtual ~IJobCollection();
    void bnet_detail_Composite_Push(UniquePtr<Job> job);
};

class HttpResponseInfo
{
    int status;
    int result;
    size_t headerCapacity;
    size_t headerLength;
    char headers[512];
    size_t messageCapacity;
    size_t messageLength;
    char message[512];
};

template<class T> class UniquePtr
{
public:
    T* pObject;
    void (*pDeleter)(void*);

private:
    UniquePtr(const UniquePtr&);
public:
    UniquePtr() : pObject(0), pDeleter(0) {}
    UniquePtr(UniquePtr&& other) : pObject(other.pObject), pDeleter(other.pDeleter)
    {
        other.pObject = 0;
        other.pDeleter = 0;
    }
    template<class U> UniquePtr(UniquePtr<U>&& other) : pObject(other.pObject), pDeleter(other.pDeleter)
    {
        other.pObject = 0;
        other.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
};

template<class Result, class Info> class Callback : public CbBase
{
public:
    virtual ~Callback() {}
    __int64 id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};

typedef Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo> AccountCallback;

namespace _impl
{
class AsyncOperation
{
public:
    virtual ~AsyncOperation();
    void* operation;
};

template<class Operation, class Error> class Observable : public Operation
{
public:
    Observable();
    void* field10;
    void* notifier;
};
} // namespace _impl

namespace _detail
{
class Composite : public Job, public IJobCollection
{
public:
    Composite();
    char jobs[0x170 - 0x20];
};

template<class Policy> class implComposite : public Composite
{
public:
    void* lock;
};
} // namespace _detail

template<class Policy> class Composite : public _detail::implComposite<Policy>
{
public:
    Composite();
};

struct QueueState
{
    char pad0[8];
    void* sink;
};

template<class Policy, class ErrorPolicy> class Sequence : public Composite<Policy>
{
public:
    unsigned int readIndex;
    unsigned int writeIndex;
};

template<class SequenceType, class CallbackType, class ThreadPolicy> class BaseCallbackJob : public SequenceType
{
public:
    BaseCallbackJob(void* const& onCompleted, const CallbackImpl& callback);
    void* completed;
    QueueState* queue;
    char pad190[8];
};

template<class CallbackType, class ThreadPolicy, class ErrorPolicy> class CallbackSequence
    : public BaseCallbackJob<Sequence<ThreadPolicy, ErrorPolicy>, CallbackType, ThreadPolicy>
{
public:
    CallbackSequence(void* const& onCompleted, const CallbackImpl& callback)
        : BaseCallbackJob<Sequence<ThreadPolicy, ErrorPolicy>, CallbackType, ThreadPolicy>(onCompleted, callback)
    {
    }
};

class RetrieveExternalAccountJob;

template<class CallbackType, class JobType> class CallbackBind : public CallbackType
{
public:
    JobType* job;
    typedef void (JobType::*MemberMethod)(unsigned __int64, UniquePtr<ExternalAccountInfo>&&, BNetError, HttpResponseInfo&);
    MemberMethod method;
};

typedef CallbackBind<AccountCallback, RetrieveExternalAccountJob> BoundAccountCallback;

class RetrieveExternalAccountJob : public CallbackSequence<AccountCallback, ta::ThreadSafe, ta::ErrorPropagation>,
                                   public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    RetrieveExternalAccountJob(const void* globalInfo, const void* authInfo, CompletionRef onCompleted,
                               const CallbackImpl& callback);
    void OnExternalAccountRetrieved(unsigned __int64 id, UniquePtr<ExternalAccountInfo>&& result, BNetError error,
                       HttpResponseInfo& info);
};

extern BoundAccountCallback MakeCallback(RetrieveExternalAccountJob& job, BoundAccountCallback::MemberMethod method);
extern UniquePtr<RetrieveExternalAccountRequest> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest(RetrieveExternalAccountRequest* request);
extern UniquePtr<HttpJob> bnet_TransportFactory_Create(UniquePtr<BaseHttpRequest>&& request, OnOperationCompleted onCompleted);

class RetrieveExternalAccountRequest : public BaseHttpRequest
{
public:
    char storage[0x22660];
    RetrieveExternalAccountRequest(const void* globalInfo, const void* authInfo, const CbBase& callback);
    ~RetrieveExternalAccountRequest();
};

// src: RTTI bnet::RetrieveExternalAccountJob
RetrieveExternalAccountJob::RetrieveExternalAccountJob(const void* globalInfo, const void* authInfo,
                                                       CompletionRef onCompleted, const CallbackImpl& callback)
    : CallbackSequence<AccountCallback, ta::ThreadSafe, ta::ErrorPropagation>(onCompleted.handler, callback)
{
    void* asyncOperation = operation;
    queue->sink = asyncOperation;

    BoundAccountCallback boundCallback = MakeCallback(*this, &RetrieveExternalAccountJob::OnExternalAccountRetrieved);

    UniquePtr<BaseHttpRequest> transportRequest(bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest(
        new (bnet_impl_Memory_s_allocator(sizeof(RetrieveExternalAccountRequest)))
            RetrieveExternalAccountRequest(globalInfo, authInfo, boundCallback)));
    bnet_detail_Composite_Push(bnet_TransportFactory_Create(std::move(transportRequest), OnOperationCompleted()));
}

} // namespace bnet
