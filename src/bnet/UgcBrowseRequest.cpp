// Functions of bnet/UgcBrowseRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BNetHttpResponse.h"

// @f4 0x142621ca0
namespace ns_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo {
// bnet request classes; layouts and names from the 1.10.155 PDB. // src: PDB 1.10.155
struct UgcBrowseInfo;
struct GlobalInfo;
struct User;
struct Callback
{
    void* m_vptr;
};

extern const unsigned char bnet_UgcBrowseRequest_vftable[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The dynamic character buffer of a bnet::_impl::FixedString: three pointers, freed through the allocator hook.
struct CharBuffer
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;

    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }
};

// bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char> >
struct FixedString4000
{
    CharBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    char* c_str()
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }
};

struct Url
{
    FixedString4000 m_url;
    bool m_queryStarted;
    char m_querySeparator;

    char* c_str() { return m_url.c_str(); }
};

// The HttpRequest base constructor. // src: PDB 1.10.155
struct _bnet_HttpRequest_ctor_UgcPagedContentListResult
{
    void* m_vptr;
    _bnet_HttpRequest_ctor_UgcPagedContentListResult(int server, GlobalInfo& info, char* url, int method, Callback& callback, bool flag);
    ~_bnet_HttpRequest_ctor_UgcPagedContentListResult();
};

struct UgcBrowseRequest : _bnet_HttpRequest_ctor_UgcPagedContentListResult
{
    UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback);
};

Url bnet_UgcUtil_GenerateBrowseUrlByAuthor(char* a1, UgcBrowseInfo& a2, char* a3);
void bnet_BaseHttpRequest_AddBNETKey(_bnet_HttpRequest_ctor_UgcPagedContentListResult* self);
void bnet_BaseHttpRequest_AddFingerprint(_bnet_HttpRequest_ctor_UgcPagedContentListResult* self);
void bnet_BaseHttpRequest_AddUserToken_User_bool(_bnet_HttpRequest_ctor_UgcPagedContentListResult* self, User& user, bool flag);
void bnet_BaseHttpRequest_AddLanguage(_bnet_HttpRequest_ctor_UgcPagedContentListResult* self);

UgcBrowseRequest::UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback)
    : _bnet_HttpRequest_ctor_UgcPagedContentListResult(6, info, bnet_UgcUtil_GenerateBrowseUrlByAuthor(a3, browseInfo, a5).c_str(), 0, callback, 0)
{
    *(void**)this = (void*)bnet_UgcBrowseRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, user, true);
    bnet_BaseHttpRequest_AddLanguage(this);
}
}   // namespace ns_bnet_UgcBrowseRequest_ctor_UgcBrowseInfo

// @f4 0x142621da0
namespace ns_bnet_UgcBrowseRequest_ctor_detail {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

struct SmallString {
    char* heapBegin;
    char* heapCap;
    char* heapEnd;
    size_t length;
    char inlineBuf[4016];

    const char* c_str() const {
        return (heapEnd != heapBegin) ? heapBegin : inlineBuf;
    }

    ~SmallString() {
        if (heapBegin) {
            bnet_impl_detail_ToValue_ctor_helper(heapBegin);
            heapBegin = 0;
            heapCap = 0;
            heapEnd = 0;
        }
    }
};

}  // namespace bnet

bnet::SmallString bnet_UgcUtil_GenerateBrowseUrl(void* endpoint, void* query, void* filter, void* paging);
void bnet_BaseHttpRequest_AddBNETKey(void* self);
void bnet_BaseHttpRequest_AddFingerprint(void* self);
void bnet_BaseHttpRequest_AddUserToken_User_bool(void* self, void* bodyData, bool owned);
void bnet_BaseHttpRequest_AddLanguage(void* self);

namespace bnet_HttpRequest_ctor_UgcPagedContentListResult {
class HttpRequestBase {
public:
    HttpRequestBase(int requestType, void* clientContext, const char* url, uint32_t timeoutMs, void* responseCallback, bool useCache);
    virtual ~HttpRequestBase();
};
}  // namespace bnet_HttpRequest_ctor_UgcPagedContentListResult

namespace bnet {

// src: RTTI (??_7UgcBrowseRequest@bnet@@6B@)
class UgcBrowseRequest : public ns_bnet_UgcBrowseRequest_ctor_detail::bnet_HttpRequest_ctor_UgcPagedContentListResult::HttpRequestBase {
public:
    UgcBrowseRequest(
        void* bodyData,
        void* clientContext,
        void* endpoint,
        void* query,
        void* filter,
        void* paging,
        void* responseCallback);
};

UgcBrowseRequest::UgcBrowseRequest(
    void* bodyData,
    void* clientContext,
    void* endpoint,
    void* query,
    void* filter,
    void* paging,
    void* responseCallback)
    : ns_bnet_UgcBrowseRequest_ctor_detail::bnet_HttpRequest_ctor_UgcPagedContentListResult::HttpRequestBase(6, clientContext, bnet_UgcUtil_GenerateBrowseUrl(endpoint, query, filter, paging).c_str(), 0, responseCallback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, bodyData, true);
    bnet_BaseHttpRequest_AddLanguage(this);
}

}  // namespace bnet
}   // namespace ns_bnet_UgcBrowseRequest_ctor_detail

// @f4 0x1426231e0
namespace ns_bnet_UgcBrowseRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetPayload {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData {
    BNetPayload* ptr;
    void (*deleter)(void*);

    BNetScopedData(BNetPayload* p);
    BNetScopedData(BNetScopedData& d) : ptr(d.ptr), deleter(d.deleter) {
        d.ptr = 0;
        d.deleter = 0;
    }
    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetPagedBox {
    BNetScopedData data;
    uint64_t page;
    uint64_t pageResultsCount;
    uint64_t totalResultsCount;

    __forceinline BNetPagedBox(BNetScopedData& d, uint64_t p, uint64_t prc, uint64_t trc)
        : data(d), page(p), pageResultsCount(prc), totalResultsCount(trc) {}
};

struct BNetScopedBox {
    BNetPagedBox* ptr;
    void (*deleter)(void*);

    __forceinline BNetScopedBox(BNetScopedBox*& out, BNetPagedBox* p);
    ~BNetScopedBox() {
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
void bnet_HttpRequest_SetResponseInfo_UgcPagedContentListResult(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
int bnet_ElementNode_GetSizeType(void* json, const char* key, uint64_t* outVal);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25(BNetScopedData* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
__declspec(noalias) BNetScopedBox* bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult(BNetScopedBox* self, void* ptr) throw(...);
void bnet_Callback_SetData_UgcPagedContentListResult(BNetResponseData* res, BNetScopedBox* box) throw(...);
void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcPagedContentListResult(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcPagedContentListResult(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25(this, p);
}

inline BNetScopedBox::BNetScopedBox(BNetScopedBox*& out, BNetPagedBox* p) {
    out = bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult(this, p);
}

static __forceinline BNetPayload* AllocPayload() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetPayload));
    if (mem) {
        BNetPayload* p = static_cast<BNetPayload*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a paged BNet JSON response payload and stores the paged result wrapper.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_UgcPagedContentListResult(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData holder(AllocPayload());
    uint64_t parseErr = 0;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload* payload = holder.ptr;
    bnet_UgcConverter_ConvertContentArray(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    uint64_t page;
    uint64_t pageResultsCount;
    if (bnet_ElementNode_GetSizeType(node, "page_results_count", &pageResultsCount) != 0) {
        this->LogError("\"page_result_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    if (bnet_ElementNode_GetSizeType(node, "page", &page) != 0) {
        this->LogError("\"page\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    uint64_t totalResultsCount = 0;
    if (bnet_ElementNode_GetSizeType(node, "total_results_count", &totalResultsCount) != 0) {
        this->LogError("\"total_results_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    void* boxMem = bnet_impl_Memory_s_allocator(sizeof(BNetPagedBox));
    BNetPagedBox* box = boxMem
        ? new (boxMem) BNetPagedBox(holder, page, pageResultsCount, totalResultsCount)
        : 0;
    {
        BNetScopedBox* boxPtr;
        BNetScopedBox boxHolder(boxPtr, box);
        bnet_Callback_SetData_UgcPagedContentListResult(this->result, boxPtr);
    }
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_UgcBrowseRequest_ApplyResponse
