// Functions of bnet/GameAccountLinkFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142668cb0
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern char bnet_GameAccountLinkFlow_vftable[];

namespace bnet {

class GlobalInfo;
class User;
enum AuthScheme : int;
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};

struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned __int64 error);
    virtual size_t Count() const;
};

struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned __int64 error);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState* GetCollectionState();
    void Fail(unsigned __int64 error) { SetError(error); }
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
    bnet_AuthenticationFlow_ctor_(GlobalInfo*, Credentials*, unsigned, void*, void*, void*);
    ~bnet_AuthenticationFlow_ctor_();
    const void* observerMethods;
};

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

class ResultCallback {
public:
    virtual ~ResultCallback() {}
};

template<class Result, class Info> class Callback : public ResultCallback {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    __int64 id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;

class GameAccountLinkFlow : public bnet_AuthenticationFlow_ctor_ {
public:
    typedef void (GameAccountLinkFlow::*Method)();
    GameAccountLinkFlow(GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountLinkFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};

struct AuthCallbackBind_bnet_MakeCallback_GameAccountLinkFlow : AuthCallback {
    AuthCallbackBind_bnet_MakeCallback_GameAccountLinkFlow(GameAccountLinkFlow* flow,
                                   GameAccountLinkFlow::Method method);
    GameAccountLinkFlow* flow;
    GameAccountLinkFlow::Method method;
};

class GameAccountLinkRequest {
public:
    GameAccountLinkRequest(const GlobalInfo&, const User&, const AuthScheme&, const char*, const AuthCallback&);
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

struct JobOptions {
    void* context;
    JobOptions() : context(0) {}
};

struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
    JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};

extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(GameAccountLinkRequest*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection*, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport&);

static inline GameAccountLinkRequest* makeRequest(
    GlobalInfo* const& session, const User& user, const AuthScheme& scheme, const char* token, const AuthCallback& callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(GameAccountLinkRequest)))
        GameAccountLinkRequest(*session, user, scheme, token, callback);
}

// src: PDB 1.10.155 bnet::GameAccountLinkFlow::GameAccountLinkFlow
GameAccountLinkFlow::GameAccountLinkFlow(
    GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : bnet_AuthenticationFlow_ctor_(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = bnet_GameAccountLinkFlow_vftable;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        bnet_detail_Composite_Push(this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeRequest(
                                    session, user, scheme, token,
                                    AuthCallbackBind_bnet_MakeCallback_GameAccountLinkFlow(this,
                                                                   &GameAccountLinkFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}
