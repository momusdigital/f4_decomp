// Functions of bnet/AcceptLegalDocumentsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14264c850
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char* bnet_AcceptLegalDocumentsRequest_ENDPOINT;

// src: the fixed string the URL builders return (a large local buffer with a heap fallback)
class DynFixedString {
public:
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return limit == first ? local : first; }
    ~DynFixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
DynFixedString BuildNumericSegmentPath(const char*, int);
struct CbBase;
namespace bnet {
class HttpResponseInfo;
template<class Value,class Info> class Callback;
template<class C> class HttpRequest {
public:
    HttpRequest(unsigned method, const void* service, const void* url, unsigned option,
                const CbBase& cb, bool flag);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddUserToken_User(const void*);
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<bool,HttpResponseInfo> > RequestBase;
class AcceptLegalDocumentsRequest : public RequestBase {
public:
    AcceptLegalDocumentsRequest(const void* documents, const char* service, unsigned version, const CbBase& cb);
};
// src: the derived vtable, HTTP request base and the bound URL builder.
AcceptLegalDocumentsRequest::AcceptLegalDocumentsRequest(const void* documents, const char* service, unsigned version, const CbBase& cb)
    : RequestBase(1, service, BuildNumericSegmentPath(bnet_AcceptLegalDocumentsRequest_ENDPOINT,version).Data(),1,cb,false) {
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken_User(documents);
}
}
