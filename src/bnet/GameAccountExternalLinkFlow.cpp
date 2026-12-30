// Functions of bnet/GameAccountExternalLinkFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14266d5e0
// Adapted from the verified sibling 0x14266c650 (GameAccountExternalAuthenticationFlow ctor).

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
    const char *GetApplicationId() const { return applicationId; }
};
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
    const void *observerMethods;
    char observerState[0x58];
};
struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
    unsigned provider;
    char *begin, *end, *capacityEnd;
    size_t length;
    char inlineText[1024];
};
struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo &);
};
extern unsigned bnet_GlobalInfo_GetLanguage(Session *);
class GameAccountExternalLinkFlow : public bnet_AuthenticationFlow_ctor_ {
public:
    GameAccountExternalLinkFlow(Session*, Credentials*, const SteamExternalAuthInfo &, const char*, unsigned, void*, void*, void*);
    virtual ~GameAccountExternalLinkFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
extern char bnet_GameAccountExternalLinkFlow_vftable[];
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
class AuthCallbackBase {
public:
    virtual ~AuthCallbackBase() {}
};
template<class Result, class Info> class Callback : public AuthCallbackBase {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_bnet_MakeCallback_GameAccountExternalLinkFlow : AuthCallback {
    typedef void (GameAccountExternalLinkFlow::*Method)();
    BoundCallback_bnet_MakeCallback_GameAccountExternalLinkFlow(GameAccountExternalLinkFlow*, Method);
    GameAccountExternalLinkFlow* flow;
    Method method;
};
struct OptionalLanguage {
    unsigned language;
    bool present;
    OptionalLanguage(unsigned value) { present = true; language = value; }
    OptionalLanguage(const OptionalLanguage &rhs) : present(rhs.present) { if (present) language = rhs.language; }
    ~OptionalLanguage() { present = false; }
};
class bnet_GameAccountExternalLinkRequest_ctor_ {
public:
    bnet_GameAccountExternalLinkRequest_ctor_(const Session*, const SteamExternalAuthInfo&, const char*, unsigned, OptionalLanguage, const AuthCallbackBase&);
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
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_GameAccountExternalLinkRequest_ctor_*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void bnet_detail_Composite_Push(IJobCollection*, const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport&);

typedef bnet_GameAccountExternalLinkRequest_ctor_ SessionExternalAuthRequest;
typedef BoundCallback_bnet_MakeCallback_GameAccountExternalLinkFlow BoundCallback;
typedef JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport JobHandle;

static inline SessionExternalAuthRequest* makeRequest(
    Session* const& session, const SteamExternalAuthInfo& info, const char* const& applicationId,
    const unsigned& provider, const unsigned& language, const BoundCallback& callback) {
    return new (bnet_impl_Memory_s_allocator(sizeof(SessionExternalAuthRequest)))
        SessionExternalAuthRequest(session, info, applicationId, provider, language, callback);
}

// src: RTTI bnet::GameAccountExternalLinkFlow
GameAccountExternalLinkFlow::GameAccountExternalLinkFlow(
    Session* session, Credentials* credentials, const SteamExternalAuthInfo &info, const char* applicationId, unsigned provider,
    void* observer, void* context, void* completion)
    : bnet_AuthenticationFlow_ctor_(session, credentials, provider, observer, context, completion) {
    observerMethods = bnet_GameAccountExternalLinkFlow_vftable;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        bnet_detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(makeRequest(
                session, info, applicationId, provider,
                bnet_GlobalInfo_GetLanguage(session), BoundCallback(this, &GameAccountExternalLinkFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
            JobOptions())));
    }
}
}
