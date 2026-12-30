// Functions of bnet/SessionQuickCreateFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655650
namespace ns_bnet_SessionQuickCreateFlow_ctor {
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
class SessionQuickCreateFlow : public bnet_AuthenticationFlow_ctor_ {
  public:
    SessionQuickCreateFlow(Session *, Credentials *, void *, unsigned, void *, void *, void *);
    virtual ~SessionQuickCreateFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
class SessionAuthResult {
  public:
    void *handle;
    char storage[0xa20];
};
class HttpResponseInfo;
class SessionCompletionCallback {
  public:
    virtual ~SessionCompletionCallback() {}
};
template <class Result, class Info> class Callback : public SessionCompletionCallback {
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
typedef void (SessionQuickCreateFlow::*BoundMethod)();
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    CallbackBind(Flow *owner, BoundMethod target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
    Flow *flow;
    BoundMethod method;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
class bnet_SessionQuickCreateRequest_ctor_ {
  public:
    bnet_SessionQuickCreateRequest_ctor_(const Session *, void *, unsigned, const SessionCompletionCallback &);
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
extern char bnet_SessionQuickCreateFlow_vftable[];
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern OwnedJob bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_SessionQuickCreateRequest_ctor_ *);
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
inline Request *New(Session *const &session, void *const &account, const unsigned &language, const CallbackType &callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(session, account, language, callback);
}
} // namespace bnet

struct SessionState { char accountState[0x588]; bool authenticated; };
extern SessionState* bnet_GlobalInfo_GetProduct(Session*);

// src: RTTI bnet::SessionQuickCreateFlow
SessionQuickCreateFlow::SessionQuickCreateFlow(Session *session, Credentials *credentials,
                                                       void *account, unsigned platform, void *observer, void *context, void *completion)
    : bnet_AuthenticationFlow_ctor_(session, credentials, platform, observer, context, completion) {
    observableMethods = bnet_SessionQuickCreateFlow_vftable;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else if (credentials->Supports(1) && bnet_GlobalInfo_GetProduct(session)->authenticated) {
        Fail(0x1000000000008ULL);
    } else {
        typedef CallbackBind<AuthCallback, SessionQuickCreateFlow> Bound;
        BoundMethod method = &SessionQuickCreateFlow::bnet_AuthenticationFlow_OnSessionAuthenticated;
        unsigned language = GetCurrentPlatform();
        bnet_detail_Composite_Push(this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::New<bnet_SessionQuickCreateRequest_ctor_>(
                                    session, account, language, Bound(this, method))),
                                JobOptions())));
    }
}
}   // namespace ns_bnet_SessionQuickCreateFlow_ctor
