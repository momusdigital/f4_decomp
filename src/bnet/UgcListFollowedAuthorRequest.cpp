// Functions of bnet/UgcListFollowedAuthorRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1426374b0
struct CbBase;
extern const char* bnet_UgcListFollowedAuthorRequest_ENDPOINT;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcAuthor;
typedef _impl::FixedVector<UgcAuthor, 20, true, _impl::StdAllocator<UgcAuthor> > UgcAuthorList;
typedef UniquePtr<UgcAuthorList> UgcAuthorResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > UgcListFollowedAuthorRequestBase;
class UgcListFollowedAuthorRequest : public UgcListFollowedAuthorRequestBase {
public:
    UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase& callback);
};

// src: RTTI for bnet::UgcListFollowedAuthorRequest and the bound HTTP base constructor.
UgcListFollowedAuthorRequest::UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase& callback)
    : UgcListFollowedAuthorRequestBase(6, service, bnet_UgcListFollowedAuthorRequest_ENDPOINT, 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(options, true);
}
}

// @f4 0x142637690
namespace ns_bnet_UgcListFollowedAuthorRequest_dtor {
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
}   // namespace ns_bnet_UgcListFollowedAuthorRequest_dtor
