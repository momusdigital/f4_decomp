// Functions of bnet/CdpAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <intrin.h>

// @f4 0x1426dc3b0
struct CbBase;
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
    void bnet_impl_JsonBuilder_ObjectEnd();
};
extern const char* bnet_CdpAuthenticationRequest_ENDPOINT;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class CdpAuthenticationResult;
typedef UniquePtr<CdpAuthenticationResult> CdpAuthenticationResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();

};
typedef HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > CdpAuthenticationResultRequestBase;
class CdpAuthenticationRequest : public CdpAuthenticationResultRequestBase {
public:
    CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase& callback);
private:
    unsigned char storage[0x215d8 - sizeof(CdpAuthenticationResultRequestBase)];
    RequestBodyWriter writer;
    void bnet_CdpUtil_AddCommonHeaders(const void* service, unsigned mode);
};

// src: bnet::CdpAuthenticationRequest RTTI and the bound HTTP base constructor.
CdpAuthenticationRequest::CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase& callback)
    : CdpAuthenticationResultRequestBase(5, service, bnet_CdpAuthenticationRequest_ENDPOINT, 1, callback, false)
{
    bnet_CdpUtil_AddCommonHeaders(service, mode);
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("access_token", token);
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
}

// @f4 0x1426dc4f0
namespace ns_bnet_CdpAuthenticationRequest_dtor {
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
}   // namespace ns_bnet_CdpAuthenticationRequest_dtor
