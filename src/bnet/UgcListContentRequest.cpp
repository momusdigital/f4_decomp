// Functions of bnet/UgcListContentRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>

// @f4 0x14262e570
struct CbBase;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef _impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > UgcContentList;
typedef UniquePtr<UgcContentList> UgcContentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void* options, bool enabled);
    void bnet_BaseHttpRequest_AddLanguage();
};
typedef HttpRequest<Callback<UgcContentResultType,HttpResponseInfo> > UgcListContentRequestBase;
class UgcListContentRequest : public UgcListContentRequestBase {
public:
    UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase& callback);
};

// src: RTTI for bnet::UgcListContentRequest and the bound HTTP base constructor.
UgcListContentRequest::UgcListContentRequest(const void* options, const void* service, const void* url, const CbBase& callback)
    : UgcListContentRequestBase(6, service, url, 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(options, true);
    bnet_BaseHttpRequest_AddLanguage();
}
}

// @f4 0x14262e660
namespace ns_bnet_UgcListContentRequest_dtor {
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
}   // namespace ns_bnet_UgcListContentRequest_dtor
