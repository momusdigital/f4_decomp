// Functions of bnet/ResumeFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <intrin.h>

// @f4 0x142600110
namespace ns_bnet_ResumeFlow_LogResume {
namespace bnet {
    enum BNetError : int;
    namespace _impl {
        class AsyncOperation;
        template<class Operation, class Error> class Observable;
        template<class T> class Observer {
        public:
            ~Observer() { Release(); }
            void Release();
        private:
            void* fields[4];
        };
    }
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
typedef bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > OperationObserver;

struct RequestContext;
struct RequestCapture {
    RequestContext* context;
    explicit RequestCapture(RequestContext* ctx) : context(ctx) {}
};

struct ResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct PlainResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct ServiceState {
    unsigned char beforeHandle[0x5a0];
    void* handle;
    unsigned char beforeFlag[0x634 - 0x5a8];
    bool flag;
};

struct ServiceHandle {
    void* value;
};
struct Services {
    const ServiceState& bnet_GlobalInfo_GetProduct();
    ServiceHandle bnet_GlobalInfo_GetSuspendTimePoint();
};
ResponseCallback bnet_MakeCallback_lambda_4a6a5efa(const RequestCapture&);
PlainResponseCallback bnet_MakeCallback_lambda_934f5db8(const RequestCapture&);
OperationObserver bnet_EventLog_LogDelayedGameStopEvent(unsigned int, void*, const bnet::BaseCallback&);
OperationObserver bnet_EventLog_LogGameStartEvent(unsigned int, const bnet::BaseCallback&);

int bnet_ResumeFlow_LogResume(RequestContext* context, Services* services)
{
    if (!services->bnet_GlobalInfo_GetProduct().flag && services->bnet_GlobalInfo_GetProduct().handle)
        return 0;
    bnet_EventLog_LogDelayedGameStopEvent(2, services->bnet_GlobalInfo_GetSuspendTimePoint().value, bnet_MakeCallback_lambda_4a6a5efa(RequestCapture(context)));
    bnet_EventLog_LogGameStartEvent(2, bnet_MakeCallback_lambda_934f5db8(RequestCapture(context)));
    return 2;
}
}   // namespace ns_bnet_ResumeFlow_LogResume

// @f4 0x142600390
namespace ns_bnet_ResumeFlow_PushResumeSteps {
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
class HttpResponseInfo {
public:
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
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void bnet_SessionAuthResult_dtor(SessionAuthResult*);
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

struct Flow;
struct Session;
struct Account {
    std::shared_ptr<Session> bnet_UserProcessor_GetUser();
};
struct AuthCapture {
    Flow* flow;
    Account* account;
    Session* session;
};
struct BoundCallback : AuthCallback {
    AuthCapture capture;
};
extern BoundCallback MakeCallback(const AuthCapture&);
struct OperationObserver {
    char state[32];
    ~OperationObserver();
};
extern void bnet_impl_Observer_Release(OperationObserver*);
inline OperationObserver::~OperationObserver() { bnet_impl_Observer_Release(this); }
extern OperationObserver bnet_Session_Resume(Session*, const AuthCallback&);
typedef std::shared_ptr<Account> AccountPtr;
struct AccountList {
    AccountPtr* first;
    AccountPtr* limit;
    size_t capacity, count;
    AccountPtr local[1];
    AccountPtr* begin() { return first != limit ? first : local; }
    AccountPtr* end() { return first != limit ? first + count : local + count; }
};
struct AccountCollection {
    char header[32];
    AccountList accounts;
};
struct RequestContext;
extern AccountCollection* bnet_GlobalInfo_GetUserQueue(RequestContext*);
struct Service {
    char serviceState[0x1a5cc];
    volatile long authState;
    char authData[0x1c7c0 - 0x1a5d0];
    volatile long progress;
};
extern Service* bnet_g_bnet;
extern const float real_3f800000;
struct ResultCallback {
    char state[0x18];
    unsigned __int64 error;
    HttpResponseInfo info;
};
struct Flow {
    char flowData[0x148];
    ResultCallback* callback;
    char progressData[0x10];
    int completed;
    float progressPerJob;
    long pending;
    int bnet_ResumeFlow_LogResume();
    void bnet_ResumeFlow_PushResumeSteps(RequestContext*);
};
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString512*, const char*, size_t);
inline void FixedString512::appendAndClear(FixedString512& source, size_t count) {
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, source.text, count);
    source.clear();
}
// src: authentication session callbacks and per-job progress
void Flow::bnet_ResumeFlow_PushResumeSteps(RequestContext* context) {
    completed = 0;
    int jobCount = bnet_ResumeFlow_LogResume();
    _InterlockedExchange(&bnet_g_bnet->progress, 0);
    AccountList& accounts = bnet_GlobalInfo_GetUserQueue(context)->accounts;
    for (AccountPtr* current = accounts.begin(), *end = accounts.end(); current != end; ++current) {
        Account* account = current->get();
        std::shared_ptr<Session> session = account->bnet_UserProcessor_GetUser();
        if (session && !_InterlockedOr(&bnet_g_bnet->authState, 0)) {
            Session* activeSession = session.get();
            AuthCapture capture = {this, account, activeSession};
            bnet_Session_Resume(activeSession, MakeCallback(capture));
        }
        ++jobCount;
    }
    if (jobCount == 0) {
        callback->error = 0;
        HttpResponseInfo info;
        callback->info.moveFrom(info);
    } else {
        progressPerJob = real_3f800000 / jobCount;
    }
    _InterlockedExchange(&pending, jobCount);
}
}
}   // namespace ns_bnet_ResumeFlow_PushResumeSteps
