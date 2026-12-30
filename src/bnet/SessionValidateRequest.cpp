// Functions of bnet/SessionValidateRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x14265f520
struct CbBase;
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
    void bnet_impl_JsonBuilder_ObjectEnd();
};
extern const char* bnet_ENDPOINT_8;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionValidateResult;
typedef UniquePtr<SessionValidateResult> SessionValidateResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
};
typedef HttpRequest<Callback<SessionValidateResultCallbackValue,HttpResponseInfo> > SessionValidateResultRequestBase;
class SessionValidateRequest : public SessionValidateResultRequestBase {
public:
    SessionValidateRequest(const char* token, const void* service, const CbBase& callback);
private:
    unsigned char storage[0x215d8 - sizeof(SessionValidateResultRequestBase)];
    RequestBodyWriter writer;
};

// src: bnet::SessionValidateRequest RTTI and the bound HTTP base constructor.
SessionValidateRequest::SessionValidateRequest(const char* token, const void* service, const CbBase& callback)
    : SessionValidateResultRequestBase(2, service, bnet_ENDPOINT_8, 1, callback, false)
{
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("session_token", token);
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
}

// @f4 0x14265f820
namespace ns_bnet_SessionValidateRequest_dtor {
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
}   // namespace ns_bnet_SessionValidateRequest_dtor
