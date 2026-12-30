// Functions of bnet/TwitchAccountInfoRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14265e100
namespace bnet {
template<class T> class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);
    UniquePtr() : ptr(0), deleter(0) {}
    UniquePtr(UniquePtr& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = 0;
        other.deleter = 0;
    }
    ~UniquePtr() { if (deleter) deleter(ptr); }
    void take(UniquePtr&& other) {
        exchange(other);
        if (other.deleter) other.deleter(other.ptr);
        other.ptr = 0;
    }
    void exchange(UniquePtr& other) {
        void (*oldDeleter)(T*) = deleter;
        deleter = other.deleter;
        other.deleter = oldDeleter;
        T* old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
};
class TwitchAccountInfoResult;
class BaseCallback {
public:
    char header[16];
    bool hasAccount;
    UniquePtr<TwitchAccountInfoResult> account;
    unsigned __int64 status;
    void SetAccount(UniquePtr<TwitchAccountInfoResult>&& owned) {
        hasAccount = true;
        account.exchange(owned);
        if (owned.deleter) owned.deleter(owned.ptr);
        owned.ptr = 0;
    }
};
}
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
namespace bnet {
class TwitchAccountInfoResult {
    char accountInfo[0x130];
public:

    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult>);
};
}
using bnet::TwitchAccountInfoResult;
using bnet::UniquePtr;
typedef UniquePtr<TwitchAccountInfoResult> AccountPtr;
typedef unsigned __int64 ServiceStatus;
struct ErrorMessage {
    size_t capacity, length;
    char text[512];
    ErrorMessage() : length(0) { text[0] = 0; }
};
struct HttpResponse {
    unsigned state, code;
};
typedef bnet::BaseCallback ServiceReply;
class HttpRequest {
public:
    virtual void Release();
    virtual void Begin();
    virtual void Send();
    virtual void Complete();
    virtual UniquePtr<ServiceReply> Error(ServiceStatus);
    virtual void Cancel();
    virtual void SetErrorText(const char*);
    char requestStorage[0x22640];
    UniquePtr<ServiceReply> response;
    UniquePtr<ServiceReply> bnet_TwitchAccountInfoRequest_ApplyResponse(HttpResponse*);
};
extern void bnet_HttpRequest_SetResponseInfo_TwitchAccountInfoResult(HttpRequest*, HttpResponse*);
extern unsigned bnet_HttpResponse_GetCode(HttpResponse*);
extern ServiceStatus bnet_StatusCodeToUslError(unsigned, unsigned);
extern bool bnet_HttpResponse_HasError(HttpResponse*);
extern void* bnet_HttpResponse_GetData(HttpResponse*);
extern AccountPtr bnet_TwitchConverter_CreateTwitchAccountData(void*, ServiceStatus&, ErrorMessage&);
extern AccountPtr bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(TwitchAccountInfoResult*);

UniquePtr<ServiceReply> HttpRequest::bnet_TwitchAccountInfoRequest_ApplyResponse(HttpResponse* http) {
    bnet_HttpRequest_SetResponseInfo_TwitchAccountInfoResult(this, http);
    const unsigned code = http->code;
    ServiceStatus status = bnet_StatusCodeToUslError(code, bnet_HttpResponse_GetCode(http));
    if (bnet_HttpResponse_HasError(http))
        return Error(status);
    AccountPtr parsed;
    ErrorMessage message;
    ServiceStatus parseError;
    parsed.take(bnet_TwitchConverter_CreateTwitchAccountData(bnet_HttpResponse_GetData(http), parseError, message));
    if (parseError) {
        SetErrorText(message.text);
        return Error(parseError);
    }
    response.ptr->SetAccount(bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(
        ::new (bnet_impl_Memory_s_allocator(sizeof(TwitchAccountInfoResult))) TwitchAccountInfoResult(parsed)));
    response.ptr->status = status;
    return response;
}
