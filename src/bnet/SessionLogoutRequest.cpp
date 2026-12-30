// Functions of bnet/SessionLogoutRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>

// @f4 0x1426972a0
namespace ns_bnet_SessionLogoutRequest_ctor {
namespace bnet
{
class Session;
class RequestContext;
class LogoutCallback;
struct RequestBody
{
    void* builderState;
};

enum HttpMethod
{
    kPost = 2,
};

// src: RTTI BaseHttpRequest. The request state preceding the body is opaque here.
class BaseHttpRequest_bnet_HttpRequest_ctor_bnet_std
{
public:
    BaseHttpRequest_bnet_HttpRequest_ctor_bnet_std(HttpMethod method, const RequestContext* context, const char* path,
        unsigned int version, const LogoutCallback& callback, bool useDefaultCredentials);
    virtual ~BaseHttpRequest_bnet_HttpRequest_ctor_bnet_std();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
};

class SessionLogoutRequest;

// src: "/logout" and "session_token".
const char* bnet_User_GetSessionId(const Session& session);
void bnet_BaseHttpRequest_AddBNETKey(SessionLogoutRequest* request);
void bnet_BaseHttpRequest_AddPlatform(SessionLogoutRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(SessionLogoutRequest* request);
void bnet_BaseHttpRequest_AddContentType(SessionLogoutRequest* request, const char* contentType);
void bnet_impl_JsonBuilder_ObjectBegin(RequestBody* body);
void bnet_impl_JsonBuilder_AddKeyValue_char(RequestBody* body, const char* key, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(RequestBody* body);

// src: RTTI SessionLogoutRequest.
class SessionLogoutRequest : public BaseHttpRequest_bnet_HttpRequest_ctor_bnet_std
{
public:
    SessionLogoutRequest(const Session& session, const RequestContext* context,
        const char* service, const char* clientId, const LogoutCallback& callback);
    virtual ~SessionLogoutRequest();

private:
    RequestBody body;
};

// src: RTTI SessionLogoutRequest and the "/logout" endpoint.
SessionLogoutRequest::SessionLogoutRequest(const Session& session, const RequestContext* context,
    const char*, const char* clientId, const LogoutCallback& callback)
    : BaseHttpRequest_bnet_HttpRequest_ctor_bnet_std(kPost, context, "/logout", 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddPlatform(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    bnet_impl_JsonBuilder_ObjectBegin(&body);
    const char* token = bnet_User_GetSessionId(session);
    bnet_impl_JsonBuilder_AddKeyValue_char(&body, "session_token", token);
    if (clientId && *clientId) {
        bnet_impl_JsonBuilder_AddKeyValue_char(&body, "client_id", clientId);
    }
    bnet_impl_JsonBuilder_ObjectEnd(&body);
}
}
}   // namespace ns_bnet_SessionLogoutRequest_ctor

// @f4 0x142697390
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x142697470
namespace ns_bnet_SessionLogoutRequest_ApplyResponse {
// bnet::SessionLogoutRequest::ApplyResponse  src: PDB 1.10.155 0x142697470

namespace bnet {

class HttpResponse;
class BaseCallback;

template <class T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(0) {}
    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr) { other.m_ptr = 0; }
    ~UniquePtr() {}
    UniquePtr& operator=(UniquePtr&& other)
    {
        m_ptr = other.m_ptr;
        other.m_ptr = 0;
        return *this;
    }

    T* m_ptr;
};

class HttpResponse {
public:
    uint8_t m_unknown00[4];
    int m_result;          // +0x04
};

// The callback object's error word sits at +0x18; the rest of its layout is not modelled here.
class BaseCallback {
public:
    virtual ~BaseCallback();

    uint8_t m_unknown08[8];
    uint8_t m_unknown10[8];
    int64_t m_error;       // +0x18
};

template <class T>
class Callback : public BaseCallback {
};

class SessionLogoutRequest {
public:
    virtual UniquePtr<BaseCallback> ApplyResponse(HttpResponse&& response, int extra);
};

}  // namespace bnet

// The request's base-class helpers and the pointer factory, bound by their addresses.
void bnet_HttpRequest_SetResponseInfo_bnet_std(void* self, const bnet::HttpResponse& response,
                   const bnet::HttpResponse& a3, int a4, int flag);
int bnet_HttpResponse_GetCode(const bnet::HttpResponse& response);             // HttpResponse::GetCode
int64_t bnet_StatusCodeToUslError(int result, int statusCode);                  // StatusCodeToUslError
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(bnet::UniquePtr<bnet::Callback<int> >&& callback);  // UniquePtrFactory::StaticCast

bnet::UniquePtr<bnet::BaseCallback> bnet::SessionLogoutRequest::ApplyResponse(HttpResponse&& response, int extra)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(this, response, response, extra, 0);

    const int result = response.m_result;
    const int statusCode = bnet_HttpResponse_GetCode(response);
    const int64_t error = bnet_StatusCodeToUslError(result, statusCode);

    bnet::UniquePtr<bnet::Callback<int> >& callback =
        *reinterpret_cast<bnet::UniquePtr<bnet::Callback<int> >*>(reinterpret_cast<uint8_t*>(this) + 0x22648);
    callback.m_ptr->m_error = error;

    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(static_cast<bnet::UniquePtr<bnet::Callback<int> >&&>(callback));
}
}   // namespace ns_bnet_SessionLogoutRequest_ApplyResponse
