// Functions of bnet/SessionResumeFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14266eb20
#pragma push_macro("resumeFlowObserverTable")
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
namespace bnet {
class Session;
class ResumeData;
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};
struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual size_t Count() const;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState* GetCollectionState();
    void Fail(uint64_t error) { SetError(error); }
    CollectionState* GetJobs() { return GetCollectionState(); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};
class bnet_AuthenticationFlow_ctor_ : public Job, public IJobCollection {
public:
    bnet_AuthenticationFlow_ctor_(Session*, Credentials*, unsigned, void*, void*, void*);
    ~bnet_AuthenticationFlow_ctor_();
    const void* observerMethods;
};
class SessionResumeFlow : public bnet_AuthenticationFlow_ctor_ {
public:
    SessionResumeFlow(Session*, Credentials*, const ResumeData*, unsigned, void*, void*, void*);
    virtual ~SessionResumeFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
#define resumeFlowObserverTable bnet_SessionResumeFlow_vftable
extern char resumeFlowObserverTable[];
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void bnet_SessionAuthResult_dtor(SessionAuthResult*);
class HttpResponseInfo {
public:
    int status, result;
    size_t headerCapacity, headerLength;
    char headers[512];
    size_t messageCapacity, messageLength;
    char message[512];
};
class SessionResumeCallback {
public:
    virtual ~SessionResumeCallback() {}
};
template<class Result, class Info> class Callback : public SessionResumeCallback {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_bnet_MakeCallback_SessionResumeFlow : AuthCallback {
    typedef void (SessionResumeFlow::*Method)();
    BoundCallback_bnet_MakeCallback_SessionResumeFlow(SessionResumeFlow*, Method);
    SessionResumeFlow* flow;
    Method method;
};
class bnet_SessionResumeRequest_ctor_ {
public:
    bnet_SessionResumeRequest_ctor_(const ResumeData*, const Session*, const SessionResumeCallback&);
    char requestStorage[0x22670];
    static void* operator new(size_t, void* storage) { return storage; }
};
struct OwnedRequest {
    void* job;
    void (*destroy)(void*);
    ~OwnedRequest() {
        if (destroy) destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    void* job;
    void (*destroy)(void*);
    ~OwnedJob() {
        if (destroy) destroy(job);
        job = 0;
    }
};
struct JobOptions { void* context; JobOptions() : context(0) {} };
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_SessionResumeRequest_ctor_*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection*, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport&);

typedef bnet_SessionResumeRequest_ctor_ SessionResumeRequest;
typedef BoundCallback_bnet_MakeCallback_SessionResumeFlow BoundCallback;
typedef JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport JobHandle;

static inline SessionResumeRequest* makeRequest(
    const ResumeData* resumeData, Session* session, const BoundCallback& callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(SessionResumeRequest)))
        SessionResumeRequest(resumeData, session, callback);
}

// src: RTTI bnet::SessionResumeFlow
SessionResumeFlow::SessionResumeFlow(
    Session* session, Credentials* credentials, const ResumeData* resumeData, unsigned provider,
    void* observer, void* context, void* completion)
    : bnet_AuthenticationFlow_ctor_(session, credentials, provider, observer, context, completion) {
    observerMethods = resumeFlowObserverTable;
    if (credentials->Supports(2)) {
        bnet_detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeRequest(resumeData, session, BoundCallback(this, &SessionResumeFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
            JobOptions())));
    }
    CollectionState* current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
#pragma pop_macro("resumeFlowObserverTable")
