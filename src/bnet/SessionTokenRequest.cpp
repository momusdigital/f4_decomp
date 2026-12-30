// Functions of bnet/SessionTokenRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9c00
struct Member_1426b9c00 {
    ~Member_1426b9c00();   // 0x14260c2a0
};

struct Base_1426b9c00 {
    virtual ~Base_1426b9c00();   // 0x14260c030
};

struct HttpRequest_1426b9c00 : public Base_1426b9c00 {
    char unk08[0x215d0];
    Member_1426b9c00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9c00();
};

// src: PDB 1.10.155
HttpRequest_1426b9c00::~HttpRequest_1426b9c00() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x1426d9f70

struct CbBase;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionAuthResult;
typedef SessionAuthResult SessionAuthResultResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
};
typedef HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > SessionTokenRequestBase;
class SessionTokenRequest : public SessionTokenRequestBase {
public:
    SessionTokenRequest(const void* service, const void* url, const CbBase& callback);
private:
    unsigned char storage[0x22668 - sizeof(SessionTokenRequestBase)];
    bool flag;
};

// src: RTTI for bnet::SessionTokenRequest and the bound HTTP base constructor.
SessionTokenRequest::SessionTokenRequest(const void* service, const void* url, const CbBase& callback)
    : SessionTokenRequestBase(2, service, url, 1, callback, false), flag(false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
}
}
