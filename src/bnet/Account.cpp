// Functions of bnet/Account in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>

// @f4 0x142603880
namespace ns_bnet_Account_AddFingerprint {
// src: RTTI AddFingerprintRequest in 0x142603880
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_AddFingerprintRequest_ctor_
    {
    public:
        bnet_AddFingerprintRequest_ctor_(const GlobalInfo& globalInfo, const char* fingerprint,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_AddFingerprintRequest_ctor_* request;
        void (*destroy)(bnet_AddFingerprintRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_AddFingerprintRequest_ctor_* request);

    AsyncOperationProxy bnet_Account_AddFingerprint(const char* fingerprint, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_AddFingerprintRequest_ctor_::RequestStorageSize))
                bnet_AddFingerprintRequest_ctor_(globalInfo, fingerprint, callback)));
    }
}
}   // namespace ns_bnet_Account_AddFingerprint

// @f4 0x142603930
namespace ns_bnet_Account_AnonymousAccountAuthenticate {
// bnet::Account::AnonymousAccountAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_AnonymousAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_AnonymousAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_AnonymousAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_AnonymousAuthenticationFlow_ctor
using bnet_AnonymousAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy AnonymousAccountAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::AnonymousAccountAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_AnonymousAccountAuthenticate

// @f4 0x142603a70
namespace ns_bnet_Account_AnonymousCreate {
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

// src: RTTI. The operation a Handle refers to: the AsyncOperation base of a flow, at +0x120 of a
// SessionAnonymousCreateFlow (inside its Observable<AsyncOperation, BNetError> base). Handle's constructor links
// itself in at +0x10 and takes a reference through +0x18 (bnet_AsyncOperationProxy_ctor_Observable).
struct Source
{
    void* pVTable;
    void* unk08;
    void* pFirstHandle;
    void* unk18;
    std::aligned_storage<0x40, 8>::type unk20;
};

// src: the constructor the game binds to Handle::Handle(Source*) (bnet_AsyncOperationProxy_ctor_Observable); 0x20 bytes
struct Handle
{
    Source* pSource;
    void* unk08;
    void* unk10;
    void* unk18;

    Handle(Source* apSource);
    ~Handle();
};

namespace bnet
{
class Job;

// src: reasoned from bnet_impl_UniquePtrFactory_Create_bnet_Job and the deleter it installs (bnet_impl_Memory_Deleter_bnet_Job): the owning pointer a job queue
// takes, {object, deleter}
template <class T>
class UniquePtr
{
public:
    UniquePtr(UniquePtr&& other);
    ~UniquePtr();

private:
    UniquePtr(const UniquePtr& other);

    T* object;
    void (*destroy)(T*);
};

// src: RTTI
template <class T>
class IDispenser
{
public:
    virtual T* Take() = 0;
};

// src: the name in the flow's constructor signature (??0SessionAnonymousCreateFlow@bnet@@QEAA@PEAVSession@1@PEAUCredentials@1@...):
// the constructor (bnet_SessionAnonymousCreateFlow_ctor) calls its first slot with 2 and tests the result. Reasoned: the connection provider
// the network hands out derives from it, so its subobject converts to Credentials* without code.
struct Credentials
{
    virtual bool HasConnection(int eConnection);
};

// src: RTTI (bnet::Network's base at +8); that it derives from Credentials is reasoned, see Credentials
class IHttpConnectionProvider : public Credentials
{
public:
    virtual ~IHttpConnectionProvider();
};

// src: RTTI
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<Job> job); // src: reasoned from the ownership transfer
};

// src: RTTI: IDispenser<Job> at +0 and IHttpConnectionProvider at +8; the constructor bnet_Network_ctor builds the
// queue of finished callbacks (ProducerConsumerQueue<UniquePtr<BaseCallback>, ThreadSafe>) at +0x3b0
class Network : public IDispenser<Job>, public IHttpConnectionProvider
{
public:
    IJobCollection& GetJobs()
    {
        return jobs;
    }

    // Q14: the IJobCollection subobject of bnet::Network (RTTI) is modelled as a member: a call through it then
    // reads its vtable from +0x10 directly, as the original does
    IJobCollection jobs;
    std::aligned_storage<0x3b0 - 0x18, 8>::type unk18;
    void* m_callbackQueue;
};

// src: RTTI: the primary base of every flow; 0x18 bytes, the flow's IJobCollection base follows at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: reasoned: only its address is taken (the flow's constructor passes it on), layout unknown
class Session
{
};

// src: RTTI: Job at +0, IJobCollection at +0x18, the AsyncOperation base at +0x120; 0x180 bytes
class SessionAnonymousCreateFlow : public Job, public IJobCollection
{
public:
    SessionAnonymousCreateFlow(Session* apSession, Credentials* apCredentials, void* apJobs, void* apCompleted,
        void* apCallback);

    std::aligned_storage<0x100, 8>::type unk020;
    Source unk120;
};

UniquePtr<Job> bnet_impl_UniquePtrFactory_Create_bnet_Job(Job* apJob);
}

extern bnet::Network* bnet_g_bnet;

// src: reasoned: creates the job that opens an anonymous session, queues it on the network and returns a
// handle to its operation
Handle bnet_Account_AnonymousCreate(void* pCallback)
{
    using namespace bnet;

    Session session;
    Network* pNetwork = bnet_g_bnet;
    // Q14: a second read of the global for the queue argument: with two distinct conditions the compiler lays
    // the two null checks out as separate blocks sharing one test, as the original does
    Network* pQueue = bnet_g_bnet;
    void* pCompleted = &pNetwork->m_callbackQueue;
    SessionAnonymousCreateFlow* pFlow = new (bnet_impl_Memory_s_allocator(sizeof(SessionAnonymousCreateFlow)))
        SessionAnonymousCreateFlow(&session, pNetwork ? pNetwork : nullptr,
            pQueue ? &pQueue->jobs : nullptr, &pCompleted, pCallback);

    Network* pJobs = bnet_g_bnet;
    pJobs->GetJobs().Submit(bnet_impl_UniquePtrFactory_Create_bnet_Job(pFlow));
    return Handle(pFlow ? &pFlow->unk120 : nullptr);
}
}   // namespace ns_bnet_Account_AnonymousCreate

// @f4 0x142603b50
namespace ns_bnet_Account_AnonymousUpgradeToQuick {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_AccountUpgradeAnonymousToQuickRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_AccountUpgradeAnonymousToQuickRequest_ctor::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_AnonymousUpgradeToQuick(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Account_AnonymousUpgradeToQuick

// @f4 0x142603c10
namespace ns_bnet_Account_CheckEmail {
// src: RTTI CheckEmailRequest in 0x142603c10
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_CheckEmailRequest_ctor_
    {
    public:
        bnet_CheckEmailRequest_ctor_(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_CheckEmailRequest_ctor_* request;
        void (*destroy)(bnet_CheckEmailRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_CheckEmailRequest_ctor_* request);

    AsyncOperationProxy bnet_Account_CheckEmail(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_CheckEmailRequest_ctor_::RequestStorageSize))
                bnet_CheckEmailRequest_ctor_(globalInfo, email, callback)));
    }
}
}   // namespace ns_bnet_Account_CheckEmail

// @f4 0x142603dd0
namespace ns_bnet_Account_Delete {
// src: RTTI AccountDeletionRequest in 0x142603dd0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_AccountDeletionRequest_ctor_
    {
    public:
        bnet_AccountDeletionRequest_ctor_(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_AccountDeletionRequest_ctor_* request;
        void (*destroy)(bnet_AccountDeletionRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_AccountDeletionRequest_ctor_* request);

    AsyncOperationProxy bnet_Account_Delete(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_AccountDeletionRequest_ctor_::RequestStorageSize))
                bnet_AccountDeletionRequest_ctor_(globalInfo, account, callback)));
    }
}
}   // namespace ns_bnet_Account_Delete

// @f4 0x1426043e0
namespace ns_bnet_Account_GameAccountExternalLink {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountExternalLinkFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountExternalLinkFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountExternalLinkFlow_ctor
using bnet_GameAccountExternalLinkFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountExternalLink(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameAccountExternalLink(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameAccountExternalLink

// @f4 0x142604530
namespace ns_bnet_Account_GameAccountExternalLinkConflictResolve {
// bnet::Account::GameAccountExternalLinkConflictResolve -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountExternalLinkConflictResolveFlow_ctor
using bnet_GameAccountExternalLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkConflictResolveFlow(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountExternalLinkConflictResolve(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameAccountExternalLinkConflictResolve(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkConflictResolveFlow(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameAccountExternalLinkConflictResolve

// @f4 0x142604680
namespace ns_bnet_Account_GameAccountGameCodeAuthenticate {
// bnet::Account::GameAccountGameCodeAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_GameAccountGameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountGameCodeAuthenticationFlow_ctor
using bnet_GameAccountGameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> bnet_impl_UniquePtrFactory_Create_GameAccountGameCodeAuthenticationFlow(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountGameCodeAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameAccountGameCodeAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = bnet_impl_UniquePtrFactory_Create_GameAccountGameCodeAuthenticationFlow(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameAccountGameCodeAuthenticate

// @f4 0x1426047c0
namespace ns_bnet_Account_GameAccountLink {
// bnet::Account::GameAccountExternalLink -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountLinkFlow_ctor {
class GameAccountExternalLinkExtraFlow;
}
using bnet_GameAccountLinkFlow_ctor::GameAccountExternalLinkExtraFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkExtraFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow this overload starts (constructor 0x142668cb0, not in the shared symbol map): the sibling's flow
// arguments plus one extra after the authentication info. The class sits in a scope named with that address
// placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountLinkFlow_ctor {
class GameAccountExternalLinkExtraFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkExtraFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                     const ExternalAuthInfo& auth, const void* extra, Platform platform,
                                     IJobCollection& jobs, const OnOperationCompleted& done,
                                     const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountLinkFlow_ctor
using bnet_GameAccountLinkFlow_ctor::GameAccountExternalLinkExtraFlow;

// _impl::UniquePtrFactory::Create<...> for that flow (not in the shared symbol map)
UniquePtr<GameAccountExternalLinkExtraFlow> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow(GameAccountExternalLinkExtraFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountLink(
        const User& user, const ExternalAuthInfo& auth, const void* extra,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


// GameAccountLink: the Account::GameAccountExternalLink overload (sibling 0x142604920) that passes one extra argument
// through to its flow.
bnet::AsyncOperationProxy bnet::Account::GameAccountLink(
    const User& user, const ExternalAuthInfo& auth, const void* extra,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkExtraFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(GameAccountExternalLinkExtraFlow))) GameAccountExternalLinkExtraFlow(gi, service ? &service->m_http : 0, user, auth, extra, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkExtraFlow> owned = bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow(flow);
    GameAccountExternalLinkExtraFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkExtraFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameAccountLink

// @f4 0x142604920
namespace ns_bnet_Account_GameAccountLinkConflictResolve {
// bnet::Account::GameAccountLinkConflictResolve -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class User;
struct ExternalAuthInfo;
class GlobalInfo {
public:

};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow;
}
using bnet_GameAccountLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<GameAccountExternalLinkFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x14266d5e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameAccountLinkConflictResolveFlow_ctor {
class GameAccountExternalLinkFlow : public FlowBase, public Source {
public:
    GameAccountExternalLinkFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const User& user,
                                const ExternalAuthInfo& auth, Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameAccountLinkConflictResolveFlow_ctor
using bnet_GameAccountLinkConflictResolveFlow_ctor::GameAccountExternalLinkFlow;

// _impl::UniquePtrFactory::Create<GameAccountExternalLinkFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<GameAccountExternalLinkFlow> bnet_impl_UniquePtrFactory_Create_GameAccountLinkConflictResolveFlow(GameAccountExternalLinkFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
    ~AsyncOperationProxy();
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameAccountLinkConflictResolve(
        const User& user, const ExternalAuthInfo& auth,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameAccountLinkConflictResolve(
    const User& user, const ExternalAuthInfo& auth,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    GameAccountExternalLinkFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(GameAccountExternalLinkFlow))) GameAccountExternalLinkFlow(gi, service ? &service->m_http : 0, user, auth, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<GameAccountExternalLinkFlow> owned = bnet_impl_UniquePtrFactory_Create_GameAccountLinkConflictResolveFlow(flow);
    GameAccountExternalLinkFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<GameAccountExternalLinkFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameAccountLinkConflictResolve

// @f4 0x142604a70
namespace ns_bnet_Account_GameCodeAuthenticate {
// bnet::Account::GameCodeAuthenticate -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x60];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};
enum Platform { PLATFORM_UNKNOWN = 0 };
class AccountResult;
class AccountAuthenticationStatus;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_GameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow;
}
using bnet_GameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

class IJobCollection {
public:
    virtual void Add(UniquePtr<AnonymousAuthenticationFlow> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x120];
};

// The flow constructor (0x142654240) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_GameCodeAuthenticationFlow_ctor {
class AnonymousAuthenticationFlow : public FlowBase, public Source {
public:
    AnonymousAuthenticationFlow(const GlobalInfo& info, const IHttpConnectionProvider* provider, const char* name,
                                Platform platform, IJobCollection& jobs,
                                const OnOperationCompleted& done,
                                const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_GameCodeAuthenticationFlow_ctor
using bnet_GameCodeAuthenticationFlow_ctor::AnonymousAuthenticationFlow;

// _impl::UniquePtrFactory::Create<AnonymousAuthenticationFlow> (PDB 1.10.155), not in the shared symbol map
UniquePtr<AnonymousAuthenticationFlow> bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow(AnonymousAuthenticationFlow* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

// bnet::GetCurrentPlatform (PDB 1.10.155), not in the shared symbol map
Platform bnet_GetCurrentPlatform();

class Account {
public:
    static AsyncOperationProxy GameCodeAuthenticate(
        const char* name,
        const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;


bnet::AsyncOperationProxy bnet::Account::GameCodeAuthenticate(
    const char* name,
    const Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>& cb)
{
    Platform platform = bnet_GetCurrentPlatform();
    Service* service = bnet_g_bnet;
    Service* jobsOwner = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    AnonymousAuthenticationFlow* flow = new (bnet_impl_Memory_s_allocator(sizeof(AnonymousAuthenticationFlow))) AnonymousAuthenticationFlow(gi, service ? &service->m_http : 0, name, platform, *(jobsOwner ? &jobsOwner->m_jobs : 0), done, cb);
    {
    UniquePtr<AnonymousAuthenticationFlow> owned = bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow(flow);
    AnonymousAuthenticationFlow* p = owned.Get();
    AsyncOperationProxy proxy(p);
    IJobCollection& jobs = bnet_g_bnet->m_jobs;
    jobs.Add(UniquePtr<AnonymousAuthenticationFlow>(owned, p));
    return proxy;
    }
}
}   // namespace ns_bnet_Account_GameCodeAuthenticate

// @f4 0x142604bb0
namespace ns_bnet_Account_GetAccountInfo {
// src: RTTI AccountInfoRequest in 0x142604bb0
struct CbBase;

namespace bnet
{
    struct GlobalInfo
    {
    };

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class AccountInfoRequest
    {
    public:
        AccountInfoRequest(const void* globalInfo, void* requestData,
            const CbBase& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        AccountInfoRequest* request;
        void (*destroy)(AccountInfoRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(AccountInfoRequest* request);

    AsyncOperationProxy bnet_Account_GetAccountInfo(void* requestData, const CbBase& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(AccountInfoRequest::RequestStorageSize))
                AccountInfoRequest(&globalInfo, requestData, callback)));
    }
}
}   // namespace ns_bnet_Account_GetAccountInfo

// @f4 0x142604c60
namespace ns_bnet_Account_GetTwitchInfo {
// src: RTTI TwitchAccountInfoRequest in 0x142604c60
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_TwitchAccountInfoRequest_ctor_
    {
    public:
        bnet_TwitchAccountInfoRequest_ctor_(const GlobalInfo& globalInfo, const char* account,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_TwitchAccountInfoRequest_ctor_* request;
        void (*destroy)(bnet_TwitchAccountInfoRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_TwitchAccountInfoRequest_ctor_* request);

    AsyncOperationProxy bnet_Account_GetTwitchInfo(const char* account, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_TwitchAccountInfoRequest_ctor_::RequestStorageSize))
                bnet_TwitchAccountInfoRequest_ctor_(globalInfo, account, callback)));
    }
}
}   // namespace ns_bnet_Account_GetTwitchInfo

// @f4 0x142604d10
namespace ns_bnet_Account_IsAccountLinkable {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);
extern int bnet_GetCurrentPlatform();

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_IsAccountLinkableRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, Session* apSession, int aiArg1, int aiPrelude, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_IsAccountLinkableRequest_ctor::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_IsAccountLinkable(Session* apSession, int aiArg1, const void* apArg2)
{
    int nPrelude = bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apSession, aiArg1, nPrelude, apArg2)));
}
}
}   // namespace ns_bnet_Account_IsAccountLinkable

// @f4 0x142604de0
namespace ns_bnet_Account_LinkAccount {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn bnet_impl_Memory_s_allocator;
extern int32_t bnet_GetCurrentPlatform();

namespace bnet_AccountLinkingRequest_ctor {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* a1, void* a2, void* a3, int32_t a4, void* a5);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}

struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Account_LinkAccount(void* a1, void* a2, void* a3) {
    int32_t id = bnet_GetCurrentPlatform();
    uint8_t tag;
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet_AccountLinkingRequest_ctor::RequestObj));
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr(new (mem) bnet_AccountLinkingRequest_ctor::RequestObj(&tag, a1, a2, id, a3)));
}
}   // namespace ns_bnet_Account_LinkAccount

// @f4 0x142604fc0
namespace ns_bnet_Account_RecoverPassword {
// src: RTTI RecoverPasswordRequest in 0x142604fc0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class RecoverPasswordRequest
    {
    public:
        RecoverPasswordRequest(const char* host, const char* username, const char* token);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        RecoverPasswordRequest* request;
        void (*destroy)(RecoverPasswordRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(RecoverPasswordRequest* request);

    AsyncOperationProxy bnet_Account_RecoverPassword(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(RecoverPasswordRequest::RequestStorageSize))
                RecoverPasswordRequest(reinterpret_cast<const char*>(&globalInfo), username, reinterpret_cast<const char*>(&callback))));
    }
}
}   // namespace ns_bnet_Account_RecoverPassword

// @f4 0x142605070
namespace ns_bnet_Account_RecoverUsername {
// src: RTTI RecoverUsernameRequest in 0x142605070
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_RecoverUsernameRequest_ctor_
    {
    public:
        bnet_RecoverUsernameRequest_ctor_(const GlobalInfo& globalInfo, const char* email,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_RecoverUsernameRequest_ctor_* request;
        void (*destroy)(bnet_RecoverUsernameRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_RecoverUsernameRequest_ctor_* request);

    AsyncOperationProxy bnet_Account_RecoverUsername(const char* email, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_RecoverUsernameRequest_ctor_::RequestStorageSize))
                bnet_RecoverUsernameRequest_ctor_(globalInfo, email, callback)));
    }
}
}   // namespace ns_bnet_Account_RecoverUsername

// @f4 0x142605120
namespace ns_bnet_Account_ResendVerification {
// src: RTTI ResendVerificationRequest in 0x142605120
namespace bnet
{
    class Session
    {
    };

    class ResendVerificationCallback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* session, const char* email,
            const ResendVerificationCallback& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        ResendVerificationRequest* request;
        void (*destroy)(ResendVerificationRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(ResendVerificationRequest* request);

    AsyncOperationProxy bnet_Account_ResendVerification(const char* email, const ResendVerificationCallback& callback)
    {
        Session session;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(ResendVerificationRequest::RequestStorageSize))
                ResendVerificationRequest(&session, email, callback)));
    }
}
}   // namespace ns_bnet_Account_ResendVerification

// @f4 0x1426052e0
namespace ns_bnet_Account_RetrieveAccountFromExternalId {
// src: reasoned RetrieveAccountFromExternalId wrapper 0x1426052e0
struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

namespace bnet_ExternalServiceRetrieveAccountRequest_ctor
{
    struct RetrieveAccountRequest;
}

namespace bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest
{
    struct RequestGuard
    {
        RequestGuard(bnet_ExternalServiceRetrieveAccountRequest_ctor::RetrieveAccountRequest* a_request);
        ~RequestGuard()
        {
            if (m_deleter)
                m_deleter(m_object);
            m_object = 0;
        }

        void* m_object;
        void (*m_deleter)(void*);
    };
}

struct RequestOwner
{
    RequestOwner(bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest::RequestGuard&& a_guard)
    {
        m_object = a_guard.m_object;
        m_deleter = a_guard.m_deleter;
        a_guard.m_object = 0;
        a_guard.m_deleter = 0;
    }
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }

    void* m_object;
    void (*m_deleter)(void*);
};

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct ArrayView
{
    const char** m_data;
    unsigned long long m_size;
};

namespace bnet_ExternalServiceRetrieveAccountRequest_ctor
{
    struct RetrieveAccountRequest
    {
        RetrieveAccountRequest(void* a_tag, unsigned long long a_user, int a_scheme, ArrayView a_view, const void* a_callback);
    };
}

struct MemoryFiveArgs
{
    template <class T, class A, class B, class C, class D, class E>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth, E a_fifth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth, a_fifth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

unsigned long long bnet_User_GetSessionId(const void* a_user);

bnet::AsyncOperationProxy bnet_Account_RetrieveAccountFromExternalId(const void* a_user, int a_scheme, ArrayView a_view, const void* a_callback)
{
    AllocatorTag tag;
    unsigned long long user = bnet_User_GetSessionId(a_user);
    return bnet_g_bnet->bnet_Network_Push(RequestOwner(bnet_impl_UniquePtrFactory_Create_ExternalServiceRetrieveAccountRequest::RequestGuard(MemoryFiveArgs::PlacementNew<bnet_ExternalServiceRetrieveAccountRequest_ctor::RetrieveAccountRequest, void*, unsigned long long, int, const ArrayView&, const void*>(bnet_impl_Memory_s_allocator(0x22668), &tag, user, a_scheme, a_view, a_callback))));
}
}   // namespace ns_bnet_Account_RetrieveAccountFromExternalId

// @f4 0x142605400
namespace ns_bnet_Account_RetrieveExternalAccount {
// bnet::Account::RetrieveExternalAccount -- src: PDB 1.10.155 (names and signatures)

struct Source {
    char m_data[0x28];
};

class Handle {
public:
    Handle(Source* source);
    ~Handle();
    void* m_h;
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {

class GlobalInfo {
public:
    int32_t m_value;
};

struct ExternalAuthInfo {
    char m_pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0), m_owner(0) {}
    UniquePtr(UniquePtr& o, T* p) : m_ptr(p), m_owner(o.m_owner) { o.m_ptr = 0; o.m_owner = 0; }
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_owner(other.m_owner)
    {
        other.m_ptr = 0;
        other.m_owner = 0;
    }
    ~UniquePtr() { m_ptr = 0; }
    T* Get() const { return m_ptr; }
    T* m_ptr;
    void* m_owner;

private:
    UniquePtr(const UniquePtr&);
};

template <class A, class B>
class Callback {
public:
    void* m_impl;
};

class IBase0 {
public:
    virtual void Slot0();
};

class IHttpConnectionProvider {
public:
    virtual void Slot0();
};

namespace bnet_RetrieveExternalAccountJob_ctor {
class RetrieveExternalAccountJob;
}
using bnet_RetrieveExternalAccountJob_ctor::RetrieveExternalAccountJob;

class IJobCollection {
public:
    virtual void Add(UniquePtr<RetrieveExternalAccountJob> job) {}
};

class OnOperationCompleted {
public:
    explicit OnOperationCompleted(const void* t) : m_target(t) {}
    const void* m_target;
};

class Service : public IBase0 {
public:
    IHttpConnectionProvider m_http;
    IJobCollection m_jobs;
    char m_pad[0x3b0 - 0x18];
    char m_target;
};

class FlowBase {
public:
    char m_pad[0x198];
};

// The job constructor (0x1426619e0) is not in the shared symbol map: the class sits in a scope named with that
// address placeholder so its undefined constructor symbol binds there.
namespace bnet_RetrieveExternalAccountJob_ctor {
class RetrieveExternalAccountJob : public FlowBase, public Source {
public:
    RetrieveExternalAccountJob(const GlobalInfo& info, const ExternalAuthInfo& auth,
                               const OnOperationCompleted& done,
                               const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
}  // namespace bnet_RetrieveExternalAccountJob_ctor
using bnet_RetrieveExternalAccountJob_ctor::RetrieveExternalAccountJob;

// _impl::UniquePtrFactory::Create<RetrieveExternalAccountJob> (PDB 1.10.155), not in the shared symbol map
UniquePtr<RetrieveExternalAccountJob> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob(RetrieveExternalAccountJob* p);

class AsyncOperationProxy : public Handle {
public:
    explicit AsyncOperationProxy(Source* s) : Handle(s) {}
};

class Account {
public:
    static AsyncOperationProxy RetrieveExternalAccount(
        const ExternalAuthInfo& auth,
        const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb);
};

}  // namespace bnet

extern bnet::Service* bnet_g_bnet;

bnet::AsyncOperationProxy bnet::Account::RetrieveExternalAccount(
    const ExternalAuthInfo& auth,
    const Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>& cb)
{
    Service* service = bnet_g_bnet;
    GlobalInfo gi;
    OnOperationCompleted done(&service->m_target);
    RetrieveExternalAccountJob* flow = new (bnet_impl_Memory_s_allocator(sizeof(RetrieveExternalAccountJob))) RetrieveExternalAccountJob(gi, auth, done, cb);
    {
        UniquePtr<RetrieveExternalAccountJob> owned = bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob(flow);
        RetrieveExternalAccountJob* p = owned.Get();
        AsyncOperationProxy proxy(p);
        IJobCollection& jobs = bnet_g_bnet->m_jobs;
        jobs.Add(UniquePtr<RetrieveExternalAccountJob>(owned, p));
        return proxy;
    }
}
}   // namespace ns_bnet_Account_RetrieveExternalAccount

// @f4 0x142605610
namespace ns_bnet_Account_StartNewGameSession {
void operator delete(void*, void*) throw();

struct EmptyTag
{
    EmptyTag() {}
};
struct InputArg;
struct ParamArg;
struct ServiceField
{
    uint64_t unk00;
};

struct Source
{
    uint64_t unk00;
};

struct Handle
{
    uint64_t unk00;

    Handle(Source* apSource);
    ~Handle();
};

namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
{
struct JobPtr
{
    void* pJob;
    void* pRefCount;

    JobPtr(void* apJob);
    JobPtr(const JobPtr& arOther);
    ~JobPtr();
};
}

struct Dispatcher
{
    virtual void Submit(bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr aJob);
};

struct ClientGlobal
{
    uint64_t unk00[2];
    Dispatcher m_dispatcher;
    uint8_t unk18[0x398];
    ServiceField m_service;
};

extern ClientGlobal* bnet_g_bnet;
typedef void* (*AllocFn)(size_t);
extern AllocFn bnet_impl_Memory_s_allocator;

namespace bnet_NewGameSessionFlow_ctor
{
struct NewGameSessionFlow
{
    uint8_t unk000[0x120];
    Source m_source;
    uint8_t unk128[0x40];

    static void* operator new(size_t, void* apMem) { return apMem; }

    NewGameSessionFlow(const EmptyTag& arTag, InputArg* apInput, ServiceField* const& arService, ParamArg* apParam);
};
}

// src: RTTI (bnet::NewGameSessionFlow launcher)
Handle bnet_Account_StartNewGameSession(InputArg* apInput, ParamArg* apParam)
{
    ServiceField* pService = &bnet_g_bnet->m_service;
    bnet_NewGameSessionFlow_ctor::NewGameSessionFlow* pFlow =
        new (bnet_impl_Memory_s_allocator(sizeof(bnet_NewGameSessionFlow_ctor::NewGameSessionFlow)))
            bnet_NewGameSessionFlow_ctor::NewGameSessionFlow(EmptyTag(), apInput, pService, apParam);
    Dispatcher& dispatcher = bnet_g_bnet->m_dispatcher;
    dispatcher.Submit(bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr(pFlow));
    return Handle(pFlow ? &pFlow->m_source : 0);
}
}   // namespace ns_bnet_Account_StartNewGameSession

// @f4 0x1426058c0
namespace ns_bnet_Account_ValidateSession {
// src: reasoned SessionValidateRequest factory 0x1426058c0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);
extern const char* bnet_User_GetSessionId(void* apSession);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace bnet_SessionValidateRequest_ctor
    {
        struct Request
        {
            Request(const char* apToken, Tag akTag, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_SessionValidateRequest_ctor::Request;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_ValidateSession(void* apSession, void* apCallback)
{
    const char* pToken = bnet_User_GetSessionId(apSession);
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(pToken, Tag(), apCallback))));
}
}
}   // namespace ns_bnet_Account_ValidateSession

// @f4 0x1426059b0
namespace ns_bnet_Account_ValidateUsername {
// src: RTTI UsernameValidationRequest in 0x1426059b0
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class UsernameValidationRequest
    {
    public:
        UsernameValidationRequest(const GlobalInfo& globalInfo, const char* username,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        UsernameValidationRequest* request;
        void (*destroy)(UsernameValidationRequest* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(UsernameValidationRequest* request);

    AsyncOperationProxy bnet_Account_ValidateUsername(const char* username, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(UsernameValidationRequest::RequestStorageSize))
                UsernameValidationRequest(globalInfo, username, callback)));
    }
}
}   // namespace ns_bnet_Account_ValidateUsername

// @f4 0x142605a60
namespace ns_bnet_Account_VerifyFingerprint {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyFingerprintRequest_ctor
    {
        struct Job
        {
            Job(Tag* apTag, const void* apArg1, const void* apArg2,
                const void* apArg3, const void* apArg4);
            ~Job();

            char data[0x22668];
        };
    }
    using bnet_VerifyFingerprintRequest_ctor::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyFingerprint(const void* apArg1, const void* apArg2,
                        const void* apArg3, const void* apArg4)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(&kTag, apArg1, apArg2, apArg3, apArg4)));
}
}
}   // namespace ns_bnet_Account_VerifyFingerprint

// @f4 0x142605b30
namespace ns_bnet_Account_VerifyFingerprint_2 {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyFingerprintRequest_ctor_2
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_VerifyFingerprintRequest_ctor_2::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyFingerprint_2(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Account_VerifyFingerprint_2

// @f4 0x142605bf0
namespace ns_bnet_Account_VerifyLink {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_VerifyLinkRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22670];
        };
    }
    using bnet_VerifyLinkRequest_ctor::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Account_VerifyLink(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Account_VerifyLink
