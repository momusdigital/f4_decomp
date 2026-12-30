// Functions of bnet/UgcListFeaturedContentRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x14263c740
namespace ns_bnet_UgcListFeaturedContentRequest_ctor_Ugc_ListFeaturedParams {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString BuildUrl(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(6, apSession, BuildUrl(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_ctor_Ugc_ListFeaturedParams

// @f4 0x14263c820
namespace ns_bnet_UgcListFeaturedContentRequest_ctor {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int GetCurrentPlatform();
    QueryString BuildUrl(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(6, apSession, BuildUrl(apSession, apEndpoint, GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_ctor

// @f4 0x14263c910
namespace ns_bnet_UgcListFeaturedContentRequest_ctor_User_Ugc {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString BuildUrl(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(6, apSession, BuildUrl(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken_User_bool(this, apBody, true);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_ctor_User_Ugc

// @f4 0x14263ca10
namespace ns_bnet_UgcListFeaturedContentRequest_ctor_User {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int GetCurrentPlatform();
    QueryString BuildUrl(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_bnet_HttpRequest_ctor_UgcContent(6, apSession, BuildUrl(apSession, apEndpoint, GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken_User_bool(this, apBody, true);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_ctor_User

// @f4 0x14263cbf0
namespace ns_bnet_UgcListFeaturedContentRequest_ApplyResponse {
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
void bnet_HttpRequest_SetResponseInfo_UgcContent_25(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25(BNetScopedData* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void bnet_impl_UniquePtrFactory_StaticCast_FixedVector_UgcContent_25(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_FixedVector_UgcContent_25(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_FixedVector_UgcContent_25(this, p);
}

static inline BNetPayload* AllocPayload() {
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

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_UgcContent_25(this, resp);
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

    this->result->statusCode = errCode;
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
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_UgcListFeaturedContentRequest_ApplyResponse
