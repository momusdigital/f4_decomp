#include "f4_common.h"

void operator delete(void*, void*) throw();

#include <new>

// src: PDB 1.10.155: the allocator the client allocates its objects with
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

// src: PDB 1.10.155: the observable operation base a proxy watches
struct Source
{
    char m_body[0x10];
};
// src: PDB 1.10.155: a handle on one operation of a flow
class Handle
{
public:
    Handle(Source* apSource);
    ~Handle();
    char m_body[0x20];
};
namespace bnet
{
// src: PDB 1.10.155: the platform a session is created for
enum Platform
{
    PLATFORM_NONE
};

// src: PDB 1.10.155: the owning pointer a job queue takes, {object, deleter}
template <class T>
class UniquePtr
{
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

class AccountResult;
class AccountAuthenticationStatus;
class ExternalAuthInfo;

// src: PDB 1.10.155: the platform-wide state a flow reads
class GlobalInfo
{
public:
};

// src: PDB 1.10.155: the completion sink a flow reports to
template <class TResult, class TStatus>
class Callback
{
public:
    char m_body[0x10];
};

// src: PDB 1.10.155: the operation base of a flow, the part a proxy observes
typedef ::Source Observable;

// src: PDB 1.10.155 bnet::Job: the work item a queue runs
class Job
{
public:
    char m_body[0x120];
};

// src: PDB 1.10.155 bnet::AsyncOperationProxy: a handle on one operation of a flow
typedef ::Handle AsyncOperationProxy;

// src: PDB 1.10.155: the queue finished operations are reported to
class OperationQueue
{
public:
    char m_body[0x10];
};

// src: PDB 1.10.155 bnet::OnOperationCompleted: a queue handed on by reference
class OnOperationCompleted
{
public:
    OnOperationCompleted(OperationQueue& arQueue) : m_pQueue(&arQueue) {}

    OperationQueue* m_pQueue;
};

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::Job>: the owning pointer a queue takes
namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
{
struct JobHandle;
}

// src: PDB 1.10.155: the queue a new job is handed to
class IJobCollection
{
public:
    virtual void Submit(const bnet_impl_UniquePtrFactory_Create_bnet_Job::JobHandle& arJob);
};

namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
{
struct JobHandle
{
    void* pObject;
    void (*pDeleter)(void*);

    explicit JobHandle(Job* apJob);
    void Enqueue(IJobCollection& arJobs) const;
};

inline void JobHandle::Enqueue(IJobCollection& arJobs) const
{
    arJobs.Submit(*this);
}
}

// src: PDB 1.10.155 bnet::IHttpConnectionProvider: the connection provider base of the client
class IHttpConnectionProvider
{
public:
    virtual void Release();
};

// src: PDB 1.10.155: the first base of the client, the dispenser of finished jobs
class IDispenser
{
public:
    virtual void Take();
};

class IJobCollection;

// src: PDB 1.10.155 bnet::ExternalAuthenticationFlow: the job that authenticates an account against a
// provider; its operation base sits at +0x120
namespace bnet_ExternalAuthenticationFlow_ctor_bool
{
class ExternalAuthenticationFlow : public Job, public Observable
{
public:
    static void* operator new(size_t, void* apMemory) { return apMemory; }

    ExternalAuthenticationFlow(GlobalInfo& arInfo, IHttpConnectionProvider* apProvider,
        ExternalAuthInfo& arAuthInfo, bool abSession, Platform aePlatform, IJobCollection* apJobs,
        OnOperationCompleted& arCompleted,
        Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& arCallback);

    char m_tail[0x5b8 - 0x130];
};
}
using bnet_ExternalAuthenticationFlow_ctor_bool::ExternalAuthenticationFlow;

// src: PDB 1.10.155 bnet::Account: a class of account operations, no state
class Account
{
public:
    static AsyncOperationProxy ExternalAuthenticate(ExternalAuthInfo& arAuthInfo, bool abSession,
        Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& arCallback);
};

// src: PDB 1.10.155: the client singleton, the connection provider base at +8, the job collection at +0x10,
// the finished-operation queue at +0x3b0
class InternalBNet : public IDispenser
{
public:
    IHttpConnectionProvider m_provider;
    IJobCollection m_jobs;
    char m_reserved18[0x3b0 - 0x18];
    OperationQueue m_callbacks;
};
}

// src: PDB 1.10.155: the client the platform keeps
extern bnet::InternalBNet* bnet_g_bnet;

// src: PDB 1.10.155 bnet::GetCurrentPlatform(void)
int bnet_GetCurrentPlatform();

bnet::AsyncOperationProxy bnet::Account::ExternalAuthenticate(bnet::ExternalAuthInfo& arAuthInfo, bool abSession,
    bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>& arCallback)
{
    bnet::GlobalInfo kInfo;
    bnet::Platform ePlatform = static_cast<bnet::Platform>(bnet_GetCurrentPlatform());
    bnet::InternalBNet* pClient = bnet_g_bnet;
    bnet::InternalBNet* pJobsClient = bnet_g_bnet;
    bnet::OnOperationCompleted kCompleted(pClient->m_callbacks);
    void* pMemory = bnet_impl_Memory_s_allocator(sizeof(bnet::ExternalAuthenticationFlow));
    bnet::ExternalAuthenticationFlow* pFlow = new (pMemory)
        bnet::ExternalAuthenticationFlow(kInfo, pClient ? &pClient->m_provider : nullptr, arAuthInfo, abSession,
            ePlatform, pJobsClient ? &pJobsClient->m_jobs : nullptr, kCompleted, arCallback);

    bnet::InternalBNet* pQueue = bnet_g_bnet;
    bnet::bnet_impl_UniquePtrFactory_Create_bnet_Job::JobHandle(pFlow).Enqueue(pQueue->m_jobs);

    return bnet::AsyncOperationProxy(pFlow);
}
