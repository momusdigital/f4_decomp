// Functions of bnet/VCCS/Catalog/GetItemRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x14268b640
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char {
struct CbBase;

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        Optional() : m_hasData(false) {}

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                bnet_impl_detail_ToValue_ctor_helper(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and a two-byte optional left empty.
    PathString bnet_VCCS_Catalog_BuildUrl_char(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddVCCSLanguage();

        uint8_t m_requestState[0x22660];
    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId,
                               const CbBase& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, const CbBase& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, bnet_VCCS_Catalog_BuildUrl_char(arCatalog, auiItemId, Optional<bool>()).CStr(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char

// @f4 0x14268b730
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT {
struct CbBase;

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        explicit Optional(const T& value) : m_hasData(true) { m_data = value; }

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                bnet_impl_detail_ToValue_ctor_helper(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and an optional inclusion flag.
    PathString bnet_VCCS_Catalog_BuildUrl_char(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddVCCSLanguage();


    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId, bool includeDetails,
                               const CbBase& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, bool includeDetails, const CbBase& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, bnet_VCCS_Catalog_BuildUrl_char(arCatalog, auiItemId, Optional<bool>(includeDetails)).CStr(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT

// @f4 0x14268b830
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                   const CbBase& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                               const CbBase& callback)
    : ItemHttpRequest(10, context, bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char(externalId, catalogId, OptionalFulfillments()).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_char_CatalogId

// @f4 0x14268b920
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_CatalogId_IncludeFulfillmentsT {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
    explicit OptionalFulfillments(bool include) {
        present = true;
        value = include;
    }
};

CatalogUrl bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                   const CbBase& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                               const CbBase& callback)
    : ItemHttpRequest(10, context, bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char(externalId, catalogId, OptionalFulfillments(includeFulfillments)).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_CatalogId_IncludeFulfillmentsT

// @f4 0x14268ba20
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl bnet_VCCS_Catalog_BuildUrl(unsigned itemId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, unsigned itemId,
                   const CbBase& callback);
    virtual ~GetItemRequest();
};

void bnet_BaseHttpRequest_AddBNETKey(GetItemRequest*);
void bnet_BaseHttpRequest_AddFingerprint(GetItemRequest*);
void bnet_BaseHttpRequest_AddVCCSLanguage(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, unsigned itemId,
                               const CbBase& callback)
    : ItemHttpRequest(10, context, bnet_VCCS_Catalog_BuildUrl(itemId, OptionalFulfillments()).text(),
                      0, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
} }
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId

// @f4 0x14268bb00
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT {
struct CbBase;
struct RequestOptions;

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

// what bnet_VCCS_Catalog_BuildUrl is given besides the item count (only what this function needs)
struct ItemRequestFlags
{
    ItemRequestFlags(bool abFlag, bool abEnabled) { bEnabled = abEnabled; bFlag = abFlag; }

    bool bFlag;       // 0x00
    bool bEnabled;    // 0x01
};

Request bnet_VCCS_Catalog_BuildUrl(unsigned int auiCount, const ItemRequestFlags& arFlags);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

template <class T>
class UniquePtr;

namespace CCS {
namespace Catalog {
class Item;
}
}

namespace VCCS {
namespace Catalog {

class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
{
public:
    GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase& arCallback);

    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddVCCSLanguage();
};

// src: RTTI 0x14268bb00 (vftable ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@; base ctor from its decorated name)
GetItemRequest::GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(10, apContext, bnet_VCCS_Catalog_BuildUrl(auiCount, ItemRequestFlags(abFlag, true)).c_str(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddVCCSLanguage();
}

}
}

}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId_IncludeFulfillmentsT

// @f4 0x14268c630
namespace ns_bnet_VCCS_Catalog_GetItemRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetPayload {
    uint8_t raw[0x4bd8];
};

struct BNetScopedData {
    BNetPayload* ptr;
    void (*deleter)(void*);

    BNetScopedData(BNetPayload* p);
    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData data;
    uint64_t statusCode;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo_Catalog(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToVCCSError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item(BNetScopedData* self, void* ptr) throw(...);
void bnet_VCCS_Catalog_Converter_ConvertItem(void* node, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Catalog_Item(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
void* bnet_VCCS_Catalog_Item_ctor(void* mem);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Catalog_Item(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item(this, p);
}

static inline BNetPayload* AllocPayload() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetPayload));
    if (mem) {
        mem = bnet_VCCS_Catalog_Item_ctor(mem);
    }
    return static_cast<BNetPayload*>(mem);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_Catalog(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToVCCSError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData holder(AllocPayload());
    uint64_t parseErr;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload* payload = holder.ptr;
    bnet_VCCS_Catalog_Converter_ConvertItem(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result->statusCode = errCode;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_ApplyResponse
