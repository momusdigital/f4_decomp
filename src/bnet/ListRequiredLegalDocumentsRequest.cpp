// Functions of bnet/ListRequiredLegalDocumentsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>

// @f4 0x1426bb720
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;

namespace bnet {

struct Buf_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo
{
    Buf_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo(void* a, void* g, void* p4, int p3);
    ~Buf_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo() throw()
    {
        if (p) {
            bnet_impl_detail_ToValue_ctor_helper(p);
            p = 0;
            q = 0;
            r = 0;
        }
    }
    const char* Text() const
    {
        const char* t = (const char*)p;
        if (r == t)
            t = inlineStorage;
        return t;
    }
    void* p;
    void* q;
    void* r;
    void* pad18;
    char inlineStorage[0xfb0];
};

struct HttpRequestBase_bnet_HttpRequest_ctor_LegalDocument
{
    HttpRequestBase_bnet_HttpRequest_ctor_LegalDocument(int kind, void* a, const char* b, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_bnet_HttpRequest_ctor_LegalDocument();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);

// src: PC_PDB_2019 (vtable ??_7ListRequiredLegalDocumentsRequest@bnet@@6B@)
struct ListRequiredLegalDocumentsRequest : HttpRequestBase_bnet_HttpRequest_ctor_LegalDocument
{
    ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra);
    virtual void v0();
};

ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(void* a, int p3, void* p4, void* extra)
    : HttpRequestBase_bnet_HttpRequest_ctor_LegalDocument(1, a, Buf_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo(a, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, p4, p3).Text(), 0, extra, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor

// @f4 0x1426bb800
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_Language_Legal_DocumentFormat {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_Legal(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_Legal(bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, text, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_Language_Legal_DocumentFormat

// @f4 0x1426bb900
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_Language {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_Language

// @f4 0x1426bb9f0
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo(const void*, const char*, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User(options);
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User

// @f4 0x1426bbaf0
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User_Legal_DocumentFormat {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_Legal(const char*, unsigned, unsigned, const char*, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_Legal(bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, text, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User(options);
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User_Legal_DocumentFormat

// @f4 0x1426bbc00
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User_Language {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(const void*, const char*, unsigned, unsigned, unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User(options);
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_User_Language

// @f4 0x1426bbd10
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_char {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
extern const char* bnet_ListRequiredLegalDocumentsRequest_ENDPOINT;
RequestString bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(const void*, const char*, unsigned, unsigned, unsigned);
extern const char str_X_Access_Token[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class LegalDocument;
typedef _impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > LegalDocumentList;
typedef UniquePtr<LegalDocumentList> LegalDocumentResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<LegalDocumentResultType,HttpResponseInfo> > ListRequiredLegalDocumentsRequestBase;
class ListRequiredLegalDocumentsRequest : public ListRequiredLegalDocumentsRequestBase {
public:
    ListRequiredLegalDocumentsRequest(const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const void* options, const void* service, unsigned code, const char* text, unsigned selector, unsigned platform, const CbBase& callback);
    ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback);
private:
    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char*, const char* const*);
};

// src: RTTI for bnet::ListRequiredLegalDocumentsRequest and the bound HTTP base constructor.
ListRequiredLegalDocumentsRequest::ListRequiredLegalDocumentsRequest(const char* value, const void* service, unsigned code, unsigned selector, unsigned platform, const CbBase& callback)
    : ListRequiredLegalDocumentsRequestBase(1, service, bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(service, bnet_ListRequiredLegalDocumentsRequest_ENDPOINT, platform, code, selector).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(str_X_Access_Token, &value);
}
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ctor_char

// @f4 0x1426bc0c0
namespace ns_bnet_ListRequiredLegalDocumentsRequest_ApplyResponse {
extern const char str_items[];  // The shared items key.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
namespace bnet {
class ElementNode;
template<class T> class UniquePtr;
class BaseCallback;
namespace _impl {
template<class T> class StdAllocator {};
template<class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
    T* first;
    T* last;
    T* limit;
    size_t count;
    unsigned char local[sizeof(T) * Capacity];

    FixedVector() : first(0), last(0), limit(0), count(0) {}
    void Clear() {
        if (first != last)
            last = first;
        count = 0;
    }
    ~FixedVector() {
        Clear();
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
}
class ElementNode {
public:
    enum ErrorCode { Success };
    template<class V> ErrorCode GetElementNodeArray(const char*, V&) const;
};
}
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1,
    bnet::_impl::StdAllocator<const bnet::ElementNode*> > ItemNodes;
struct ErrorText {
    size_t capacity, length;
    char text[512];
    ErrorText() : length(0) { text[0] = 0; }
};
struct OwnedItems {
    void* data;
    void (*release)(void*);
    OwnedItems() : data(0), release(0) {}
    ~OwnedItems() { if (release) release(data); }
    OwnedItems& operator=(OwnedItems&& other) {
        void (*oldRelease)(void*) = release;
        release = other.release;
        other.release = oldRelease;
        void* oldData = data;
        data = other.data;
        other.data = oldData;
        if (oldRelease)
            oldRelease(oldData);
        other.data = 0;
        return *this;
    }
};
struct ResponseData {
    char responseHeader[0x10];
    bool completed;
    OwnedItems items;
    const void* status;
};
namespace bnet {
template<> class UniquePtr<BaseCallback> {
public:
    ResponseData* data;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}
typedef bnet::UniquePtr<bnet::BaseCallback> RequestResult;
extern RequestResult* bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(RequestResult*, const RequestResult*);
inline bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(const bnet::UniquePtr<bnet::BaseCallback>& other) { bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(this, &other); }
struct HttpResp {
    unsigned transport;
    unsigned status;
};
extern unsigned bnet_HttpResponse_GetCode(const HttpResp*);
extern const void* bnet_StatusCodeToUslError(unsigned, unsigned);
extern bool bnet_HttpResponse_HasError(const HttpResp*);
extern const bnet::ElementNode* bnet_HttpResponse_GetData(const HttpResp*);
extern OwnedItems bnet_LegalConverter_CreateLegalDocs(ItemNodes&, const void*&, ErrorText&);
class ReqHandler {
public:
    virtual ~ReqHandler();
    virtual void Start();
    virtual void Cancel();
    virtual void Complete();
    virtual RequestResult Error(const void* status);
    virtual void Prepare();
    virtual void LogError(const char*);
    void OnHttpError(HttpResp*);
    RequestResult bnet_ListRequiredLegalDocumentsRequest_ApplyResponse(HttpResp* response);

    char requestState[0x22640];
    RequestResult result;
};

// src: request handler for an items response
RequestResult ReqHandler::bnet_ListRequiredLegalDocumentsRequest_ApplyResponse(HttpResp* response)
{
    OnHttpError(response);
    unsigned status = response->status;
    const void* error = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(response));
    if (bnet_HttpResponse_HasError(response))
        return Error(error);
    OwnedItems items;
    ItemNodes nodes;
    if (bnet_HttpResponse_GetData(response)->GetElementNodeArray(str_items, nodes) == bnet::ElementNode::Success) {
        const void* parseError = 0;
        ErrorText message;
        items = bnet_LegalConverter_CreateLegalDocs(nodes, parseError, message);
        if (parseError) {
            LogError(message.text);
            return Error(parseError);
        }
    }
    result.data->status = error;
    ResponseData* data = result.data;
    data->completed = true;
    data->items = std::move(items);
    return result;
}
}   // namespace ns_bnet_ListRequiredLegalDocumentsRequest_ApplyResponse
