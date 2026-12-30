// Functions of bnet/VCCS/Catalog/ListItemsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <type_traits>
#include <new>

// @f4 0x14268f0e0
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_char {
namespace bnet
{
class HttpResponseInfo;
template <class Result, class ResponseInfo>
class Callback;

namespace CCS
{
namespace Catalog
{
class ListItemsResult;
}
}

namespace VCCS
{
namespace Catalog
{
// src: reasoned name for the two pagination values saved with the request.
struct PageInfo
{
    size_t start;
    size_t count;
};

// src: reasoned name for a request option whose value is absent by default.
struct IncludeFulfillments
{
    bool value;
    bool hasValue;

    IncludeFulfillments() : hasValue(false) {}
};

// src: reasoned name for the serialized body with inline and heap storage.
struct RequestBody
{
    union
    {
        __m128i heapBounds;
        struct
        {
            char* begin;
            char* end;
        } heap;
    };
    char* capacity;
    size_t inlineLength;
    char inlineData[0xfb0];

    ~RequestBody();

    const char* GetData() const
    {
        const char* data = heap.begin;
        return capacity == data ? inlineData : data;
    }
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
typedef const void* Filter;
RequestBody bnet_VCCS_Catalog_BuildUrl_char_PageInfo(const Filter& filter, const PageInfo& page,
                           const IncludeFulfillments& includeFulfillments);

inline RequestBody::~RequestBody()
{
    if (heap.begin) {
        bnet_impl_detail_ToValue_ctor_helper(heap.begin);
        heapBounds = _mm_setzero_si128();
        capacity = nullptr;
    }
}
}
}
}

struct CbBase; // src: symbol for the HTTP request constructor.

namespace bnet
{
template <class ResponseCallback>
class HttpRequest
{
public:
    HttpRequest(unsigned int operation, const void* config, const void* body,
                unsigned int flags, const CbBase& callback, bool queued);
    virtual ~HttpRequest();

private:
    // The HTTP request constructor and destructor manage the base's private state.
    typename std::aligned_storage<0x22660, __alignof(void*)>::type requestState;
};

namespace VCCS
{
namespace Catalog
{
typedef HttpRequest<Callback<CCS::Catalog::ListItemsResult, HttpResponseInfo> > ListItemsHttpRequest;

// src: RTTI
class ListItemsRequest : public ListItemsHttpRequest
{
public:
    ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                     const CbBase& callback);
    virtual ~ListItemsRequest();

private:
    PageInfo page;
};

void bnet_BaseHttpRequest_AddBNETKey(ListItemsRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(ListItemsRequest* request);
void bnet_BaseHttpRequest_AddVCCSLanguage(ListItemsRequest* request);

// src: RTTI
ListItemsRequest::ListItemsRequest(const void* config, Filter filter, const PageInfo& page,
                                   const CbBase& callback)
    : ListItemsHttpRequest(10, config, bnet_VCCS_Catalog_BuildUrl_char_PageInfo(filter, page, IncludeFulfillments()).GetData(),
                           0, callback, false),
      page(page)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}
}
}
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_char

// @f4 0x14268f1f0
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern unsigned char bnet_VCCS_Catalog_ListItemsRequest_vftable[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            bnet_impl_detail_ToValue_ctor_helper(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags(uint8_t x)
    {
        b = 1;
        a = x;
    }
};

RequestBuildBuffer bnet_VCCS_Catalog_BuildUrl_char_PageInfo(const void*, const void*, const void*);
void bnet_HttpRequest_ctor_Catalog(void*, int, const void*, const void*, int, const void*, bool);
void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddVCCSLanguage(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if (buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        bnet_HttpRequest_ctor_Catalog(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT : public HttpRequest
{
    bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT(const GlobalInfo& globalInfo, const char* url,
                  const PageInfo& pageInfo, uint8_t includeFulfillments,
                  const Callback& callback);
};

bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT::bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT(
    const GlobalInfo& globalInfo, const char* url, const PageInfo& pageInfo,
    uint8_t includeFulfillments, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(bnet_VCCS_Catalog_BuildUrl_char_PageInfo(&url, &pageInfo, &Flags(includeFulfillments))),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&bnet_VCCS_Catalog_ListItemsRequest_vftable;
    *(uint64_t*)(this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)(this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT

// @f4 0x14268f310
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern unsigned char bnet_VCCS_Catalog_ListItemsRequest_vftable[];

struct GlobalInfo;
struct PageInfo;
struct Callback;

struct RequestBuildBuffer
{
    void* f0;
    void* f8;
    void* f10;
    uint64_t rest[503];

    ~RequestBuildBuffer()
    {
        if (f0 != 0)
        {
            bnet_impl_detail_ToValue_ctor_helper(f0);
            f0 = 0;
            f8 = 0;
            f10 = 0;
        }
    }
};

struct Flags
{
    uint8_t a;
    uint8_t b;
    Flags()
    {
        b = 0;
    }
};

RequestBuildBuffer bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo(const uint32_t*, const void*, const void*);
void bnet_HttpRequest_ctor_Catalog(void*, int, const void*, const void*, int, const void*, bool);
void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddVCCSLanguage(void*);

static inline const char* GetItems(const RequestBuildBuffer& buf)
{
    const char* items = (const char*)buf.f0;
    if (buf.f10 == items)
    {
        items = (const char*)&buf.rest[1];
    }
    return items;
}

struct HttpRequest
{
    HttpRequest(int a, const GlobalInfo& globalInfo, const char* items, int b, const Callback& callback, bool c)
    {
        bnet_HttpRequest_ctor_Catalog(this, a, &globalInfo, items, b, &callback, c);
    }
    ~HttpRequest();
};

struct bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId : public HttpRequest
{
    bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId(const GlobalInfo& globalInfo, uint32_t catalogId,
                  const PageInfo& pageInfo, const Callback& callback);
};

bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId(
    const GlobalInfo& globalInfo, uint32_t catalogId,
    const PageInfo& pageInfo, const Callback& callback)
    : HttpRequest(10, globalInfo,
                  GetItems(bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo(&catalogId, &pageInfo, &Flags())),
                  0, callback, false)
{
    ((void**)this)[0] = (void*)&bnet_VCCS_Catalog_ListItemsRequest_vftable;
    *(uint64_t*)(this + 0x22668) = *(const uint64_t*)&pageInfo;
    *(uint64_t*)(this + 0x22670) = *((const uint64_t*)&pageInfo + 1);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId

// @f4 0x14268f420
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT {
// src: RTTI (??_7ListItemsRequest@Catalog@VCCS@bnet@@6B@)

typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper;

struct Items {
    void* data;
    size_t count;
};

struct Options {
    bool includeFulfillments;
    bool addQuery;
    Options(bool a, bool b) { addQuery = b; includeFulfillments = a; }
};

struct Builder {
    void* data;
    void* end;
    void* capacity;
    void* extra;
    char inlineBuf[16];
    char rest[0xfa0];

    const char* c_str() const {
        const char* result = static_cast<const char*>(data);
        if (capacity == result)
            return inlineBuf;
        return result;
    }

    ~Builder() {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = nullptr;
            end = nullptr;
            capacity = nullptr;
        }
    }
};

extern Builder bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo(const int& limit, const Items& items, const Options& options);
extern void bnet_HttpRequest_ctor_Catalog(void* self, int requestType, void* callback, const char* url,
                          int stack0, void* stack1, unsigned char stack2);
extern void bnet_BaseHttpRequest_AddBNETKey(void* self);
extern void bnet_BaseHttpRequest_AddFingerprint(void* self);
extern void bnet_BaseHttpRequest_AddVCCSLanguage(void* self);

extern void* bnet_VCCS_Catalog_ListItemsRequest_vftable;

namespace bnet {
namespace VCCS {
namespace Catalog {

class RequestBase {
public:
    void* vftable;
    RequestBase(int requestType, void* callback, const char* url, int stack0, void* stack1, unsigned char stack2) {
        bnet_HttpRequest_ctor_Catalog(this, requestType, callback, url, stack0, stack1, stack2);
    }
    ~RequestBase();
};

class ListItemsRequest : public RequestBase {
public:
    ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context);

    char pad[0x22660];
    void* first;
    void* second;
};

ListItemsRequest::ListItemsRequest(void* callback, int limit, const Items& items, bool flag, void* context)
    : RequestBase(10, callback, bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_PageInfo(limit, items, Options(flag, true)).c_str(), 0, context, 0)
{
    vftable = &bnet_VCCS_Catalog_ListItemsRequest_vftable;
    first = items.data;
    second = reinterpret_cast<void*>(items.count);
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddVCCSLanguage(this);
}

}
}
}
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId_IncludeFulfillmentsT

// @f4 0x142691330
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ApplyResponse {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode GetNode(const char* apName, ElementNode** appChild) const;
};

// An error text for the caller.  src: f4decomp_symbols.json (ConvertCatalogItem), layout from the code
struct ErrorMessage {
    ErrorMessage() : uiSize(0) { acText[0] = 0; }

    uint64_t uiUnused;
    size_t uiSize;
    char acText[0x200];
};

namespace VCCS {

// A catalog item of a reply.  src: f4decomp_symbols.json (ConvertCatalogItem), size from the code
struct CatalogItem {
    char acData[0x4bd8];
};

// Reads a catalog item element.  src: f4decomp_symbols.json
void ConvertCatalogItem(ElementNode* apNode, CatalogItem* apItem, uint64_t* apError, ErrorMessage* apMessage);

}  // namespace VCCS

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;

public:
    UniquePtr() {}
    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor (MakeBNetUniquePtr).
template <class T>
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Vector_Catalog : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Vector_Catalog(T* apObject);
};

}  // namespace bnet

// The array nodes of a reply (a vector of pointers).
struct Unknown_Nodes {
    Unknown_Nodes() : m_pFirst(0), m_pLast(0), m_pEnd(0) {}
    ~Unknown_Nodes()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    bnet::ElementNode** m_pFirst;
    bnet::ElementNode** m_pLast;
    bnet::ElementNode** m_pEnd;
};

// One catalog item of the list.  src: f4decomp_symbols.json (Vec::push_back)
struct Item : bnet::VCCS::CatalogItem {
};

// A new catalog item, built by its out-of-line constructor.  src: f4decomp_symbols.json
struct Context : Item {
    Context();
    ~Context() throw() { bnet_VCCS_Catalog_Item_dtor(this); }

    // Destroys the item (its out-of-line destructor).
    static void bnet_VCCS_Catalog_Item_dtor(Context* apItem);
};

// The catalog items.  src: f4decomp_symbols.json (Vec::push_back)
struct Vec {
    Vec() : m_pFirst(0), m_pLast(0), m_pEnd(0) {}

    Item* end() { return m_pLast; }
    Item& back() { return *(end() - 1); }

    void push_back(const Item& arItem);
    // Reserves room for the count.
    void std_vector_reserve_Catalog_Item(size_t auiCount);

    Item* m_pFirst;
    Item* m_pLast;
    Item* m_pEnd;
};

// The request's context, copied into the reply.
struct Unknown_Context {
    uint64_t uiUnk00;
    uint64_t uiUnk08;
};

// The reply's data: the catalog items and the request's context.
struct Unknown_Data {
    Unknown_Data(bnet::UniquePtr<Vec>&& arItems, const Unknown_Context& arContext)
        : spItems(static_cast<bnet::UniquePtr<Vec>&&>(arItems)), kContext(arContext)
    {
    }

    Unknown_Data& operator=(Unknown_Data&& arOther)
    {
        spItems = static_cast<bnet::UniquePtr<Vec>&&>(arOther.spItems);
        kContext = arOther.kContext;
        return *this;
    }

    bnet::UniquePtr<Vec> spItems;     // 00
    Unknown_Context kContext;           // 10
};

// A value that may be unset.
template <class T>
struct Unknown_Optional {
    Unknown_Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown_Callback {
    char acHeader[0x10];
    Unknown_Optional<Unknown_Data> kData;   // 10
    uint64_t uiResult;                                      // 38
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler::OnHttpError)
struct HttpResp {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// Reads the named array of nodes.
__declspec(noalias) bnet::ElementNode::ErrorCode bnet_ElementNode_GetElementNodeArray_bnet_impl_Vector_bnet_ElementNode(const bnet::ElementNode* apNode, const char* apName,
    Unknown_Nodes* apNodes);
// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToVCCSError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_ListItemsResult(Unknown_Callback** appCallback);

// "platform.response" and its "not found" message, "item" and its "not found" message.
extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];
extern const char str_empty[];
extern const char str_item_not_found_in_response_array_node[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler::OnHttpError)
class ReqHandler {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp* apResp);

    // Handles the catalog reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_VCCS_Catalog_ListItemsRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
    uint64_t auiUnk22650[3];                    // 22650
    Unknown_Context kContext;           // 22668
};

// Handles the catalog reply: reports HTTP errors, reads every catalog item into a new list and hands it over
// with the request's context.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_VCCS_Catalog_ListItemsRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToVCCSError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    Unknown_Nodes kNodes;
    if (bnet_ElementNode_GetElementNodeArray_bnet_impl_Vector_bnet_ElementNode(apResp->bnet_HttpResponse_GetData(), str_platform_response, &kNodes) != bnet::ElementNode::kOK) {
        SetError(str_platform_response_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Vector_Catalog<Vec> spItems(new (bnet_impl_Memory_s_allocator(sizeof(Vec))) Vec);
    Vec* pItems = spItems.m_pObject;
    pItems->std_vector_reserve_Catalog_Item(kNodes.m_pLast - kNodes.m_pFirst);
    for (bnet::ElementNode** pNode = kNodes.m_pFirst; pNode != kNodes.m_pLast; ++pNode) {
        bnet::ElementNode* pItem;
        if ((*pNode)->GetNode(str_empty, &pItem) != bnet::ElementNode::kOK) {
            SetError(str_item_not_found_in_response_array_node);
            return MakeResult(0x0002000000000005ull);
        }
        pItems->push_back(Context());
        uint64_t uiError;
        bnet::ErrorMessage kMessage;
        bnet::VCCS::ConvertCatalogItem(pItem, &pItems->back(), &uiError, &kMessage);
        if (uiError != 0) {
            SetError(kMessage.acText);
            return MakeResult(uiError);
        }
    }
    {
        Unknown_Data kData(static_cast<bnet::UniquePtr<Vec>&&>(spItems), kContext);
        Unknown_Callback* pCallback = m_pCallback;
        pCallback->kData = static_cast<Unknown_Data&&>(kData);
    }
    m_pCallback->uiResult = uiResult;
    return bnet_impl_UniquePtrFactory_StaticCast_ListItemsResult(&m_pCallback);
}
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_ApplyResponse
