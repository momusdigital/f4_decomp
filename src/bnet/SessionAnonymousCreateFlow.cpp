// Functions of bnet/SessionAnonymousCreateFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142654c40
namespace ns_bnet_SessionAnonymousCreateFlow_ctor {
namespace bnet {
class Session;
extern unsigned GetCurrentPlatform();
struct Credentials {
    virtual bool Supports(unsigned provider) = 0;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned long long error);
    void Fail(unsigned long long error) { SetError(error); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionState[0x100];
};

struct bnet_AuthenticationFlow_ctor_ : Job, IJobCollection {
    bnet_AuthenticationFlow_ctor_(Session *, Credentials *, unsigned, void *, void *, void *);
    ~bnet_AuthenticationFlow_ctor_();
    const void *observableMethods;
};
class SessionAnonymousCreateFlow : public bnet_AuthenticationFlow_ctor_ {
  public:
    SessionAnonymousCreateFlow(Session *, Credentials *, void *, void *, void *);
    virtual ~SessionAnonymousCreateFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
class SessionAuthResult {
  public:
    void *handle;
    char storage[0xa20];
};
class HttpResponseInfo;
class AnonymousAccountCallback {
  public:
    virtual ~AnonymousAccountCallback() {}
};
template <class Result, class Info> class Callback : public AnonymousAccountCallback {
  public:
    Callback();
    virtual ~Callback();
    long long id;
    bool enabled;
    Result result;
    void *request;
    int httpStatus;
    int resultCode;
    void *context;
    size_t responseLength;
    char response[512];
    size_t infoCapacity;
    size_t infoLength;
    char info[512];
};
typedef void (SessionAnonymousCreateFlow::*BoundMethod)();
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    CallbackBind(Flow *owner, BoundMethod target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
    Flow *flow;
    BoundMethod method;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
class SessionAnonymousAccountCreateRequest {
  public:
    SessionAnonymousAccountCreateRequest(const Session *, const AnonymousAccountCallback &);
    char content[0x22670];
    static void *operator new(size_t, void *storage) { return storage; }
    static void operator delete(void *, void *) {}
};
struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob &&);
    void *job;
    void (*destroy)(void *);
};
} // namespace bnet

using namespace bnet;
extern char bnet_SessionAnonymousCreateFlow_vftable[];
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern OwnedJob bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(SessionAnonymousAccountCreateRequest *);
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
extern OwnedJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection *, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);
extern void bnet_SessionAuthResult_dtor(void *);
extern void bnet_SessionAuthResult_ctor_2(SessionAuthResult *);
template <class Result, class Info> Callback<Result, Info>::Callback() : id(-1), enabled(false) {
    bnet_SessionAuthResult_ctor_2(&result);
    request = 0;
    httpStatus = -1;
    resultCode = -1;
    responseLength = 0;
    response[0] = 0;
    infoLength = 0;
    info[0] = 0;
}
template <class Result, class Info> Callback<Result, Info>::~Callback() { bnet_SessionAuthResult_dtor(&result); }

namespace bnet {
template <class Request, class CallbackType>
inline Request *New(Session *session, const CallbackType &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(session, callback);
}
} // namespace bnet

// src: RTTI bnet::SessionAnonymousCreateFlow
SessionAnonymousCreateFlow::SessionAnonymousCreateFlow(Session *session, Credentials *credentials,
                                                       void *observer, void *context, void *completion)
    : bnet_AuthenticationFlow_ctor_(session, credentials, GetCurrentPlatform(), observer, context, completion) {
    observableMethods = bnet_SessionAnonymousCreateFlow_vftable;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        typedef CallbackBind<AuthCallback, SessionAnonymousCreateFlow> Bound;
        bnet_detail_Composite_Push(this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::New<SessionAnonymousAccountCreateRequest>(
                                    session, Bound(this, &SessionAnonymousCreateFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}   // namespace ns_bnet_SessionAnonymousCreateFlow_ctor
