// Functions of bnet/UgcListBlacklistedRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14263b390
namespace ns_bnet_UgcListBlacklistedRequest_ctor {
// src: RTTI (??_7UgcListBlacklistedRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list blacklisted" query URL for the current platform into a temporary,
// hands it to the HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class BlacklistCallback;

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
    QueryString BuildUrl(const Session* apSession, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestBlacklist_bnet_HttpRequest_ctor_10_16;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<const FixedVector<FixedString<10>,16>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestBlacklist_bnet_HttpRequest_ctor_10_16 : public BaseHttpRequest
    {
    public:
        HttpRequestBlacklist_bnet_HttpRequest_ctor_10_16(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const BlacklistCallback& akCallback, bool abFlag);
    };

    class UgcListBlacklistedRequest : public HttpRequestBlacklist_bnet_HttpRequest_ctor_10_16
    {
    public:
        UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback);
        virtual ~UgcListBlacklistedRequest();
    };

    UgcListBlacklistedRequest::UgcListBlacklistedRequest(const Session* apSession, const BlacklistCallback& akCallback) :
        HttpRequestBlacklist_bnet_HttpRequest_ctor_10_16(6, apSession, BuildUrl(apSession, GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
    }
}
}   // namespace ns_bnet_UgcListBlacklistedRequest_ctor

// @f4 0x14263b930
namespace ns_bnet_UgcListBlacklistedRequest_ApplyResponse {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T* Fixed() { return m_acFixed; }
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    ~FixedString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    // Unescapes the text.
    __declspec(noalias) _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > bnet_JsonSubString_str_10_1() const;

    const char* pText;
    size_t uiLength;
};

typedef _impl::FixedVector<StringRef, 16, 1, _impl::StdAllocator<StringRef> > StringRefArray;

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode GetNode(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode GetSubStringArray(const char* apName, StringRefArray& arStrings) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(UniquePtr&& arOther) : m_pObject(arOther.m_pObject), m_pDeleter(arOther.m_pDeleter)
    {
        arOther.m_pObject = 0;
        arOther.m_pDeleter = 0;
    }
    ~UniquePtr() throw()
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
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_FixedVector : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_FixedVector(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > ContentId;

// A list of content ids with room for sixteen inline.  src: f4decomp_symbols.json (DynArray::push_back)
class DynArray {
public:
    DynArray() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    ContentId* Fixed() { return reinterpret_cast<ContentId*>(m_auiFixed); }
    ContentId* begin() { return !UsesFixed() ? m_pFirst : Fixed(); }
    ContentId* end() { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    void push_back(ContentId&& arId);

    ContentId* m_pFirst;        // 00
    ContentId* m_pLast;         // 08
    ContentId* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    uint64_t m_auiFixed[16 * sizeof(ContentId) / 8];    // 20
};

// Sorts the ids (std::_Sort).
void std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64(ContentId* apFirst, ContentId* apLast, ptrdiff_t aiCount);

// std::sort.
inline void Sort(ContentId* apFirst, ContentId* apLast)
{
    std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64(apFirst, apLast, apLast - apFirst);
}

// A value that may be unset.
template <class T>
struct Unknown_Optional {
    Unknown_Optional& operator=(T&& arValue)
    {
        bSet = true;
        T kValue(static_cast<T&&>(arValue));
        tValue = static_cast<T&&>(kValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown_Callback {
    char acHeader[0x10];
    Unknown_Optional<bnet::UniquePtr<DynArray> > kData;     // 10
    uint64_t uiResult;                                                              // 28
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

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(Unknown_Callback** appCallback);

// "platform.response", "content" and their "not found" messages.
extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];
extern const char str_content[];
extern const char str_content_not_found_in_platform_response[];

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

    // Handles the content reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcListBlacklistedRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the content reply: reports HTTP errors, unescapes the content ids into a new sorted list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_UgcListBlacklistedRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    const bnet::ElementNode* pResponse;
    if (apResp->bnet_HttpResponse_GetData()->GetNode(str_platform_response, &pResponse) != bnet::ElementNode::kOK) {
        SetError(str_platform_response_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_FixedVector<DynArray> spContent(
        new (bnet_impl_Memory_s_allocator(sizeof(DynArray))) DynArray);
    bnet::StringRefArray kNames;
    if (pResponse->GetSubStringArray(str_content, kNames) != bnet::ElementNode::kOK) {
        SetError(str_content_not_found_in_platform_response);
        return MakeResult(0x0002000000000005ull);
    }
    DynArray* pContent = spContent.m_pObject;
    for (const bnet::StringRef* __restrict pName = kNames.begin(), * pEnd = kNames.end(); pName != pEnd; ++pName) {
        pContent->push_back(pName->bnet_JsonSubString_str_10_1());
    }
    Sort(pContent->begin(), pContent->end());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<DynArray>&&>(spContent);
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback(&m_pCallback);
}
}   // namespace ns_bnet_UgcListBlacklistedRequest_ApplyResponse
