// Functions of bnet/GameAccountGameCodeAuthenticationFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14266e0a0
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern char bnet_GameAccountGameCodeAuthenticationFlow_vftable[];

namespace bnet {

class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
};
extern SessionInfo* bnet_GlobalInfo_GetProduct(Session*);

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
    bnet_AuthenticationFlow_ctor_(Session*, Credentials*, unsigned, void*, void*, void*);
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

class GameAccountGameCodeAuthenticationFlow : public bnet_AuthenticationFlow_ctor_ {
public:
    typedef void (GameAccountGameCodeAuthenticationFlow::*Method)();
    GameAccountGameCodeAuthenticationFlow(Session* session, Credentials* httpConnectionProvider, char* gameCode,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountGameCodeAuthenticationFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};

struct AuthCallbackBind_bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow : AuthCallback {
    AuthCallbackBind_bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow(GameAccountGameCodeAuthenticationFlow* flow,
                                   GameAccountGameCodeAuthenticationFlow::Method method);
    GameAccountGameCodeAuthenticationFlow* flow;
    GameAccountGameCodeAuthenticationFlow::Method method;
};

class bnet_Session_GameAccountGameCodeAuthRequest_ctor_ {
public:
    bnet_Session_GameAccountGameCodeAuthRequest_ctor_(const Session*, char*, char*, const AuthCallback&);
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

extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_Session_GameAccountGameCodeAuthRequest_ctor_*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection*, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport&);

static inline bnet_Session_GameAccountGameCodeAuthRequest_ctor_* makeRequest(
    Session* const& session, char* const& gameCode, char* const& applicationId, const AuthCallback& callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet_Session_GameAccountGameCodeAuthRequest_ctor_)))
        bnet_Session_GameAccountGameCodeAuthRequest_ctor_(session, gameCode, applicationId, callback);
}

// src: PDB 1.10.155 bnet::GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow
GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow(
    Session* session, Credentials* httpConnectionProvider, char* gameCode, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : bnet_AuthenticationFlow_ctor_(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = bnet_GameAccountGameCodeAuthenticationFlow_vftable;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        bnet_detail_Composite_Push(this, JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(
                                bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeRequest(
                                    session, gameCode, bnet_GlobalInfo_GetProduct(session)->applicationId,
                                    AuthCallbackBind_bnet_MakeCallback_GameAccountGameCodeAuthenticationFlow(this,
                                                                   &GameAccountGameCodeAuthenticationFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}
