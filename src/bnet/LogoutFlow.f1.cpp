// Functions of bnet/LogoutFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142615090
namespace ns_bnet_LogoutFlow_PushLogoutSteps {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
namespace bnet {
struct FixedString512 {
    size_t capacity, length;
    char text[512];
    FixedString512() : length(0) { text[0] = 0; }
    void clear() {
        length = 0;
        text[0] = 0;
    }
    void appendAndClear(FixedString512 &, size_t);
};
struct HttpResponseInfo {
    __int64 status;
    FixedString512 headers, message;
    HttpResponseInfo() : status(-1) {}
    void moveFrom(HttpResponseInfo &other) {
        size_t headerLength = other.headers.length;
        status = other.status;
        headers.clear();
        headers.appendAndClear(other.headers, headerLength);
        message.clear();
        message.appendAndClear(other.message, other.message.length);
    }
};
class LogoutCallback {
  public:
    virtual ~LogoutCallback() {}
    char callbackState[0x10];
    unsigned __int64 error;
    HttpResponseInfo info;
};
class LogoutFlow;
struct Completion {
    LogoutFlow *flow;
};
struct WrappedCallback : LogoutCallback {
    Completion completion;
};
struct Account {
    char sessionState[0x590];
    size_t tokenLength;
};
class Session {
  public:
    Account *account;
};
class RequestContext;
class bnet_SessionLogoutRequest_ctor_ {
  public:
    char requestState[0x22668];
    bnet_SessionLogoutRequest_ctor_(const Session &, const RequestContext *, unsigned, const char *,
                                       const LogoutCallback &);
};
struct OwnedRequest {
    void *job;
    void (*destroy)(void *);
    ~OwnedRequest() {
        if (destroy)
            destroy(job);
        job = 0;
    }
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
struct JobHandle {
    void *job;
    void (*destroy)(void *);
    JobHandle(OwnedJob &&rhs) : job(rhs.job), destroy(rhs.destroy) {
        rhs.job = 0;
        rhs.destroy = 0;
    }
};
struct JobCollection {
    virtual void Add(JobHandle &&) = 0;
};
struct Platform {
    virtual bool supports(unsigned capability) const = 0;
};
struct ServiceInfo {
    char info[0x1f8];
    char applicationId[1];
    const char *GetApplicationId() const { return applicationId; }
};
class LogoutFlow {
  public:
    char jobState[0x18];
    struct Queue : JobCollection {
        virtual void Add(JobHandle &&);
    } jobs;
    char flowState[0x148 - 0x20];
    LogoutCallback *callback;
    char progressState[0x10];
    int completed;
    float progressPerJob;
    long pending;
    void PushLogoutSteps(const Session &, const RequestContext *, const Platform &);
};
} // namespace bnet
using namespace bnet;
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString512 *, const char *, size_t);
inline void FixedString512::appendAndClear(FixedString512 &source, size_t count) {
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, source.text, count);
    source.clear();
}
extern const float real_3f800000;
extern ServiceInfo *bnet_GlobalInfo_GetProduct(const RequestContext *);
extern unsigned bnet_GetCurrentPlatform();
extern WrappedCallback bnet_MakeCallback_lambda_52f20290(const Completion &);
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_SessionLogoutRequest_ctor_ *);
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern const char *bnet_User_GetId(const Session &);
extern void *bnet_g_bnet;
extern void bnet_InternalBNet_ClearUserBUID(void *, const char *);

static inline bnet_SessionLogoutRequest_ctor_ *
MakeLogoutRequest(const Session &session, const RequestContext *const &context,
                  const unsigned &environment, const char *const &applicationId,
                  const LogoutCallback &onLogout) {
    return new (bnet_impl_Memory_s_allocator(sizeof(bnet_SessionLogoutRequest_ctor_)))
        bnet_SessionLogoutRequest_ctor_(session, context, environment, applicationId, onLogout);
}
// src: RTTI bnet::LogoutFlow
void LogoutFlow::PushLogoutSteps(const Session &session, const RequestContext *context,
                               const Platform &platform) {
    completed = 0;
    unsigned jobCount = 0;
    Account *account = session.account;
    if (platform.supports(2) && account->tokenLength > 0) {
        Completion completion = {this};
        const char *applicationId = bnet_GlobalInfo_GetProduct(context)->GetApplicationId();
        unsigned environment = bnet_GetCurrentPlatform();
        jobs.Add(JobHandle(
            bnet_TransportFactory_Create(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MakeLogoutRequest(session, context, environment, applicationId,
                                                          bnet_MakeCallback_lambda_52f20290(completion))),
                          JobOptions())));
        ++jobCount;
    }
    bnet_InternalBNet_ClearUserBUID(bnet_g_bnet, bnet_User_GetId(session));
    if (jobCount == 0) {
        callback->error = 0;
        HttpResponseInfo info;
        callback->info.moveFrom(info);
    } else {
        progressPerJob = real_3f800000 / static_cast<int>(jobCount);
    }
    _InterlockedExchange(&pending, jobCount);
}
}   // namespace ns_bnet_LogoutFlow_PushLogoutSteps
